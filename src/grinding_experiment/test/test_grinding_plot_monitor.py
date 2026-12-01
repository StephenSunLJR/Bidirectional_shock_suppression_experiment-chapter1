#!/usr/bin/env python3
"""Check plotted values, frame inheritance and decimation independently of ROS master."""

import importlib.util
import pathlib
import unittest
import xml.etree.ElementTree as ET

import rospy
from grinding_experiment.msg import GrindingDiagnostics, GrindingPlot


SCRIPT = pathlib.Path(__file__).parents[1] / "scripts" / "grinding_plot_monitor.py"
spec = importlib.util.spec_from_file_location("grinding_plot_monitor", SCRIPT)
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class Publisher:
    def __init__(self):
        self.messages = []

    def publish(self, message):
        self.messages.append(message)


class PlotMonitorTest(unittest.TestCase):
    def test_valid_mapping_and_rate_limit(self):
        monitor = module.GrindingPlotMonitor.__new__(module.GrindingPlotMonitor)
        monitor.publisher = Publisher()
        monitor.period = 0.02
        monitor.last_stamp = None
        source = GrindingDiagnostics()
        source.header.stamp = rospy.Time.from_sec(1.0)
        source.header.frame_id = "panda_link0"
        source.diagnostics_valid = source.wrench_valid = source.wrench_fresh = True
        source.wrench = [1, 2, 3, 4, 5, 6]
        source.p_des = [0.1, 0.2, 0.3]
        source.p_n = [0.4, 0.5, 0.6]
        source.p = [0.7, 0.8, 0.9]
        source.alpha, source.beta, source.rho, source.gamma = .1, 1.2, .3, .4
        source.motion_power = -.75
        source.tank_net_power = .25
        source.spring_power = -.5
        source.tank_energy = .5
        source.real_energy_at_rho_one = 2.5
        source.real_energy = 1.5
        monitor.on_diagnostics(source)
        self.assertEqual(len(monitor.publisher.messages), 1)
        plotted = monitor.publisher.messages[0]
        self.assertEqual((plotted.force_x, plotted.force_y, plotted.force_z,
                          plotted.torque_x, plotted.torque_y, plotted.torque_z), (1, 2, 3, 4, 5, 6))
        self.assertEqual((plotted.p_des_x, plotted.p_des_y, plotted.p_des_z),
                         (.1, .2, .3))
        self.assertEqual((plotted.p_n_x, plotted.p_n_y, plotted.p_n_z),
                         (.4, .5, .6))
        self.assertEqual((plotted.p_r_x, plotted.p_r_y, plotted.p_r_z),
                         (.7, .8, .9))
        self.assertEqual((plotted.alpha, plotted.beta, plotted.rho, plotted.gamma,
                          plotted.tank_energy), (.1, 1.2, .3, .4, .5))
        self.assertEqual((plotted.motion_power, plotted.tank_power,
                          plotted.spring_power), (-.75, .25, -.5))
        self.assertEqual(plotted.real_energy_at_rho_one, 2.5)
        self.assertEqual(plotted.real_energy, 1.5)
        self.assertEqual(plotted.header.frame_id, "panda_link0")
        monitor.on_diagnostics(source)
        self.assertEqual(len(monitor.publisher.messages), 1)
        source.header.stamp = rospy.Time.from_sec(1.03)
        monitor.on_diagnostics(source)
        self.assertEqual(len(monitor.publisher.messages), 2)
        source.wrench_fresh = False
        source.header.stamp = rospy.Time.from_sec(1.06)
        monitor.on_diagnostics(source)
        self.assertEqual(len(monitor.publisher.messages), 2)
        source.wrench_fresh = True
        source.diagnostics_valid = False
        source.header.stamp = rospy.Time.from_sec(1.09)
        monitor.on_diagnostics(source)
        self.assertEqual(len(monitor.publisher.messages), 2)
        source.diagnostics_valid = True
        source.wrench[0] = float("nan")
        monitor.on_diagnostics(source)
        self.assertEqual(len(monitor.publisher.messages), 2)
        source.wrench[0] = 1.0
        source.motion_power = float("nan")
        monitor.on_diagnostics(source)
        self.assertEqual(len(monitor.publisher.messages), 2)
        source.motion_power = 0.0
        source.real_energy_at_rho_one = float("nan")
        monitor.on_diagnostics(source)
        self.assertEqual(len(monitor.publisher.messages), 2)
        source.real_energy_at_rho_one = 2.5
        source.real_energy = float("nan")
        monitor.on_diagnostics(source)
        self.assertEqual(len(monitor.publisher.messages), 2)

    def test_layout_contains_only_requested_metrics(self):
        layout = SCRIPT.parents[1] / "config" / "grinding_plotjuggler.xml"
        root = ET.parse(layout).getroot()
        topic = "/grinding_plot/metrics"
        curves = [curve.attrib["name"] for curve in root.findall(".//curve")]
        expected = {topic + "/" + name for name in GrindingPlot.__slots__
                    if name != "header"}
        self.assertEqual(set(curves), expected)
        self.assertEqual(len(curves), len(expected))
        self.assertEqual(root.find(".//selected_topics").attrib["value"], topic)
        tabs = {tab.attrib["tab_name"]: tab for tab in root.findall(".//Tab")}
        self.assertEqual(len(tabs), 5)
        for title, fields in (("能量", ("tank_energy", "real_energy_at_rho_one", "real_energy")),
                              ("功率", ("motion_power", "tank_power", "spring_power"))):
            self.assertEqual([c.attrib["name"] for c in tabs[title].findall(".//curve")],
                             [topic + "/" + field for field in fields])


if __name__ == "__main__":
    unittest.main()
