#!/usr/bin/env python3
import importlib.util
import math
import pathlib
import unittest
from xml.etree import ElementTree as ET

import rospy
from variable_stiffness_controllers.msg import BidirectionalDiagnostics, BidirectionalPlot

PACKAGE = pathlib.Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('monitor', PACKAGE / 'scripts/bidirectional_plot_monitor.py')
monitor = importlib.util.module_from_spec(spec)
spec.loader.exec_module(monitor)

class Publisher:
    def __init__(self):
        self.messages = []
    def publish(self, message):
        self.messages.append(message)

class MonitorTest(unittest.TestCase):
    def setUp(self):
        self.node = monitor.BidirectionalPlotMonitor.__new__(monitor.BidirectionalPlotMonitor)
        self.node.period, self.node.last_stamp, self.node.publisher = .02, None, Publisher()
        self.source = BidirectionalDiagnostics()
        self.source.header.stamp = rospy.Time.from_sec(10.0)
        self.source.status = 0
        self.source.diagnostics_valid = self.source.wrench_valid = self.source.wrench_fresh = True
        self.source.wrench = [1., 2., 3., 4., 5., 6.]
        self.source.p, self.source.p_n, self.source.p_des = [1., 2., 3.], [4., 5., 6.], [7., 8., 9.]
        self.source.alpha = .3
        self.source.cartesian_tracking_error = [1., 2., 3., 4., 5., 6.]

    def test_mapping_and_throttling(self):
        self.node.on_diagnostics(self.source)
        msg = self.node.publisher.messages[-1]
        self.assertEqual((msg.force_x, msg.torque_z, msg.p_r_y, msg.p_n_z, msg.p_des_x), (1, 6, 2, 6, 7))
        self.assertEqual(msg.cartesian_tracking_error, self.source.cartesian_tracking_error)
        self.assertEqual(msg.alpha, .3)
        self.assertEqual(msg.header.stamp, self.source.header.stamp)
        self.source.header.stamp = rospy.Time.from_sec(10.01)
        self.node.on_diagnostics(self.source)
        self.assertEqual(len(self.node.publisher.messages), 1)
        self.source.header.stamp = rospy.Time.from_sec(10.03)
        self.node.on_diagnostics(self.source)
        self.assertEqual(len(self.node.publisher.messages), 2)
        self.source.header.stamp = rospy.Time.from_sec(1.)
        self.node.on_diagnostics(self.source)
        self.assertEqual(len(self.node.publisher.messages), 3)

    def test_invalid_samples_do_not_publish_or_consume_interval(self):
        for field in ('diagnostics_valid', 'wrench_valid', 'wrench_fresh'):
            setattr(self.source, field, False)
            self.node.on_diagnostics(self.source)
            setattr(self.source, field, True)
        self.source.status = 1
        self.node.on_diagnostics(self.source)
        self.source.status = 0
        self.source.tank_power = math.nan
        self.node.on_diagnostics(self.source)
        self.assertEqual(len(self.node.publisher.messages), 0)
        self.source.tank_power = 0.
        self.node.on_diagnostics(self.source)
        self.assertEqual(len(self.node.publisher.messages), 1)

    def test_layout_uses_message_fields(self):
        root = ET.parse(PACKAGE / 'config/bidirectional_plotjuggler.xml').getroot()
        tabs = {x.attrib['tab_name'] for x in root.iter('Tab')}
        self.assertIn('能量', tabs)
        self.assertIn('功率', tabs)
        for curve in root.iter('curve'):
            prefix = '/bidirectional_plot/metrics/'
            self.assertTrue(curve.attrib['name'].startswith(prefix))
            field = curve.attrib['name'][len(prefix):].split('[')[0]
            self.assertIn(field, BidirectionalPlot.__slots__)

if __name__ == '__main__':
    unittest.main()
