#!/usr/bin/env python3
"""Publish valid, rate-limited scalar curves for PlotJuggler outside the RT loop."""

import math

import rospy
from grinding_experiment.msg import GrindingDiagnostics, GrindingPlot


class GrindingPlotMonitor:
    def __init__(self):
        rate = rospy.get_param("~publish_rate", 50.0)
        if not isinstance(rate, (int, float)) or not math.isfinite(rate) or rate <= 0:
            raise ValueError("~publish_rate must be positive and finite")
        self.period = 1.0 / rate
        self.last_stamp = None
        self.publisher = rospy.Publisher("/grinding_plot/metrics", GrindingPlot, queue_size=1)
        self.subscriber = rospy.Subscriber(
            "/grinding_energy_flow_control/diagnostics", GrindingDiagnostics,
            self.on_diagnostics, queue_size=1, tcp_nodelay=True)

    def on_diagnostics(self, source):
        if not (source.diagnostics_valid and source.wrench_valid and source.wrench_fresh):
            return
        stamp = source.header.stamp
        seconds = stamp.to_sec()
        if seconds <= 0.0:
            return
        if self.last_stamp is not None:
            elapsed = seconds - self.last_stamp
            if 0 <= elapsed < self.period:
                return
        values = (list(source.wrench) + list(source.p_des) + list(source.p_n) +
                  list(source.p) + [source.alpha, source.beta, source.motion_power,
                                    source.tank_net_power, source.spring_power,
                                    source.rho, source.gamma, source.tank_energy,
                                    source.real_energy_at_rho_one, source.real_energy])
        if not all(math.isfinite(value) for value in values):
            return
        message = GrindingPlot()
        message.header = source.header
        (message.force_x, message.force_y, message.force_z,
         message.torque_x, message.torque_y, message.torque_z) = source.wrench
        (message.p_des_x, message.p_des_y, message.p_des_z) = source.p_des
        (message.p_n_x, message.p_n_y, message.p_n_z) = source.p_n
        (message.p_r_x, message.p_r_y, message.p_r_z) = source.p
        message.alpha, message.beta = source.alpha, source.beta
        message.motion_power = source.motion_power
        message.tank_power = source.tank_net_power
        message.spring_power = source.spring_power
        message.rho, message.gamma = source.rho, source.gamma
        message.tank_energy = source.tank_energy
        message.real_energy_at_rho_one = source.real_energy_at_rho_one
        message.real_energy = source.real_energy
        self.publisher.publish(message)
        self.last_stamp = seconds


if __name__ == "__main__":
    rospy.init_node("grinding_plot_monitor")
    GrindingPlotMonitor()
    rospy.spin()
