# Transport status is separate from the algorithm result.
uint8 STATUS_OK=0
uint8 STATUS_STALE_OR_INVALID_WRENCH=1
uint8 STATUS_INVALID_STATE_OR_MODEL=2
uint8 STATUS_INVALID_TARGET_OR_TRAJECTORY=3
uint8 STATUS_INVALID_CONTROL_OUTPUT=4
uint8 STATUS_SAFE_RETURN=5
uint8 STATUS_INVALID_PARAMETERS=6
uint8 ALGORITHM_OK=0
uint8 ALGORITHM_NOT_INITIALIZED=1
uint8 ALGORITHM_INVALID_PARAMETERS=2
uint8 ALGORITHM_INVALID_INPUT=3
uint8 ALGORITHM_INVALID_MODEL=4
uint8 ALGORITHM_INVALID_RHO_CALCULATION=5
uint8 ALGORITHM_INVALID_OUTPUT=6

std_msgs/Header header
uint32 run_id
uint64 cycle
uint64 publish_drops
uint8 status
uint8 algorithm_status
# When false, algorithm fields are not current; hardware fields may still be current.
bool diagnostics_valid
float64 period
bool wrench_valid
bool wrench_fresh
float64 wrench_age
# Signed input wrench, in the configured input frame BEFORE base rotation.
float64[6] wrench
float64[7] measured_torque
float64[7] estimated_external_joint_torque
float64[7] previous_torque
float64[7] calculated_torque
float64[7] commanded_torque
bool torque_limited
bool trajectory_active
float64[3] trajectory_velocity_limit
# Final UI goal; p_des below is the current Ruckig sample, not this goal.
float64[3] p_goal

# Algorithm data contract: names and sizes match ControlDiagnostics.
# p/dp=real; p_n/dp_n=nominal BEFORE integration; all XYZ data use base axes.
# Position m, linear velocity m/s, acceleration m/s^2, torque Nm.
float64[3] p
float64[3] dp
float64[3] p_des
float64[3] dp_des
float64[3] ddp_des
float64[3] p_n
float64[3] dp_n
float64[3] p_des_minus_p_n
float64[3] p_des_minus_p
float64[3] p_n_minus_p
# Environment-on-robot force at the EE origin, rotated into base axes, N.
float64[3] external_force
# Diagnostic orientation errors use activation-time reference; rates in base axes.
float64[3] external_moment
float64[3] orientation_error
float64[3] nominal_orientation_error
float64[3] angular_velocity
float64[3] nominal_angular_velocity
float64[7] q
float64[7] dq
float64[7] nominal_q
float64[7] nominal_dq
float64[7] nominal_q_next
float64[7] nominal_dq_next
float64[7] nominal_ddq
float64[7] tracking_error
float64[7] tracking_velocity_error
float64[7] tracking_error_integral
float64[7] tracking_velocity_gain
float64[7] tracking_position_gain
float64[7] tracking_integral_gain
# Cartesian mode uses XYZ linear then XYZ angular quantities, in base axes.
bool cartesian_tracking_enabled
float64[6] cartesian_tracking_error
float64[6] cartesian_tracking_velocity_error
float64[6] cartesian_tracking_integral
float64[6] cartesian_compensation_wrench
float64[6] cartesian_tracking_velocity_gain
float64[6] cartesian_tracking_position_gain
float64[6] cartesian_tracking_integral_gain
float64[3] task_stiffness
float64[3] task_damping
float64[7] external_joint_torque
float64[7] nominal_control_torque
float64[7] compensation_torque
float64[7] auxiliary_torque
# Real-side absolute orientation PD torque mapped to joints, before output limits.
float64[7] orientation_torque
# Nominal-side mapping at k: alpha*Jn^T*wrench in Cartesian mode.
float64[7] bidirectional_torque
# Nominal model uses this feedback torque with its implicit k+1 velocity.
float64[7] nominal_bidirectional_torque_applied
float64[7] nullspace_torque
float64[7] nominal_nullspace_torque
# J_p*M^-1*tau_ns: THREE task-acceleration leakage components, m/s^2.
float64[3] nullspace_task_leakage
float64[3] nominal_nullspace_task_leakage

float64 alpha
float64 alpha_previous
float64 alpha_dot
float64 rho
float64 rho_previous
float64 rho_dot
# Meaningful only if rho_energy_candidate_valid is true.
float64 rho_energy_candidate
float64 gamma
float64 beta
float64 beta_requested
bool tank_charge_switch
bool stiffness_recovery_switch
bool tank_at_lower_bound
bool rho_energy_candidate_valid
bool rho_within_bounds
bool real_energy_constraint_satisfied
bool beta_saturated
bool motion_power_limit_satisfied
bool tank_below_lower_bound
bool tank_zero_clamped
bool tank_upper_clamped

# Power W; storage/energy J. A and B are energy coefficients, not gains.
float64 external_error_power_a
float64 compensation_error_power_b
float64 task_power_preview
float64 task_power_unscaled
# Actual signed spring power after gamma, before tank accounting switches.
float64 spring_power
float64 task_power
float64 damping_power
float64 gamma_dissipation_power
float64 bidirectional_power
float64 storage_difference_a
float64 alpha_accounting_coefficient
float64 potential_coefficient_b
float64 alpha_change_energy
float64 rho_change_energy
float64 alpha_change_power
float64 rho_change_power
float64 bidirectional_draw_power
float64 alpha_draw_power
float64 rho_draw_power
# Reference and null-space powers are MONITORED, not charged to this tank.
float64 reference_input_power
float64 nullspace_power
float64 nominal_nullspace_power
float64 weighted_nullspace_power
float64 nominal_storage
float64 real_storage
float64 blended_storage
float64 real_kinetic_energy
float64 nominal_unscaled_potential
float64 real_unscaled_potential
float64 real_energy
float64 real_energy_at_rho_one
float64 motion_power_at_beta_one
float64 motion_power
float64 tank_energy_before
float64 tank_energy_unclamped
float64 tank_energy
# Negative accounting terms recovered before upper clipping, W.
float64 tank_recovery_power
# Damping recharge plus tank_recovery_power, W.
float64 tank_charge_power
float64 tank_draw_power
float64 tank_net_power
# E_clamped-E_unclamped, J. Numerical correction, not physical recovered energy.
float64 tank_clamp_energy_correction
