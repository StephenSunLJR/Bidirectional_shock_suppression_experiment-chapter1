#!/usr/bin/env python3
"""End-to-end test of the real plugin against isolated linear fake hardware."""
import csv
import glob
import os
import threading
import time
import unittest

import rospy
import rostest
from controller_manager_msgs.srv import (
    ListControllers, LoadController, SwitchController, UnloadController)
from dynamic_reconfigure.client import Client
from geometry_msgs.msg import PoseStamped
from grinding_experiment.msg import GrindingDiagnostics
from std_srvs.srv import Trigger


class GrindingIntegrationTest(unittest.TestCase):
    def setUp(self):
        self.started_at = time.time()
        self.name = "grinding_energy_flow_control"
        self.namespace = "/" + self.name
        self.lock = threading.Lock()
        self.latest = None
        self.subscriber = rospy.Subscriber(self.namespace + "/diagnostics", GrindingDiagnostics,
                                           self.callback, queue_size=100)
        self.publisher = rospy.Publisher(self.namespace + "/target_pose", PoseStamped, queue_size=1)
        for service in ("list_controllers", "load_controller", "switch_controller", "unload_controller"):
            rospy.wait_for_service("/controller_manager/" + service, timeout=15)
        self.list_controllers = rospy.ServiceProxy("/controller_manager/list_controllers", ListControllers)
        self.load_controller = rospy.ServiceProxy("/controller_manager/load_controller", LoadController)
        self.switch_controller = rospy.ServiceProxy("/controller_manager/switch_controller", SwitchController)
        self.unload_controller = rospy.ServiceProxy("/controller_manager/unload_controller", UnloadController)

    def callback(self, message):
        with self.lock:
            self.latest = message

    def wait(self, predicate, timeout=8.0):
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline and not rospy.is_shutdown():
            result = predicate()
            if result:
                return result
            time.sleep(0.01)
        self.fail("Timed out waiting for integration condition")

    def diagnostic(self, predicate=lambda message: True):
        with self.lock:
            message = self.latest
        return message if message is not None and predicate(message) else None

    def switch(self, start):
        response = self.switch_controller(
            start_controllers=[self.name] if start else [],
            stop_controllers=[] if start else [self.name], strictness=2,
            start_asap=False, timeout=5.0)
        self.assertTrue(response.ok)

    def controller(self):
        return next((entry for entry in self.list_controllers().controller
                     if entry.name == self.name), None)

    def test_complete_plugin_data_path(self):
        loaded = self.wait(self.controller)
        self.assertIn(loaded.state, ("initialized", "stopped"))

        # A missing real-experiment value is rejected before activation.
        invalid_name = "grinding_missing_limit"
        config = rospy.get_param(self.namespace)
        config.pop("rho_min")
        rospy.set_param("/" + invalid_name, config)
        self.assertFalse(self.load_controller(invalid_name).ok)
        rospy.delete_param("/" + invalid_name)

        self.switch(True)
        self.wait(lambda: self.controller().state == "running")
        start = self.wait(lambda: self.diagnostic(lambda d: d.diagnostics_valid and d.status == 0))
        self.assertAlmostEqual(start.p[0], 0.4, places=5)
        self.assertAlmostEqual(start.p[2], 0.4, places=5)
        self.assertTrue(all(abs(value) < 1e-6 for value in start.commanded_torque))
        claims = [resource for claim in self.controller().claimed_resources for resource in claim.resources]
        self.assertEqual(len(claims), 7)

        self.wait(lambda: self.publisher.get_num_connections() > 0)
        target = PoseStamped()
        target.header.stamp = rospy.Time.now()
        target.header.frame_id = "panda_link0"
        target.pose.position.x, target.pose.position.z = 0.41, 0.4
        target.pose.orientation.w = 1.0
        self.publisher.publish(target)
        moving = self.wait(lambda: self.diagnostic(lambda d: d.diagnostics_valid
            and d.trajectory_active and abs(d.p_goal[0] - 0.41) < 1e-9))
        self.assertLess(moving.p_des[0], 0.41)
        self.assertLessEqual(abs(moving.dp_des[0]), 0.03 + 1e-8)
        arrived = self.wait(lambda: self.diagnostic(lambda d: d.diagnostics_valid
            and not d.trajectory_active and abs(d.p[0] - 0.41) < 0.003))
        self.assertAlmostEqual(arrived.p_des[0], 0.41, places=8)

        rospy.set_param("/grinding_fake_hardware/external_force", [1.0, 0.0, 0.0])
        forced = self.wait(lambda: self.diagnostic(lambda d: d.diagnostics_valid
            and abs(d.external_force[0] - 1.0) < 1e-8))
        self.assertTrue(forced.wrench_fresh)
        self.assertTrue(all(abs(value) < 100 for value in forced.commanded_torque))
        rospy.set_param("/grinding_fake_hardware/external_force", [0.0, 0.0, 0.0])
        self.wait(lambda: self.diagnostic(lambda d: d.diagnostics_valid and abs(d.external_force[0]) < 1e-8))

        rospy.set_param("/grinding_fake_hardware/publish_force", False)
        stale = self.wait(lambda: self.diagnostic(lambda d: d.status == 1 and not d.wrench_fresh))
        self.assertFalse(stale.diagnostics_valid)
        self.assertEqual(list(stale.commanded_torque), list(stale.previous_torque))
        rospy.set_param("/grinding_fake_hardware/publish_force", True)
        self.wait(lambda: self.diagnostic(lambda d: d.status == 0 and d.diagnostics_valid))

        client = Client(self.namespace + "/tracking_gains", timeout=5)
        response = client.update_configuration({"position_gain_j1": 3.0,
                                               "gain_ramp_duration": 0.05,
                                               "reset_integral": True})
        self.assertFalse(response["reset_integral"])
        self.wait(lambda: self.diagnostic(lambda d: abs(d.tracking_position_gain[0] - 3.0) < 1e-8))
        client.close()

        directory = rospy.get_param("/grinding_diagnostics_recorder/directory")

        def recorded(run):
            paths = glob.glob(os.path.join(directory, f"grinding_*_run{run}.csv"))
            for path in sorted(paths, reverse=True):
                if os.path.getmtime(path) < self.started_at:
                    continue
                with open(path, newline="") as file:
                    rows = list(csv.reader(file))
                if len(rows) > 2 and len(rows[1]) == len(rows[0]):
                    return rows
            return None

        rows = self.wait(lambda: recorded(start.run_id))
        for field in ("alpha", "rho", "gamma", "beta", "external_force_1", "p_des_1",
                      "commanded_torque_1", "tank_energy", "frame_id"):
            self.assertIn(field, rows[0])

        rospy.wait_for_service(self.namespace + "/request_safe_stop", timeout=3)
        request = rospy.ServiceProxy(self.namespace + "/request_safe_stop", Trigger)
        status = rospy.ServiceProxy(self.namespace + "/safe_stop_status", Trigger)
        self.assertTrue(request().success)
        returning = self.wait(lambda: self.diagnostic(lambda d: d.status == 5))
        self.assertFalse(returning.diagnostics_valid)
        self.wait(lambda: status().success)
        self.switch(False)
        self.assertFalse(request().success)

        self.switch(True)
        restarted = self.wait(lambda: self.diagnostic(lambda d: d.diagnostics_valid
            and d.run_id == start.run_id + 1))
        self.wait(lambda: recorded(restarted.run_id))
        self.switch(False)
        self.assertTrue(self.unload_controller(self.name).ok)
        self.assertIsNone(self.controller())


if __name__ == "__main__":
    rospy.init_node("grinding_integration_test")
    rostest.rosrun("grinding_experiment", "grinding_integration", GrindingIntegrationTest)
