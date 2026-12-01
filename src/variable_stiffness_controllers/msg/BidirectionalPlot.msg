# Decimated, valid samples from BidirectionalDiagnostics for PlotJuggler.
# Positions, tracking error/velocity/integral/wrench and gains use panda_link0 axes.
# force_*/torque_* retain the configured input wrench frame (normally panda_EE).
std_msgs/Header header
float64 force_x
float64 force_y
float64 force_z
float64 torque_x
float64 torque_y
float64 torque_z
float64 alpha
float64 alpha_raw
float64 p_des_x
float64 p_des_y
float64 p_des_z
float64 p_n_x
float64 p_n_y
float64 p_n_z
float64 p_r_x
float64 p_r_y
float64 p_r_z
float64 tank_energy
float64 nominal_storage
float64 estimated_real_storage
float64 tank_power
float64 external_error_power
float64 compensation_error_power
# XYZ translation, then XYZ rotation, in panda_link0.
float64[6] cartesian_tracking_error
float64[6] cartesian_tracking_velocity_error
float64[6] cartesian_tracking_integral
float64[6] cartesian_compensation_wrench
float64[6] tracking_position_gain
float64[6] tracking_velocity_gain
float64[6] tracking_integral_gain
