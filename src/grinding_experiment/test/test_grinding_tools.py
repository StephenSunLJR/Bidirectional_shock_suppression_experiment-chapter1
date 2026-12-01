#!/usr/bin/env python3
import csv
import importlib.util
import os
from pathlib import Path
import signal
import subprocess
import sys
import tempfile
import time
import unittest
from unittest.mock import MagicMock, patch

os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")
qt_runtime = tempfile.TemporaryDirectory(prefix="grinding_qt_")
os.environ["XDG_RUNTIME_DIR"] = qt_runtime.name
import rospy
from grinding_experiment.msg import GrindingDiagnostics
from PyQt5 import QtWidgets


def load_script(name):
    path = Path(__file__).resolve().parents[1] / "scripts" / (name + ".py")
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


recorder_module = load_script("record_grinding_diagnostics")
launcher = load_script("safe_ctrl_c_launcher")
gui_module = load_script("grinding_target_gui")
gain_gui_module = load_script("grinding_gain_gui")


class RecorderTest(unittest.TestCase):
    def test_csv_rotates_on_activation_and_preserves_diagnostic_columns(self):
        with tempfile.TemporaryDirectory() as directory, \
             patch.object(rospy, "get_param", side_effect=lambda key, default: directory if key == "~directory" else default), \
             patch.object(rospy, "Subscriber"), patch.object(rospy, "on_shutdown"):
            recorder = recorder_module.Recorder()
            message = GrindingDiagnostics()
            message.header.stamp = rospy.Time(100)
            message.header.frame_id = "panda_link0"
            message.run_id, message.cycle = 1, 1
            message.p[0] = 0.4
            message.tank_energy_unclamped = -0.2
            message.tank_zero_clamped = True
            recorder.callback(message)
            message.run_id, message.cycle = 2, 1
            recorder.callback(message)
            recorder.close()
            recorder.callback(message)  # closed callbacks must not reopen a file
            files = sorted(Path(directory).glob("*.csv"))
            self.assertEqual(len(files), 2)
            for path in files:
                with path.open(newline="") as file:
                    rows = list(csv.DictReader(file))
                self.assertEqual(len(rows), 1)
                self.assertEqual(rows[0]["frame_id"], "panda_link0")
                self.assertEqual(float(rows[0]["p_1"]), 0.4)
                self.assertEqual(float(rows[0]["tank_energy_unclamped"]), -0.2)
                self.assertEqual(rows[0]["tank_zero_clamped"], "True")
                self.assertNotIn(None, rows[0])


class LauncherTest(unittest.TestCase):
    def test_trigger_timeout_is_reported(self):
        with patch.object(subprocess, "run", side_effect=subprocess.TimeoutExpired("rosservice", 1)):
            success, text = launcher.call_trigger("/example", timeout=1)
        self.assertFalse(success)
        self.assertIn("timed out", text)

    def test_process_group_shutdown_uses_sigint_first(self):
        process = MagicMock(pid=123)
        process.poll.return_value = None
        with patch.object(os, "killpg") as kill:
            launcher.stop_process_group(process)
        kill.assert_called_once_with(123, signal.SIGINT)

    def test_grinding_launch_and_safe_return_service_names(self):
        process = MagicMock(returncode=0)
        process.poll.return_value = None
        interrupt, immediate = MagicMock(), MagicMock()
        interrupt.wait.return_value = True
        immediate.is_set.return_value = False
        with patch.object(sys, "argv", ["launcher", "--launch-file", "grinding_simulation.launch"]), \
             patch.object(launcher.threading, "Event", side_effect=[interrupt, immediate]), \
             patch.object(signal, "signal"), \
             patch.object(subprocess, "Popen", return_value=process) as launch, \
             patch.object(launcher, "call_trigger", return_value=(True, "success: True")) as trigger, \
             patch.object(launcher, "stop_process_group"):
            self.assertEqual(launcher.main(), 0)
        self.assertEqual(launch.call_args[0][0],
                         ["roslaunch", "grinding_experiment", "grinding_simulation.launch"])
        self.assertEqual(trigger.call_args_list[0].args[0],
                         "/grinding_energy_flow_control/request_safe_stop")
        self.assertEqual(trigger.call_args_list[1].args[0],
                         "/grinding_energy_flow_control/safe_stop_status")


class GuiTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.app = QtWidgets.QApplication.instance() or QtWidgets.QApplication([])

    def test_xyz_publication_distance_guard_and_stale_state(self):
        publisher = MagicMock()
        with patch.object(rospy, "get_param", side_effect=lambda key, default: default), \
             patch.object(rospy, "Publisher", return_value=publisher), \
             patch.object(rospy, "Subscriber"), \
             patch.object(rospy.Time, "now", return_value=rospy.Time(100)):
            window = gui_module.GrindingTargetGui()
            self.assertFalse(window._send_button.isEnabled())
            message = GrindingDiagnostics()
            message.diagnostics_valid = True
            message.p = [0.4, 0.0, 0.4]
            window._diagnostics_callback(message)
            window._refresh()
            self.assertTrue(window._send_button.isEnabled())
            window._copy_current()
            window._inputs[0].setValue(0.41)
            self.assertAlmostEqual(window._speed.maximum(), 0.025)
            window._speed.setValue(0.01)
            window._send_target()
            sent = publisher.publish.call_args.args[0]
            self.assertEqual(sent.header.frame_id, "panda_link0")
            self.assertAlmostEqual(sent.position.x, 0.41)
            self.assertAlmostEqual(sent.max_speed, 0.01)
            window._inputs[0].setValue(0.8)
            window._send_target()
            self.assertEqual(publisher.publish.call_count, 1)
            window._last_valid = time.monotonic() - 2
            window._refresh()
            self.assertFalse(window._send_button.isEnabled())
            window._send_target()
            self.assertEqual(publisher.publish.call_count, 1)
            window._timer.stop()
            window.deleteLater()

    def test_gain_gui_applies_only_clicked_group_and_shows_applied_values(self):
        requests = []
        def call_service(request):
            requests.append(request)
            return type("Response", (), {"config": request.config})()
        def run_inline(*args, **kwargs):
            worker = MagicMock()
            worker.start.side_effect = lambda: kwargs["target"](*kwargs["args"])
            return worker
        with patch.object(rospy, "get_param", side_effect=lambda key, default: default), \
             patch.object(rospy, "Subscriber"), \
             patch.object(rospy, "wait_for_service"), \
             patch.object(rospy, "ServiceProxy", return_value=call_service), \
             patch.object(gain_gui_module.threading, "Thread", side_effect=run_inline):
            window = gain_gui_module.GrindingGainGui()
            diagnostic = GrindingDiagnostics()
            diagnostic.diagnostics_valid = True
            diagnostic.tracking_velocity_gain = [10] * 7
            diagnostic.task_stiffness = [100] * 3
            diagnostic.task_damping = [12] * 3
            window._on_diagnostics(diagnostic)
            window._refresh()
            self.assertTrue(window._groups["task_stiffness"][2].isEnabled())
            window._groups["task_stiffness"][1][0].setValue(150)
            window._apply("task_stiffness")
            names = {item.name for item in requests[-1].config.doubles}
            self.assertEqual(names, {"task_stiffness_x", "task_stiffness_y",
                                     "task_stiffness_z", "gain_ramp_duration"})
            window._groups["tracking_velocity_gain"][1][1].setValue(22)
            window._apply("tracking_velocity_gain")
            names = {item.name for item in requests[-1].config.doubles}
            self.assertEqual(names, {"velocity_gain_j{}".format(i) for i in range(1, 8)} |
                             {"gain_ramp_duration"})
            for group, prefix, suffixes in (
                    ("tracking_position_gain", "position_gain_j", range(1, 8)),
                    ("tracking_integral_gain", "integral_gain_j", range(1, 8)),
                    ("task_damping", "task_damping_", "xyz")):
                window._apply(group)
                names = {item.name for item in requests[-1].config.doubles}
                self.assertEqual(names, {prefix + str(suffix) for suffix in suffixes} |
                                 {"gain_ramp_duration"})
            diagnostic.task_stiffness = [150, 100, 100]
            window._on_diagnostics(diagnostic)
            window._refresh()
            self.assertIn("150.0000", window._groups["task_stiffness"][3].text())
            window._timer.stop()
            window.deleteLater()


if __name__ == "__main__":
    unittest.main()
