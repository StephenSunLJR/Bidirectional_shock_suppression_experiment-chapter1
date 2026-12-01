#!/usr/bin/env python3
"""Guard the selected full-topic layout and lossless republishing."""

import importlib.util
import pathlib
import unittest
import xml.etree.ElementTree as ET

import rospy
from grinding_experiment.msg import GrindingDiagnostics


PACKAGE = pathlib.Path(__file__).parents[1]
SCRIPT = PACKAGE / "scripts" / "grinding_plot_full_monitor.py"
spec = importlib.util.spec_from_file_location("grinding_plot_full_monitor", SCRIPT)
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class Publisher:
    def __init__(self):
        self.messages = []

    def publish(self, message):
        self.messages.append(message)


class FullPlotTest(unittest.TestCase):
    def test_republishes_same_message_including_invalid_cycles(self):
        monitor = module.GrindingPlotFullMonitor.__new__(module.GrindingPlotFullMonitor)
        monitor.publisher = Publisher()
        monitor.period = 0.02
        monitor.last_stamp = None
        message = GrindingDiagnostics()
        message.header.stamp = rospy.Time.from_sec(1.0)
        message.diagnostics_valid = False
        message.wrench[0] = 12.5
        message.tank_energy = 0.4
        monitor.on_diagnostics(message)
        self.assertIs(monitor.publisher.messages[0], message)
        monitor.on_diagnostics(message)
        self.assertEqual(len(monitor.publisher.messages), 1)
        message.header.stamp = rospy.Time.from_sec(1.03)
        monitor.on_diagnostics(message)
        self.assertEqual(len(monitor.publisher.messages), 2)
        message.header.stamp = rospy.Time.from_sec(0.5)  # simulation reset
        monitor.on_diagnostics(message)
        self.assertEqual(len(monitor.publisher.messages), 3)

    def test_layout_contains_only_requested_diagnostics(self):
        root = ET.parse(PACKAGE / "config" / "grinding_plotjuggler_full.xml").getroot()
        curves = [curve.attrib["name"] for curve in root.findall(".//curve")]
        topic = "/grinding_plot/full"
        expected = {topic + "/wrench[{}]".format(i) for i in range(6)}
        expected.update(topic + "/{}".format(name) for name in (
            "alpha", "beta", "rho", "gamma", "tank_energy", "real_energy_at_rho_one", "real_energy", "motion_power",
            "tank_net_power", "spring_power"))
        for field in ("p_des", "p_n", "p"):
            expected.update(topic + "/{}[{}]".format(field, i) for i in range(3))
        self.assertEqual(set(curves), expected)
        self.assertEqual(len(curves), len(expected))
        self.assertEqual(root.find(".//selected_topics").attrib["value"], topic)
        tabs = {tab.attrib["tab_name"]: tab for tab in root.findall(".//Tab")}
        self.assertEqual(len(tabs), 5)
        for title, fields in (("能量", ("tank_energy", "real_energy_at_rho_one", "real_energy")),
                              ("功率", ("motion_power", "tank_net_power", "spring_power"))):
            self.assertEqual([c.attrib["name"] for c in tabs[title].findall(".//curve")],
                             [topic + "/" + field for field in fields])


if __name__ == "__main__":
    unittest.main()
