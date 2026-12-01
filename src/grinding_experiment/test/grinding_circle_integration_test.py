#!/usr/bin/env python3
"""ROS fake-hardware integration checks; no physical robot connection."""
import time
import unittest
import rospy
import rostest
from std_srvs.srv import Trigger
from grinding_experiment.msg import GrindingDiagnostics

class CircleIntegration(unittest.TestCase):
    def test_circle_and_wrench_timeout(self):
        base = '/grinding_energy_flow_control'
        rospy.wait_for_service(base + '/circle_status', timeout=30)
        status = rospy.ServiceProxy(base + '/circle_status', Trigger)
        start = rospy.ServiceProxy(base + '/start_circle', Trigger)
        deadline = time.monotonic() + 10
        while time.monotonic() < deadline:
            msg = rospy.wait_for_message(base + '/diagnostics', GrindingDiagnostics, timeout=3)
            if msg.status == 0 and msg.diagnostics_valid:
                break
        self.assertEqual(msg.status, 0)
        self.assertTrue(msg.diagnostics_valid)
        self.assertEqual(status().message, 'idle')
        self.assertTrue(start().success)
        time.sleep(2.5)
        msg = rospy.wait_for_message(base + '/diagnostics', GrindingDiagnostics, timeout=3)
        self.assertEqual(status().message, 'running')
        self.assertTrue(msg.diagnostics_valid)
        self.assertAlmostEqual(sum(x*x for x in msg.dp_des)**.5, .05, delta=.002)
        try:
            rospy.set_param('/grinding_fake_hardware/publish_force', False)
            time.sleep(.4)
            reply = status()
            self.assertFalse(reply.success)
            self.assertIn('interrupted', reply.message)
        finally:
            rospy.set_param('/grinding_fake_hardware/publish_force', True)
        time.sleep(.2)
        self.assertIn('interrupted', status().message)
        resumed = rospy.wait_for_message(base + '/diagnostics', GrindingDiagnostics, timeout=3)
        self.assertTrue(resumed.diagnostics_valid)
        self.assertAlmostEqual(sum(x*x for x in resumed.dp_des), 0.0, delta=1e-12)

if __name__ == '__main__':
    rospy.init_node('grinding_circle_integration_test')
    rostest.rosrun('grinding_experiment', 'grinding_circle_integration_test', CircleIntegration)
