#!/usr/bin/env python3
"""Republish every GrindingDiagnostics field for live PlotJuggler inspection.

The control loop already publishes the complete message at its own rate. This
node keeps the message type and values intact while limiting the GUI input rate.
Invalid cycles are retained so status and validity flags remain visible.
"""

import math

import rospy
from grinding_experiment.msg import GrindingDiagnostics


class GrindingPlotFullMonitor:
    def __init__(self):
        rate = rospy.get_param("~publish_rate", 50.0)
        if isinstance(rate, bool) or not isinstance(rate, (int, float)) or \
                not math.isfinite(rate) or rate <= 0:
            raise ValueError("~publish_rate must be a positive finite number")
        self.period = 1.0 / rate
        self.last_stamp = None
        self.publisher = rospy.Publisher(
            "/grinding_plot/full", GrindingDiagnostics, queue_size=1)
        self.subscriber = rospy.Subscriber(
            "/grinding_energy_flow_control/diagnostics", GrindingDiagnostics,
            self.on_diagnostics, queue_size=1, tcp_nodelay=True)

    def on_diagnostics(self, message):
        stamp = message.header.stamp.to_sec()
        if not math.isfinite(stamp) or stamp <= 0:
            return
        if self.last_stamp is not None:
            elapsed = stamp - self.last_stamp
            if 0 <= elapsed < self.period:
                return
        self.publisher.publish(message)
        self.last_stamp = stamp


if __name__ == "__main__":
    rospy.init_node("grinding_plot_full_monitor")
    GrindingPlotFullMonitor()
    rospy.spin()
