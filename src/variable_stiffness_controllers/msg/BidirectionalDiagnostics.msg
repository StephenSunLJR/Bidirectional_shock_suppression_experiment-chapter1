std_msgs/Header header
uint32 run_id
uint64 cycle
uint64 publish_drops
# status: 0=ok, 1=stale/invalid wrench, 2=invalid state/model,
# 3=invalid target, 4=invalid control output, 5=safe return
uint8 status
bool wrench_valid
bool wrench_fresh
float64 wrench_age
bool diagnostics_valid
float64 period
bool trajectory_active
float64[3] trajectory_position
float64[3] trajectory_velocity
float64[3] trajectory_acceleration
# Cartesian translation signals in panda_link0 for PlotJuggler:
# p/dp=real robot, p_des/dp_des=Ruckig reference, p_n/dp_n=nominal robot.
float64[3] p
float64[3] dp
float64[3] p_des
float64[3] dp_des
float64[3] p_n
float64[3] dp_n
# Translation errors for direct plotting in PlotJuggler.
float64[3] p_des_minus_p_n
float64[3] p_des_minus_p
float64[3] p_n_minus_p
# Cartesian tracking: XYZ then rotations XYZ, in panda_link0 axes.
float64[6] tracking_velocity_gain
float64[6] tracking_position_gain
float64[6] tracking_integral_gain
float64[6] cartesian_tracking_error
float64[6] cartesian_tracking_velocity_error
float64[6] cartesian_tracking_integral
float64[6] cartesian_compensation_wrench
float64[7] q
float64[7] dq
float64[6] wrench
float64[7] measured_torque
float64[7] estimated_external_joint_torque
float64[7] previous_torque
float64[7] calculated_torque
float64[7] commanded_torque
float64[7] nominal_q
float64[7] nominal_dq
float64[7] nominal_ddq
float64[7] external_joint_torque
float64[7] nominal_control_torque
float64[7] compensation_torque
float64[7] auxiliary_torque
float64[7] bidirectional_torque
# Nominal-side feedback actually used by the implicit velocity solve.
float64[7] nominal_bidirectional_torque_applied
# Dynamically consistent posture torques for the real and nominal robots.
float64[7] nullspace_torque
float64[7] nominal_nullspace_torque
# Residual task acceleration J*M^-1*tau_ns (zero for an exact projector).
float64[6] nullspace_task_leakage
float64[6] nominal_nullspace_task_leakage
float64[6] real_task_error
float64[6] nominal_task_error
float64 alpha_raw
float64 alpha
float64 alpha_dot
float64 nominal_storage
float64 estimated_real_storage
float64 tank_energy
float64 tank_power
float64 external_error_power
float64 compensation_error_power
