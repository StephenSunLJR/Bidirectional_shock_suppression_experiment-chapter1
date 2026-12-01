#!/usr/bin/env python3
"""Publish decimated valid BidirectionalDiagnostics for PlotJuggler."""

import math

import rospy
from variable_stiffness_controllers.msg import BidirectionalDiagnostics, BidirectionalPlot


class BidirectionalPlotMonitor:
    def __init__(self):
        rate = rospy.get_param("~publish_rate", 50.0)
        if isinstance(rate, bool) or not isinstance(rate, (int, float)) or not math.isfinite(rate) or rate <= 0:
            raise ValueError("~publish_rate must be a positive finite number")
        self.period = 1.0 / rate
        self.last_stamp = None
        self.publisher = rospy.Publisher("/bidirectional_plot/metrics", BidirectionalPlot, queue_size=1)
        self.subscriber = rospy.Subscriber(
            "/bidirectional_energy_flow_control/diagnostics", BidirectionalDiagnostics,
            self.on_diagnostics, queue_size=1, tcp_nodelay=True)

    def on_diagnostics(self, source):
        if not (source.status == 0 and source.diagnostics_valid and source.wrench_valid and source.wrench_fresh):
            return
        seconds = source.header.stamp.to_sec()
        if not math.isfinite(seconds) or seconds <= 0:
            return
        if self.last_stamp is not None:
            elapsed = seconds - self.last_stamp
            if 0 <= elapsed < self.period:
                return
        arrays = (source.wrench, source.p_des, source.p_n, source.p,
                  source.cartesian_tracking_error, source.cartesian_tracking_velocity_error,
                  source.cartesian_tracking_integral, source.cartesian_compensation_wrench,
                  source.tracking_position_gain, source.tracking_velocity_gain, source.tracking_integral_gain)
        scalars = (source.alpha, source.alpha_raw, source.tank_energy, source.nominal_storage,
                   source.estimated_real_storage, source.tank_power, source.external_error_power,
                   source.compensation_error_power)
        if not all(math.isfinite(value) for array in arrays for value in array) or not all(map(math.isfinite, scalars)):
            return
        message = BidirectionalPlot()
        message.header = source.header
        (message.force_x, message.force_y, message.force_z,
         message.torque_x, message.torque_y, message.torque_z) = source.wrench
        message.p_des_x, message.p_des_y, message.p_des_z = source.p_des
        message.p_n_x, message.p_n_y, message.p_n_z = source.p_n
        message.p_r_x, message.p_r_y, message.p_r_z = source.p
        for field in ("alpha", "alpha_raw", "tank_energy", "nominal_storage", "estimated_real_storage",
                      "tank_power", "external_error_power", "compensation_error_power",
                      "cartesian_tracking_error", "cartesian_tracking_velocity_error", "cartesian_tracking_integral",
                      "cartesian_compensation_wrench", "tracking_position_gain", "tracking_velocity_gain",
                      "tracking_integral_gain"):
            setattr(message, field, getattr(source, field))
        self.publisher.publish(message)
        self.last_stamp = seconds


if __name__ == "__main__":
    rospy.init_node("bidirectional_plot_monitor")
    BidirectionalPlotMonitor()
    rospy.spin()
