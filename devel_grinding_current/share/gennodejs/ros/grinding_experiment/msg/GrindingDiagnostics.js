// Auto-generated. Do not edit!

// (in-package grinding_experiment.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;
let std_msgs = _finder('std_msgs');

//-----------------------------------------------------------

class GrindingDiagnostics {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.header = null;
      this.run_id = null;
      this.cycle = null;
      this.publish_drops = null;
      this.status = null;
      this.algorithm_status = null;
      this.diagnostics_valid = null;
      this.period = null;
      this.wrench_valid = null;
      this.wrench_fresh = null;
      this.wrench_age = null;
      this.wrench = null;
      this.measured_torque = null;
      this.estimated_external_joint_torque = null;
      this.previous_torque = null;
      this.calculated_torque = null;
      this.commanded_torque = null;
      this.torque_limited = null;
      this.trajectory_active = null;
      this.trajectory_velocity_limit = null;
      this.p_goal = null;
      this.p = null;
      this.dp = null;
      this.p_des = null;
      this.dp_des = null;
      this.ddp_des = null;
      this.p_n = null;
      this.dp_n = null;
      this.p_des_minus_p_n = null;
      this.p_des_minus_p = null;
      this.p_n_minus_p = null;
      this.external_force = null;
      this.external_moment = null;
      this.orientation_error = null;
      this.nominal_orientation_error = null;
      this.angular_velocity = null;
      this.nominal_angular_velocity = null;
      this.q = null;
      this.dq = null;
      this.nominal_q = null;
      this.nominal_dq = null;
      this.nominal_q_next = null;
      this.nominal_dq_next = null;
      this.nominal_ddq = null;
      this.tracking_error = null;
      this.tracking_velocity_error = null;
      this.tracking_error_integral = null;
      this.tracking_velocity_gain = null;
      this.tracking_position_gain = null;
      this.tracking_integral_gain = null;
      this.cartesian_tracking_enabled = null;
      this.cartesian_tracking_error = null;
      this.cartesian_tracking_velocity_error = null;
      this.cartesian_tracking_integral = null;
      this.cartesian_compensation_wrench = null;
      this.cartesian_tracking_velocity_gain = null;
      this.cartesian_tracking_position_gain = null;
      this.cartesian_tracking_integral_gain = null;
      this.task_stiffness = null;
      this.task_damping = null;
      this.external_joint_torque = null;
      this.nominal_control_torque = null;
      this.compensation_torque = null;
      this.auxiliary_torque = null;
      this.orientation_torque = null;
      this.bidirectional_torque = null;
      this.nominal_bidirectional_torque_applied = null;
      this.nullspace_torque = null;
      this.nominal_nullspace_torque = null;
      this.nullspace_task_leakage = null;
      this.nominal_nullspace_task_leakage = null;
      this.alpha = null;
      this.alpha_previous = null;
      this.alpha_dot = null;
      this.rho = null;
      this.rho_previous = null;
      this.rho_dot = null;
      this.rho_energy_candidate = null;
      this.gamma = null;
      this.beta = null;
      this.beta_requested = null;
      this.tank_charge_switch = null;
      this.stiffness_recovery_switch = null;
      this.tank_at_lower_bound = null;
      this.rho_energy_candidate_valid = null;
      this.rho_within_bounds = null;
      this.real_energy_constraint_satisfied = null;
      this.beta_saturated = null;
      this.motion_power_limit_satisfied = null;
      this.tank_below_lower_bound = null;
      this.tank_zero_clamped = null;
      this.tank_upper_clamped = null;
      this.external_error_power_a = null;
      this.compensation_error_power_b = null;
      this.task_power_preview = null;
      this.task_power_unscaled = null;
      this.spring_power = null;
      this.task_power = null;
      this.damping_power = null;
      this.gamma_dissipation_power = null;
      this.bidirectional_power = null;
      this.storage_difference_a = null;
      this.alpha_accounting_coefficient = null;
      this.potential_coefficient_b = null;
      this.alpha_change_energy = null;
      this.rho_change_energy = null;
      this.alpha_change_power = null;
      this.rho_change_power = null;
      this.bidirectional_draw_power = null;
      this.alpha_draw_power = null;
      this.rho_draw_power = null;
      this.reference_input_power = null;
      this.nullspace_power = null;
      this.nominal_nullspace_power = null;
      this.weighted_nullspace_power = null;
      this.nominal_storage = null;
      this.real_storage = null;
      this.blended_storage = null;
      this.real_kinetic_energy = null;
      this.nominal_unscaled_potential = null;
      this.real_unscaled_potential = null;
      this.real_energy = null;
      this.real_energy_at_rho_one = null;
      this.motion_power_at_beta_one = null;
      this.motion_power = null;
      this.tank_energy_before = null;
      this.tank_energy_unclamped = null;
      this.tank_energy = null;
      this.tank_recovery_power = null;
      this.tank_charge_power = null;
      this.tank_draw_power = null;
      this.tank_net_power = null;
      this.tank_clamp_energy_correction = null;
    }
    else {
      if (initObj.hasOwnProperty('header')) {
        this.header = initObj.header
      }
      else {
        this.header = new std_msgs.msg.Header();
      }
      if (initObj.hasOwnProperty('run_id')) {
        this.run_id = initObj.run_id
      }
      else {
        this.run_id = 0;
      }
      if (initObj.hasOwnProperty('cycle')) {
        this.cycle = initObj.cycle
      }
      else {
        this.cycle = 0;
      }
      if (initObj.hasOwnProperty('publish_drops')) {
        this.publish_drops = initObj.publish_drops
      }
      else {
        this.publish_drops = 0;
      }
      if (initObj.hasOwnProperty('status')) {
        this.status = initObj.status
      }
      else {
        this.status = 0;
      }
      if (initObj.hasOwnProperty('algorithm_status')) {
        this.algorithm_status = initObj.algorithm_status
      }
      else {
        this.algorithm_status = 0;
      }
      if (initObj.hasOwnProperty('diagnostics_valid')) {
        this.diagnostics_valid = initObj.diagnostics_valid
      }
      else {
        this.diagnostics_valid = false;
      }
      if (initObj.hasOwnProperty('period')) {
        this.period = initObj.period
      }
      else {
        this.period = 0.0;
      }
      if (initObj.hasOwnProperty('wrench_valid')) {
        this.wrench_valid = initObj.wrench_valid
      }
      else {
        this.wrench_valid = false;
      }
      if (initObj.hasOwnProperty('wrench_fresh')) {
        this.wrench_fresh = initObj.wrench_fresh
      }
      else {
        this.wrench_fresh = false;
      }
      if (initObj.hasOwnProperty('wrench_age')) {
        this.wrench_age = initObj.wrench_age
      }
      else {
        this.wrench_age = 0.0;
      }
      if (initObj.hasOwnProperty('wrench')) {
        this.wrench = initObj.wrench
      }
      else {
        this.wrench = new Array(6).fill(0);
      }
      if (initObj.hasOwnProperty('measured_torque')) {
        this.measured_torque = initObj.measured_torque
      }
      else {
        this.measured_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('estimated_external_joint_torque')) {
        this.estimated_external_joint_torque = initObj.estimated_external_joint_torque
      }
      else {
        this.estimated_external_joint_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('previous_torque')) {
        this.previous_torque = initObj.previous_torque
      }
      else {
        this.previous_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('calculated_torque')) {
        this.calculated_torque = initObj.calculated_torque
      }
      else {
        this.calculated_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('commanded_torque')) {
        this.commanded_torque = initObj.commanded_torque
      }
      else {
        this.commanded_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('torque_limited')) {
        this.torque_limited = initObj.torque_limited
      }
      else {
        this.torque_limited = false;
      }
      if (initObj.hasOwnProperty('trajectory_active')) {
        this.trajectory_active = initObj.trajectory_active
      }
      else {
        this.trajectory_active = false;
      }
      if (initObj.hasOwnProperty('trajectory_velocity_limit')) {
        this.trajectory_velocity_limit = initObj.trajectory_velocity_limit
      }
      else {
        this.trajectory_velocity_limit = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('p_goal')) {
        this.p_goal = initObj.p_goal
      }
      else {
        this.p_goal = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('p')) {
        this.p = initObj.p
      }
      else {
        this.p = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('dp')) {
        this.dp = initObj.dp
      }
      else {
        this.dp = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('p_des')) {
        this.p_des = initObj.p_des
      }
      else {
        this.p_des = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('dp_des')) {
        this.dp_des = initObj.dp_des
      }
      else {
        this.dp_des = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('ddp_des')) {
        this.ddp_des = initObj.ddp_des
      }
      else {
        this.ddp_des = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('p_n')) {
        this.p_n = initObj.p_n
      }
      else {
        this.p_n = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('dp_n')) {
        this.dp_n = initObj.dp_n
      }
      else {
        this.dp_n = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('p_des_minus_p_n')) {
        this.p_des_minus_p_n = initObj.p_des_minus_p_n
      }
      else {
        this.p_des_minus_p_n = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('p_des_minus_p')) {
        this.p_des_minus_p = initObj.p_des_minus_p
      }
      else {
        this.p_des_minus_p = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('p_n_minus_p')) {
        this.p_n_minus_p = initObj.p_n_minus_p
      }
      else {
        this.p_n_minus_p = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('external_force')) {
        this.external_force = initObj.external_force
      }
      else {
        this.external_force = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('external_moment')) {
        this.external_moment = initObj.external_moment
      }
      else {
        this.external_moment = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('orientation_error')) {
        this.orientation_error = initObj.orientation_error
      }
      else {
        this.orientation_error = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_orientation_error')) {
        this.nominal_orientation_error = initObj.nominal_orientation_error
      }
      else {
        this.nominal_orientation_error = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('angular_velocity')) {
        this.angular_velocity = initObj.angular_velocity
      }
      else {
        this.angular_velocity = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_angular_velocity')) {
        this.nominal_angular_velocity = initObj.nominal_angular_velocity
      }
      else {
        this.nominal_angular_velocity = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('q')) {
        this.q = initObj.q
      }
      else {
        this.q = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('dq')) {
        this.dq = initObj.dq
      }
      else {
        this.dq = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_q')) {
        this.nominal_q = initObj.nominal_q
      }
      else {
        this.nominal_q = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_dq')) {
        this.nominal_dq = initObj.nominal_dq
      }
      else {
        this.nominal_dq = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_q_next')) {
        this.nominal_q_next = initObj.nominal_q_next
      }
      else {
        this.nominal_q_next = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_dq_next')) {
        this.nominal_dq_next = initObj.nominal_dq_next
      }
      else {
        this.nominal_dq_next = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_ddq')) {
        this.nominal_ddq = initObj.nominal_ddq
      }
      else {
        this.nominal_ddq = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('tracking_error')) {
        this.tracking_error = initObj.tracking_error
      }
      else {
        this.tracking_error = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('tracking_velocity_error')) {
        this.tracking_velocity_error = initObj.tracking_velocity_error
      }
      else {
        this.tracking_velocity_error = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('tracking_error_integral')) {
        this.tracking_error_integral = initObj.tracking_error_integral
      }
      else {
        this.tracking_error_integral = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('tracking_velocity_gain')) {
        this.tracking_velocity_gain = initObj.tracking_velocity_gain
      }
      else {
        this.tracking_velocity_gain = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('tracking_position_gain')) {
        this.tracking_position_gain = initObj.tracking_position_gain
      }
      else {
        this.tracking_position_gain = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('tracking_integral_gain')) {
        this.tracking_integral_gain = initObj.tracking_integral_gain
      }
      else {
        this.tracking_integral_gain = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('cartesian_tracking_enabled')) {
        this.cartesian_tracking_enabled = initObj.cartesian_tracking_enabled
      }
      else {
        this.cartesian_tracking_enabled = false;
      }
      if (initObj.hasOwnProperty('cartesian_tracking_error')) {
        this.cartesian_tracking_error = initObj.cartesian_tracking_error
      }
      else {
        this.cartesian_tracking_error = new Array(6).fill(0);
      }
      if (initObj.hasOwnProperty('cartesian_tracking_velocity_error')) {
        this.cartesian_tracking_velocity_error = initObj.cartesian_tracking_velocity_error
      }
      else {
        this.cartesian_tracking_velocity_error = new Array(6).fill(0);
      }
      if (initObj.hasOwnProperty('cartesian_tracking_integral')) {
        this.cartesian_tracking_integral = initObj.cartesian_tracking_integral
      }
      else {
        this.cartesian_tracking_integral = new Array(6).fill(0);
      }
      if (initObj.hasOwnProperty('cartesian_compensation_wrench')) {
        this.cartesian_compensation_wrench = initObj.cartesian_compensation_wrench
      }
      else {
        this.cartesian_compensation_wrench = new Array(6).fill(0);
      }
      if (initObj.hasOwnProperty('cartesian_tracking_velocity_gain')) {
        this.cartesian_tracking_velocity_gain = initObj.cartesian_tracking_velocity_gain
      }
      else {
        this.cartesian_tracking_velocity_gain = new Array(6).fill(0);
      }
      if (initObj.hasOwnProperty('cartesian_tracking_position_gain')) {
        this.cartesian_tracking_position_gain = initObj.cartesian_tracking_position_gain
      }
      else {
        this.cartesian_tracking_position_gain = new Array(6).fill(0);
      }
      if (initObj.hasOwnProperty('cartesian_tracking_integral_gain')) {
        this.cartesian_tracking_integral_gain = initObj.cartesian_tracking_integral_gain
      }
      else {
        this.cartesian_tracking_integral_gain = new Array(6).fill(0);
      }
      if (initObj.hasOwnProperty('task_stiffness')) {
        this.task_stiffness = initObj.task_stiffness
      }
      else {
        this.task_stiffness = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('task_damping')) {
        this.task_damping = initObj.task_damping
      }
      else {
        this.task_damping = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('external_joint_torque')) {
        this.external_joint_torque = initObj.external_joint_torque
      }
      else {
        this.external_joint_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_control_torque')) {
        this.nominal_control_torque = initObj.nominal_control_torque
      }
      else {
        this.nominal_control_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('compensation_torque')) {
        this.compensation_torque = initObj.compensation_torque
      }
      else {
        this.compensation_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('auxiliary_torque')) {
        this.auxiliary_torque = initObj.auxiliary_torque
      }
      else {
        this.auxiliary_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('orientation_torque')) {
        this.orientation_torque = initObj.orientation_torque
      }
      else {
        this.orientation_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('bidirectional_torque')) {
        this.bidirectional_torque = initObj.bidirectional_torque
      }
      else {
        this.bidirectional_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_bidirectional_torque_applied')) {
        this.nominal_bidirectional_torque_applied = initObj.nominal_bidirectional_torque_applied
      }
      else {
        this.nominal_bidirectional_torque_applied = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nullspace_torque')) {
        this.nullspace_torque = initObj.nullspace_torque
      }
      else {
        this.nullspace_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_nullspace_torque')) {
        this.nominal_nullspace_torque = initObj.nominal_nullspace_torque
      }
      else {
        this.nominal_nullspace_torque = new Array(7).fill(0);
      }
      if (initObj.hasOwnProperty('nullspace_task_leakage')) {
        this.nullspace_task_leakage = initObj.nullspace_task_leakage
      }
      else {
        this.nullspace_task_leakage = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('nominal_nullspace_task_leakage')) {
        this.nominal_nullspace_task_leakage = initObj.nominal_nullspace_task_leakage
      }
      else {
        this.nominal_nullspace_task_leakage = new Array(3).fill(0);
      }
      if (initObj.hasOwnProperty('alpha')) {
        this.alpha = initObj.alpha
      }
      else {
        this.alpha = 0.0;
      }
      if (initObj.hasOwnProperty('alpha_previous')) {
        this.alpha_previous = initObj.alpha_previous
      }
      else {
        this.alpha_previous = 0.0;
      }
      if (initObj.hasOwnProperty('alpha_dot')) {
        this.alpha_dot = initObj.alpha_dot
      }
      else {
        this.alpha_dot = 0.0;
      }
      if (initObj.hasOwnProperty('rho')) {
        this.rho = initObj.rho
      }
      else {
        this.rho = 0.0;
      }
      if (initObj.hasOwnProperty('rho_previous')) {
        this.rho_previous = initObj.rho_previous
      }
      else {
        this.rho_previous = 0.0;
      }
      if (initObj.hasOwnProperty('rho_dot')) {
        this.rho_dot = initObj.rho_dot
      }
      else {
        this.rho_dot = 0.0;
      }
      if (initObj.hasOwnProperty('rho_energy_candidate')) {
        this.rho_energy_candidate = initObj.rho_energy_candidate
      }
      else {
        this.rho_energy_candidate = 0.0;
      }
      if (initObj.hasOwnProperty('gamma')) {
        this.gamma = initObj.gamma
      }
      else {
        this.gamma = 0.0;
      }
      if (initObj.hasOwnProperty('beta')) {
        this.beta = initObj.beta
      }
      else {
        this.beta = 0.0;
      }
      if (initObj.hasOwnProperty('beta_requested')) {
        this.beta_requested = initObj.beta_requested
      }
      else {
        this.beta_requested = 0.0;
      }
      if (initObj.hasOwnProperty('tank_charge_switch')) {
        this.tank_charge_switch = initObj.tank_charge_switch
      }
      else {
        this.tank_charge_switch = false;
      }
      if (initObj.hasOwnProperty('stiffness_recovery_switch')) {
        this.stiffness_recovery_switch = initObj.stiffness_recovery_switch
      }
      else {
        this.stiffness_recovery_switch = false;
      }
      if (initObj.hasOwnProperty('tank_at_lower_bound')) {
        this.tank_at_lower_bound = initObj.tank_at_lower_bound
      }
      else {
        this.tank_at_lower_bound = false;
      }
      if (initObj.hasOwnProperty('rho_energy_candidate_valid')) {
        this.rho_energy_candidate_valid = initObj.rho_energy_candidate_valid
      }
      else {
        this.rho_energy_candidate_valid = false;
      }
      if (initObj.hasOwnProperty('rho_within_bounds')) {
        this.rho_within_bounds = initObj.rho_within_bounds
      }
      else {
        this.rho_within_bounds = false;
      }
      if (initObj.hasOwnProperty('real_energy_constraint_satisfied')) {
        this.real_energy_constraint_satisfied = initObj.real_energy_constraint_satisfied
      }
      else {
        this.real_energy_constraint_satisfied = false;
      }
      if (initObj.hasOwnProperty('beta_saturated')) {
        this.beta_saturated = initObj.beta_saturated
      }
      else {
        this.beta_saturated = false;
      }
      if (initObj.hasOwnProperty('motion_power_limit_satisfied')) {
        this.motion_power_limit_satisfied = initObj.motion_power_limit_satisfied
      }
      else {
        this.motion_power_limit_satisfied = false;
      }
      if (initObj.hasOwnProperty('tank_below_lower_bound')) {
        this.tank_below_lower_bound = initObj.tank_below_lower_bound
      }
      else {
        this.tank_below_lower_bound = false;
      }
      if (initObj.hasOwnProperty('tank_zero_clamped')) {
        this.tank_zero_clamped = initObj.tank_zero_clamped
      }
      else {
        this.tank_zero_clamped = false;
      }
      if (initObj.hasOwnProperty('tank_upper_clamped')) {
        this.tank_upper_clamped = initObj.tank_upper_clamped
      }
      else {
        this.tank_upper_clamped = false;
      }
      if (initObj.hasOwnProperty('external_error_power_a')) {
        this.external_error_power_a = initObj.external_error_power_a
      }
      else {
        this.external_error_power_a = 0.0;
      }
      if (initObj.hasOwnProperty('compensation_error_power_b')) {
        this.compensation_error_power_b = initObj.compensation_error_power_b
      }
      else {
        this.compensation_error_power_b = 0.0;
      }
      if (initObj.hasOwnProperty('task_power_preview')) {
        this.task_power_preview = initObj.task_power_preview
      }
      else {
        this.task_power_preview = 0.0;
      }
      if (initObj.hasOwnProperty('task_power_unscaled')) {
        this.task_power_unscaled = initObj.task_power_unscaled
      }
      else {
        this.task_power_unscaled = 0.0;
      }
      if (initObj.hasOwnProperty('spring_power')) {
        this.spring_power = initObj.spring_power
      }
      else {
        this.spring_power = 0.0;
      }
      if (initObj.hasOwnProperty('task_power')) {
        this.task_power = initObj.task_power
      }
      else {
        this.task_power = 0.0;
      }
      if (initObj.hasOwnProperty('damping_power')) {
        this.damping_power = initObj.damping_power
      }
      else {
        this.damping_power = 0.0;
      }
      if (initObj.hasOwnProperty('gamma_dissipation_power')) {
        this.gamma_dissipation_power = initObj.gamma_dissipation_power
      }
      else {
        this.gamma_dissipation_power = 0.0;
      }
      if (initObj.hasOwnProperty('bidirectional_power')) {
        this.bidirectional_power = initObj.bidirectional_power
      }
      else {
        this.bidirectional_power = 0.0;
      }
      if (initObj.hasOwnProperty('storage_difference_a')) {
        this.storage_difference_a = initObj.storage_difference_a
      }
      else {
        this.storage_difference_a = 0.0;
      }
      if (initObj.hasOwnProperty('alpha_accounting_coefficient')) {
        this.alpha_accounting_coefficient = initObj.alpha_accounting_coefficient
      }
      else {
        this.alpha_accounting_coefficient = 0.0;
      }
      if (initObj.hasOwnProperty('potential_coefficient_b')) {
        this.potential_coefficient_b = initObj.potential_coefficient_b
      }
      else {
        this.potential_coefficient_b = 0.0;
      }
      if (initObj.hasOwnProperty('alpha_change_energy')) {
        this.alpha_change_energy = initObj.alpha_change_energy
      }
      else {
        this.alpha_change_energy = 0.0;
      }
      if (initObj.hasOwnProperty('rho_change_energy')) {
        this.rho_change_energy = initObj.rho_change_energy
      }
      else {
        this.rho_change_energy = 0.0;
      }
      if (initObj.hasOwnProperty('alpha_change_power')) {
        this.alpha_change_power = initObj.alpha_change_power
      }
      else {
        this.alpha_change_power = 0.0;
      }
      if (initObj.hasOwnProperty('rho_change_power')) {
        this.rho_change_power = initObj.rho_change_power
      }
      else {
        this.rho_change_power = 0.0;
      }
      if (initObj.hasOwnProperty('bidirectional_draw_power')) {
        this.bidirectional_draw_power = initObj.bidirectional_draw_power
      }
      else {
        this.bidirectional_draw_power = 0.0;
      }
      if (initObj.hasOwnProperty('alpha_draw_power')) {
        this.alpha_draw_power = initObj.alpha_draw_power
      }
      else {
        this.alpha_draw_power = 0.0;
      }
      if (initObj.hasOwnProperty('rho_draw_power')) {
        this.rho_draw_power = initObj.rho_draw_power
      }
      else {
        this.rho_draw_power = 0.0;
      }
      if (initObj.hasOwnProperty('reference_input_power')) {
        this.reference_input_power = initObj.reference_input_power
      }
      else {
        this.reference_input_power = 0.0;
      }
      if (initObj.hasOwnProperty('nullspace_power')) {
        this.nullspace_power = initObj.nullspace_power
      }
      else {
        this.nullspace_power = 0.0;
      }
      if (initObj.hasOwnProperty('nominal_nullspace_power')) {
        this.nominal_nullspace_power = initObj.nominal_nullspace_power
      }
      else {
        this.nominal_nullspace_power = 0.0;
      }
      if (initObj.hasOwnProperty('weighted_nullspace_power')) {
        this.weighted_nullspace_power = initObj.weighted_nullspace_power
      }
      else {
        this.weighted_nullspace_power = 0.0;
      }
      if (initObj.hasOwnProperty('nominal_storage')) {
        this.nominal_storage = initObj.nominal_storage
      }
      else {
        this.nominal_storage = 0.0;
      }
      if (initObj.hasOwnProperty('real_storage')) {
        this.real_storage = initObj.real_storage
      }
      else {
        this.real_storage = 0.0;
      }
      if (initObj.hasOwnProperty('blended_storage')) {
        this.blended_storage = initObj.blended_storage
      }
      else {
        this.blended_storage = 0.0;
      }
      if (initObj.hasOwnProperty('real_kinetic_energy')) {
        this.real_kinetic_energy = initObj.real_kinetic_energy
      }
      else {
        this.real_kinetic_energy = 0.0;
      }
      if (initObj.hasOwnProperty('nominal_unscaled_potential')) {
        this.nominal_unscaled_potential = initObj.nominal_unscaled_potential
      }
      else {
        this.nominal_unscaled_potential = 0.0;
      }
      if (initObj.hasOwnProperty('real_unscaled_potential')) {
        this.real_unscaled_potential = initObj.real_unscaled_potential
      }
      else {
        this.real_unscaled_potential = 0.0;
      }
      if (initObj.hasOwnProperty('real_energy')) {
        this.real_energy = initObj.real_energy
      }
      else {
        this.real_energy = 0.0;
      }
      if (initObj.hasOwnProperty('real_energy_at_rho_one')) {
        this.real_energy_at_rho_one = initObj.real_energy_at_rho_one
      }
      else {
        this.real_energy_at_rho_one = 0.0;
      }
      if (initObj.hasOwnProperty('motion_power_at_beta_one')) {
        this.motion_power_at_beta_one = initObj.motion_power_at_beta_one
      }
      else {
        this.motion_power_at_beta_one = 0.0;
      }
      if (initObj.hasOwnProperty('motion_power')) {
        this.motion_power = initObj.motion_power
      }
      else {
        this.motion_power = 0.0;
      }
      if (initObj.hasOwnProperty('tank_energy_before')) {
        this.tank_energy_before = initObj.tank_energy_before
      }
      else {
        this.tank_energy_before = 0.0;
      }
      if (initObj.hasOwnProperty('tank_energy_unclamped')) {
        this.tank_energy_unclamped = initObj.tank_energy_unclamped
      }
      else {
        this.tank_energy_unclamped = 0.0;
      }
      if (initObj.hasOwnProperty('tank_energy')) {
        this.tank_energy = initObj.tank_energy
      }
      else {
        this.tank_energy = 0.0;
      }
      if (initObj.hasOwnProperty('tank_recovery_power')) {
        this.tank_recovery_power = initObj.tank_recovery_power
      }
      else {
        this.tank_recovery_power = 0.0;
      }
      if (initObj.hasOwnProperty('tank_charge_power')) {
        this.tank_charge_power = initObj.tank_charge_power
      }
      else {
        this.tank_charge_power = 0.0;
      }
      if (initObj.hasOwnProperty('tank_draw_power')) {
        this.tank_draw_power = initObj.tank_draw_power
      }
      else {
        this.tank_draw_power = 0.0;
      }
      if (initObj.hasOwnProperty('tank_net_power')) {
        this.tank_net_power = initObj.tank_net_power
      }
      else {
        this.tank_net_power = 0.0;
      }
      if (initObj.hasOwnProperty('tank_clamp_energy_correction')) {
        this.tank_clamp_energy_correction = initObj.tank_clamp_energy_correction
      }
      else {
        this.tank_clamp_energy_correction = 0.0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type GrindingDiagnostics
    // Serialize message field [header]
    bufferOffset = std_msgs.msg.Header.serialize(obj.header, buffer, bufferOffset);
    // Serialize message field [run_id]
    bufferOffset = _serializer.uint32(obj.run_id, buffer, bufferOffset);
    // Serialize message field [cycle]
    bufferOffset = _serializer.uint64(obj.cycle, buffer, bufferOffset);
    // Serialize message field [publish_drops]
    bufferOffset = _serializer.uint64(obj.publish_drops, buffer, bufferOffset);
    // Serialize message field [status]
    bufferOffset = _serializer.uint8(obj.status, buffer, bufferOffset);
    // Serialize message field [algorithm_status]
    bufferOffset = _serializer.uint8(obj.algorithm_status, buffer, bufferOffset);
    // Serialize message field [diagnostics_valid]
    bufferOffset = _serializer.bool(obj.diagnostics_valid, buffer, bufferOffset);
    // Serialize message field [period]
    bufferOffset = _serializer.float64(obj.period, buffer, bufferOffset);
    // Serialize message field [wrench_valid]
    bufferOffset = _serializer.bool(obj.wrench_valid, buffer, bufferOffset);
    // Serialize message field [wrench_fresh]
    bufferOffset = _serializer.bool(obj.wrench_fresh, buffer, bufferOffset);
    // Serialize message field [wrench_age]
    bufferOffset = _serializer.float64(obj.wrench_age, buffer, bufferOffset);
    // Check that the constant length array field [wrench] has the right length
    if (obj.wrench.length !== 6) {
      throw new Error('Unable to serialize array field wrench - length must be 6')
    }
    // Serialize message field [wrench]
    bufferOffset = _arraySerializer.float64(obj.wrench, buffer, bufferOffset, 6);
    // Check that the constant length array field [measured_torque] has the right length
    if (obj.measured_torque.length !== 7) {
      throw new Error('Unable to serialize array field measured_torque - length must be 7')
    }
    // Serialize message field [measured_torque]
    bufferOffset = _arraySerializer.float64(obj.measured_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [estimated_external_joint_torque] has the right length
    if (obj.estimated_external_joint_torque.length !== 7) {
      throw new Error('Unable to serialize array field estimated_external_joint_torque - length must be 7')
    }
    // Serialize message field [estimated_external_joint_torque]
    bufferOffset = _arraySerializer.float64(obj.estimated_external_joint_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [previous_torque] has the right length
    if (obj.previous_torque.length !== 7) {
      throw new Error('Unable to serialize array field previous_torque - length must be 7')
    }
    // Serialize message field [previous_torque]
    bufferOffset = _arraySerializer.float64(obj.previous_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [calculated_torque] has the right length
    if (obj.calculated_torque.length !== 7) {
      throw new Error('Unable to serialize array field calculated_torque - length must be 7')
    }
    // Serialize message field [calculated_torque]
    bufferOffset = _arraySerializer.float64(obj.calculated_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [commanded_torque] has the right length
    if (obj.commanded_torque.length !== 7) {
      throw new Error('Unable to serialize array field commanded_torque - length must be 7')
    }
    // Serialize message field [commanded_torque]
    bufferOffset = _arraySerializer.float64(obj.commanded_torque, buffer, bufferOffset, 7);
    // Serialize message field [torque_limited]
    bufferOffset = _serializer.bool(obj.torque_limited, buffer, bufferOffset);
    // Serialize message field [trajectory_active]
    bufferOffset = _serializer.bool(obj.trajectory_active, buffer, bufferOffset);
    // Check that the constant length array field [trajectory_velocity_limit] has the right length
    if (obj.trajectory_velocity_limit.length !== 3) {
      throw new Error('Unable to serialize array field trajectory_velocity_limit - length must be 3')
    }
    // Serialize message field [trajectory_velocity_limit]
    bufferOffset = _arraySerializer.float64(obj.trajectory_velocity_limit, buffer, bufferOffset, 3);
    // Check that the constant length array field [p_goal] has the right length
    if (obj.p_goal.length !== 3) {
      throw new Error('Unable to serialize array field p_goal - length must be 3')
    }
    // Serialize message field [p_goal]
    bufferOffset = _arraySerializer.float64(obj.p_goal, buffer, bufferOffset, 3);
    // Check that the constant length array field [p] has the right length
    if (obj.p.length !== 3) {
      throw new Error('Unable to serialize array field p - length must be 3')
    }
    // Serialize message field [p]
    bufferOffset = _arraySerializer.float64(obj.p, buffer, bufferOffset, 3);
    // Check that the constant length array field [dp] has the right length
    if (obj.dp.length !== 3) {
      throw new Error('Unable to serialize array field dp - length must be 3')
    }
    // Serialize message field [dp]
    bufferOffset = _arraySerializer.float64(obj.dp, buffer, bufferOffset, 3);
    // Check that the constant length array field [p_des] has the right length
    if (obj.p_des.length !== 3) {
      throw new Error('Unable to serialize array field p_des - length must be 3')
    }
    // Serialize message field [p_des]
    bufferOffset = _arraySerializer.float64(obj.p_des, buffer, bufferOffset, 3);
    // Check that the constant length array field [dp_des] has the right length
    if (obj.dp_des.length !== 3) {
      throw new Error('Unable to serialize array field dp_des - length must be 3')
    }
    // Serialize message field [dp_des]
    bufferOffset = _arraySerializer.float64(obj.dp_des, buffer, bufferOffset, 3);
    // Check that the constant length array field [ddp_des] has the right length
    if (obj.ddp_des.length !== 3) {
      throw new Error('Unable to serialize array field ddp_des - length must be 3')
    }
    // Serialize message field [ddp_des]
    bufferOffset = _arraySerializer.float64(obj.ddp_des, buffer, bufferOffset, 3);
    // Check that the constant length array field [p_n] has the right length
    if (obj.p_n.length !== 3) {
      throw new Error('Unable to serialize array field p_n - length must be 3')
    }
    // Serialize message field [p_n]
    bufferOffset = _arraySerializer.float64(obj.p_n, buffer, bufferOffset, 3);
    // Check that the constant length array field [dp_n] has the right length
    if (obj.dp_n.length !== 3) {
      throw new Error('Unable to serialize array field dp_n - length must be 3')
    }
    // Serialize message field [dp_n]
    bufferOffset = _arraySerializer.float64(obj.dp_n, buffer, bufferOffset, 3);
    // Check that the constant length array field [p_des_minus_p_n] has the right length
    if (obj.p_des_minus_p_n.length !== 3) {
      throw new Error('Unable to serialize array field p_des_minus_p_n - length must be 3')
    }
    // Serialize message field [p_des_minus_p_n]
    bufferOffset = _arraySerializer.float64(obj.p_des_minus_p_n, buffer, bufferOffset, 3);
    // Check that the constant length array field [p_des_minus_p] has the right length
    if (obj.p_des_minus_p.length !== 3) {
      throw new Error('Unable to serialize array field p_des_minus_p - length must be 3')
    }
    // Serialize message field [p_des_minus_p]
    bufferOffset = _arraySerializer.float64(obj.p_des_minus_p, buffer, bufferOffset, 3);
    // Check that the constant length array field [p_n_minus_p] has the right length
    if (obj.p_n_minus_p.length !== 3) {
      throw new Error('Unable to serialize array field p_n_minus_p - length must be 3')
    }
    // Serialize message field [p_n_minus_p]
    bufferOffset = _arraySerializer.float64(obj.p_n_minus_p, buffer, bufferOffset, 3);
    // Check that the constant length array field [external_force] has the right length
    if (obj.external_force.length !== 3) {
      throw new Error('Unable to serialize array field external_force - length must be 3')
    }
    // Serialize message field [external_force]
    bufferOffset = _arraySerializer.float64(obj.external_force, buffer, bufferOffset, 3);
    // Check that the constant length array field [external_moment] has the right length
    if (obj.external_moment.length !== 3) {
      throw new Error('Unable to serialize array field external_moment - length must be 3')
    }
    // Serialize message field [external_moment]
    bufferOffset = _arraySerializer.float64(obj.external_moment, buffer, bufferOffset, 3);
    // Check that the constant length array field [orientation_error] has the right length
    if (obj.orientation_error.length !== 3) {
      throw new Error('Unable to serialize array field orientation_error - length must be 3')
    }
    // Serialize message field [orientation_error]
    bufferOffset = _arraySerializer.float64(obj.orientation_error, buffer, bufferOffset, 3);
    // Check that the constant length array field [nominal_orientation_error] has the right length
    if (obj.nominal_orientation_error.length !== 3) {
      throw new Error('Unable to serialize array field nominal_orientation_error - length must be 3')
    }
    // Serialize message field [nominal_orientation_error]
    bufferOffset = _arraySerializer.float64(obj.nominal_orientation_error, buffer, bufferOffset, 3);
    // Check that the constant length array field [angular_velocity] has the right length
    if (obj.angular_velocity.length !== 3) {
      throw new Error('Unable to serialize array field angular_velocity - length must be 3')
    }
    // Serialize message field [angular_velocity]
    bufferOffset = _arraySerializer.float64(obj.angular_velocity, buffer, bufferOffset, 3);
    // Check that the constant length array field [nominal_angular_velocity] has the right length
    if (obj.nominal_angular_velocity.length !== 3) {
      throw new Error('Unable to serialize array field nominal_angular_velocity - length must be 3')
    }
    // Serialize message field [nominal_angular_velocity]
    bufferOffset = _arraySerializer.float64(obj.nominal_angular_velocity, buffer, bufferOffset, 3);
    // Check that the constant length array field [q] has the right length
    if (obj.q.length !== 7) {
      throw new Error('Unable to serialize array field q - length must be 7')
    }
    // Serialize message field [q]
    bufferOffset = _arraySerializer.float64(obj.q, buffer, bufferOffset, 7);
    // Check that the constant length array field [dq] has the right length
    if (obj.dq.length !== 7) {
      throw new Error('Unable to serialize array field dq - length must be 7')
    }
    // Serialize message field [dq]
    bufferOffset = _arraySerializer.float64(obj.dq, buffer, bufferOffset, 7);
    // Check that the constant length array field [nominal_q] has the right length
    if (obj.nominal_q.length !== 7) {
      throw new Error('Unable to serialize array field nominal_q - length must be 7')
    }
    // Serialize message field [nominal_q]
    bufferOffset = _arraySerializer.float64(obj.nominal_q, buffer, bufferOffset, 7);
    // Check that the constant length array field [nominal_dq] has the right length
    if (obj.nominal_dq.length !== 7) {
      throw new Error('Unable to serialize array field nominal_dq - length must be 7')
    }
    // Serialize message field [nominal_dq]
    bufferOffset = _arraySerializer.float64(obj.nominal_dq, buffer, bufferOffset, 7);
    // Check that the constant length array field [nominal_q_next] has the right length
    if (obj.nominal_q_next.length !== 7) {
      throw new Error('Unable to serialize array field nominal_q_next - length must be 7')
    }
    // Serialize message field [nominal_q_next]
    bufferOffset = _arraySerializer.float64(obj.nominal_q_next, buffer, bufferOffset, 7);
    // Check that the constant length array field [nominal_dq_next] has the right length
    if (obj.nominal_dq_next.length !== 7) {
      throw new Error('Unable to serialize array field nominal_dq_next - length must be 7')
    }
    // Serialize message field [nominal_dq_next]
    bufferOffset = _arraySerializer.float64(obj.nominal_dq_next, buffer, bufferOffset, 7);
    // Check that the constant length array field [nominal_ddq] has the right length
    if (obj.nominal_ddq.length !== 7) {
      throw new Error('Unable to serialize array field nominal_ddq - length must be 7')
    }
    // Serialize message field [nominal_ddq]
    bufferOffset = _arraySerializer.float64(obj.nominal_ddq, buffer, bufferOffset, 7);
    // Check that the constant length array field [tracking_error] has the right length
    if (obj.tracking_error.length !== 7) {
      throw new Error('Unable to serialize array field tracking_error - length must be 7')
    }
    // Serialize message field [tracking_error]
    bufferOffset = _arraySerializer.float64(obj.tracking_error, buffer, bufferOffset, 7);
    // Check that the constant length array field [tracking_velocity_error] has the right length
    if (obj.tracking_velocity_error.length !== 7) {
      throw new Error('Unable to serialize array field tracking_velocity_error - length must be 7')
    }
    // Serialize message field [tracking_velocity_error]
    bufferOffset = _arraySerializer.float64(obj.tracking_velocity_error, buffer, bufferOffset, 7);
    // Check that the constant length array field [tracking_error_integral] has the right length
    if (obj.tracking_error_integral.length !== 7) {
      throw new Error('Unable to serialize array field tracking_error_integral - length must be 7')
    }
    // Serialize message field [tracking_error_integral]
    bufferOffset = _arraySerializer.float64(obj.tracking_error_integral, buffer, bufferOffset, 7);
    // Check that the constant length array field [tracking_velocity_gain] has the right length
    if (obj.tracking_velocity_gain.length !== 7) {
      throw new Error('Unable to serialize array field tracking_velocity_gain - length must be 7')
    }
    // Serialize message field [tracking_velocity_gain]
    bufferOffset = _arraySerializer.float64(obj.tracking_velocity_gain, buffer, bufferOffset, 7);
    // Check that the constant length array field [tracking_position_gain] has the right length
    if (obj.tracking_position_gain.length !== 7) {
      throw new Error('Unable to serialize array field tracking_position_gain - length must be 7')
    }
    // Serialize message field [tracking_position_gain]
    bufferOffset = _arraySerializer.float64(obj.tracking_position_gain, buffer, bufferOffset, 7);
    // Check that the constant length array field [tracking_integral_gain] has the right length
    if (obj.tracking_integral_gain.length !== 7) {
      throw new Error('Unable to serialize array field tracking_integral_gain - length must be 7')
    }
    // Serialize message field [tracking_integral_gain]
    bufferOffset = _arraySerializer.float64(obj.tracking_integral_gain, buffer, bufferOffset, 7);
    // Serialize message field [cartesian_tracking_enabled]
    bufferOffset = _serializer.bool(obj.cartesian_tracking_enabled, buffer, bufferOffset);
    // Check that the constant length array field [cartesian_tracking_error] has the right length
    if (obj.cartesian_tracking_error.length !== 6) {
      throw new Error('Unable to serialize array field cartesian_tracking_error - length must be 6')
    }
    // Serialize message field [cartesian_tracking_error]
    bufferOffset = _arraySerializer.float64(obj.cartesian_tracking_error, buffer, bufferOffset, 6);
    // Check that the constant length array field [cartesian_tracking_velocity_error] has the right length
    if (obj.cartesian_tracking_velocity_error.length !== 6) {
      throw new Error('Unable to serialize array field cartesian_tracking_velocity_error - length must be 6')
    }
    // Serialize message field [cartesian_tracking_velocity_error]
    bufferOffset = _arraySerializer.float64(obj.cartesian_tracking_velocity_error, buffer, bufferOffset, 6);
    // Check that the constant length array field [cartesian_tracking_integral] has the right length
    if (obj.cartesian_tracking_integral.length !== 6) {
      throw new Error('Unable to serialize array field cartesian_tracking_integral - length must be 6')
    }
    // Serialize message field [cartesian_tracking_integral]
    bufferOffset = _arraySerializer.float64(obj.cartesian_tracking_integral, buffer, bufferOffset, 6);
    // Check that the constant length array field [cartesian_compensation_wrench] has the right length
    if (obj.cartesian_compensation_wrench.length !== 6) {
      throw new Error('Unable to serialize array field cartesian_compensation_wrench - length must be 6')
    }
    // Serialize message field [cartesian_compensation_wrench]
    bufferOffset = _arraySerializer.float64(obj.cartesian_compensation_wrench, buffer, bufferOffset, 6);
    // Check that the constant length array field [cartesian_tracking_velocity_gain] has the right length
    if (obj.cartesian_tracking_velocity_gain.length !== 6) {
      throw new Error('Unable to serialize array field cartesian_tracking_velocity_gain - length must be 6')
    }
    // Serialize message field [cartesian_tracking_velocity_gain]
    bufferOffset = _arraySerializer.float64(obj.cartesian_tracking_velocity_gain, buffer, bufferOffset, 6);
    // Check that the constant length array field [cartesian_tracking_position_gain] has the right length
    if (obj.cartesian_tracking_position_gain.length !== 6) {
      throw new Error('Unable to serialize array field cartesian_tracking_position_gain - length must be 6')
    }
    // Serialize message field [cartesian_tracking_position_gain]
    bufferOffset = _arraySerializer.float64(obj.cartesian_tracking_position_gain, buffer, bufferOffset, 6);
    // Check that the constant length array field [cartesian_tracking_integral_gain] has the right length
    if (obj.cartesian_tracking_integral_gain.length !== 6) {
      throw new Error('Unable to serialize array field cartesian_tracking_integral_gain - length must be 6')
    }
    // Serialize message field [cartesian_tracking_integral_gain]
    bufferOffset = _arraySerializer.float64(obj.cartesian_tracking_integral_gain, buffer, bufferOffset, 6);
    // Check that the constant length array field [task_stiffness] has the right length
    if (obj.task_stiffness.length !== 3) {
      throw new Error('Unable to serialize array field task_stiffness - length must be 3')
    }
    // Serialize message field [task_stiffness]
    bufferOffset = _arraySerializer.float64(obj.task_stiffness, buffer, bufferOffset, 3);
    // Check that the constant length array field [task_damping] has the right length
    if (obj.task_damping.length !== 3) {
      throw new Error('Unable to serialize array field task_damping - length must be 3')
    }
    // Serialize message field [task_damping]
    bufferOffset = _arraySerializer.float64(obj.task_damping, buffer, bufferOffset, 3);
    // Check that the constant length array field [external_joint_torque] has the right length
    if (obj.external_joint_torque.length !== 7) {
      throw new Error('Unable to serialize array field external_joint_torque - length must be 7')
    }
    // Serialize message field [external_joint_torque]
    bufferOffset = _arraySerializer.float64(obj.external_joint_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [nominal_control_torque] has the right length
    if (obj.nominal_control_torque.length !== 7) {
      throw new Error('Unable to serialize array field nominal_control_torque - length must be 7')
    }
    // Serialize message field [nominal_control_torque]
    bufferOffset = _arraySerializer.float64(obj.nominal_control_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [compensation_torque] has the right length
    if (obj.compensation_torque.length !== 7) {
      throw new Error('Unable to serialize array field compensation_torque - length must be 7')
    }
    // Serialize message field [compensation_torque]
    bufferOffset = _arraySerializer.float64(obj.compensation_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [auxiliary_torque] has the right length
    if (obj.auxiliary_torque.length !== 7) {
      throw new Error('Unable to serialize array field auxiliary_torque - length must be 7')
    }
    // Serialize message field [auxiliary_torque]
    bufferOffset = _arraySerializer.float64(obj.auxiliary_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [orientation_torque] has the right length
    if (obj.orientation_torque.length !== 7) {
      throw new Error('Unable to serialize array field orientation_torque - length must be 7')
    }
    // Serialize message field [orientation_torque]
    bufferOffset = _arraySerializer.float64(obj.orientation_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [bidirectional_torque] has the right length
    if (obj.bidirectional_torque.length !== 7) {
      throw new Error('Unable to serialize array field bidirectional_torque - length must be 7')
    }
    // Serialize message field [bidirectional_torque]
    bufferOffset = _arraySerializer.float64(obj.bidirectional_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [nominal_bidirectional_torque_applied] has the right length
    if (obj.nominal_bidirectional_torque_applied.length !== 7) {
      throw new Error('Unable to serialize array field nominal_bidirectional_torque_applied - length must be 7')
    }
    // Serialize message field [nominal_bidirectional_torque_applied]
    bufferOffset = _arraySerializer.float64(obj.nominal_bidirectional_torque_applied, buffer, bufferOffset, 7);
    // Check that the constant length array field [nullspace_torque] has the right length
    if (obj.nullspace_torque.length !== 7) {
      throw new Error('Unable to serialize array field nullspace_torque - length must be 7')
    }
    // Serialize message field [nullspace_torque]
    bufferOffset = _arraySerializer.float64(obj.nullspace_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [nominal_nullspace_torque] has the right length
    if (obj.nominal_nullspace_torque.length !== 7) {
      throw new Error('Unable to serialize array field nominal_nullspace_torque - length must be 7')
    }
    // Serialize message field [nominal_nullspace_torque]
    bufferOffset = _arraySerializer.float64(obj.nominal_nullspace_torque, buffer, bufferOffset, 7);
    // Check that the constant length array field [nullspace_task_leakage] has the right length
    if (obj.nullspace_task_leakage.length !== 3) {
      throw new Error('Unable to serialize array field nullspace_task_leakage - length must be 3')
    }
    // Serialize message field [nullspace_task_leakage]
    bufferOffset = _arraySerializer.float64(obj.nullspace_task_leakage, buffer, bufferOffset, 3);
    // Check that the constant length array field [nominal_nullspace_task_leakage] has the right length
    if (obj.nominal_nullspace_task_leakage.length !== 3) {
      throw new Error('Unable to serialize array field nominal_nullspace_task_leakage - length must be 3')
    }
    // Serialize message field [nominal_nullspace_task_leakage]
    bufferOffset = _arraySerializer.float64(obj.nominal_nullspace_task_leakage, buffer, bufferOffset, 3);
    // Serialize message field [alpha]
    bufferOffset = _serializer.float64(obj.alpha, buffer, bufferOffset);
    // Serialize message field [alpha_previous]
    bufferOffset = _serializer.float64(obj.alpha_previous, buffer, bufferOffset);
    // Serialize message field [alpha_dot]
    bufferOffset = _serializer.float64(obj.alpha_dot, buffer, bufferOffset);
    // Serialize message field [rho]
    bufferOffset = _serializer.float64(obj.rho, buffer, bufferOffset);
    // Serialize message field [rho_previous]
    bufferOffset = _serializer.float64(obj.rho_previous, buffer, bufferOffset);
    // Serialize message field [rho_dot]
    bufferOffset = _serializer.float64(obj.rho_dot, buffer, bufferOffset);
    // Serialize message field [rho_energy_candidate]
    bufferOffset = _serializer.float64(obj.rho_energy_candidate, buffer, bufferOffset);
    // Serialize message field [gamma]
    bufferOffset = _serializer.float64(obj.gamma, buffer, bufferOffset);
    // Serialize message field [beta]
    bufferOffset = _serializer.float64(obj.beta, buffer, bufferOffset);
    // Serialize message field [beta_requested]
    bufferOffset = _serializer.float64(obj.beta_requested, buffer, bufferOffset);
    // Serialize message field [tank_charge_switch]
    bufferOffset = _serializer.bool(obj.tank_charge_switch, buffer, bufferOffset);
    // Serialize message field [stiffness_recovery_switch]
    bufferOffset = _serializer.bool(obj.stiffness_recovery_switch, buffer, bufferOffset);
    // Serialize message field [tank_at_lower_bound]
    bufferOffset = _serializer.bool(obj.tank_at_lower_bound, buffer, bufferOffset);
    // Serialize message field [rho_energy_candidate_valid]
    bufferOffset = _serializer.bool(obj.rho_energy_candidate_valid, buffer, bufferOffset);
    // Serialize message field [rho_within_bounds]
    bufferOffset = _serializer.bool(obj.rho_within_bounds, buffer, bufferOffset);
    // Serialize message field [real_energy_constraint_satisfied]
    bufferOffset = _serializer.bool(obj.real_energy_constraint_satisfied, buffer, bufferOffset);
    // Serialize message field [beta_saturated]
    bufferOffset = _serializer.bool(obj.beta_saturated, buffer, bufferOffset);
    // Serialize message field [motion_power_limit_satisfied]
    bufferOffset = _serializer.bool(obj.motion_power_limit_satisfied, buffer, bufferOffset);
    // Serialize message field [tank_below_lower_bound]
    bufferOffset = _serializer.bool(obj.tank_below_lower_bound, buffer, bufferOffset);
    // Serialize message field [tank_zero_clamped]
    bufferOffset = _serializer.bool(obj.tank_zero_clamped, buffer, bufferOffset);
    // Serialize message field [tank_upper_clamped]
    bufferOffset = _serializer.bool(obj.tank_upper_clamped, buffer, bufferOffset);
    // Serialize message field [external_error_power_a]
    bufferOffset = _serializer.float64(obj.external_error_power_a, buffer, bufferOffset);
    // Serialize message field [compensation_error_power_b]
    bufferOffset = _serializer.float64(obj.compensation_error_power_b, buffer, bufferOffset);
    // Serialize message field [task_power_preview]
    bufferOffset = _serializer.float64(obj.task_power_preview, buffer, bufferOffset);
    // Serialize message field [task_power_unscaled]
    bufferOffset = _serializer.float64(obj.task_power_unscaled, buffer, bufferOffset);
    // Serialize message field [spring_power]
    bufferOffset = _serializer.float64(obj.spring_power, buffer, bufferOffset);
    // Serialize message field [task_power]
    bufferOffset = _serializer.float64(obj.task_power, buffer, bufferOffset);
    // Serialize message field [damping_power]
    bufferOffset = _serializer.float64(obj.damping_power, buffer, bufferOffset);
    // Serialize message field [gamma_dissipation_power]
    bufferOffset = _serializer.float64(obj.gamma_dissipation_power, buffer, bufferOffset);
    // Serialize message field [bidirectional_power]
    bufferOffset = _serializer.float64(obj.bidirectional_power, buffer, bufferOffset);
    // Serialize message field [storage_difference_a]
    bufferOffset = _serializer.float64(obj.storage_difference_a, buffer, bufferOffset);
    // Serialize message field [alpha_accounting_coefficient]
    bufferOffset = _serializer.float64(obj.alpha_accounting_coefficient, buffer, bufferOffset);
    // Serialize message field [potential_coefficient_b]
    bufferOffset = _serializer.float64(obj.potential_coefficient_b, buffer, bufferOffset);
    // Serialize message field [alpha_change_energy]
    bufferOffset = _serializer.float64(obj.alpha_change_energy, buffer, bufferOffset);
    // Serialize message field [rho_change_energy]
    bufferOffset = _serializer.float64(obj.rho_change_energy, buffer, bufferOffset);
    // Serialize message field [alpha_change_power]
    bufferOffset = _serializer.float64(obj.alpha_change_power, buffer, bufferOffset);
    // Serialize message field [rho_change_power]
    bufferOffset = _serializer.float64(obj.rho_change_power, buffer, bufferOffset);
    // Serialize message field [bidirectional_draw_power]
    bufferOffset = _serializer.float64(obj.bidirectional_draw_power, buffer, bufferOffset);
    // Serialize message field [alpha_draw_power]
    bufferOffset = _serializer.float64(obj.alpha_draw_power, buffer, bufferOffset);
    // Serialize message field [rho_draw_power]
    bufferOffset = _serializer.float64(obj.rho_draw_power, buffer, bufferOffset);
    // Serialize message field [reference_input_power]
    bufferOffset = _serializer.float64(obj.reference_input_power, buffer, bufferOffset);
    // Serialize message field [nullspace_power]
    bufferOffset = _serializer.float64(obj.nullspace_power, buffer, bufferOffset);
    // Serialize message field [nominal_nullspace_power]
    bufferOffset = _serializer.float64(obj.nominal_nullspace_power, buffer, bufferOffset);
    // Serialize message field [weighted_nullspace_power]
    bufferOffset = _serializer.float64(obj.weighted_nullspace_power, buffer, bufferOffset);
    // Serialize message field [nominal_storage]
    bufferOffset = _serializer.float64(obj.nominal_storage, buffer, bufferOffset);
    // Serialize message field [real_storage]
    bufferOffset = _serializer.float64(obj.real_storage, buffer, bufferOffset);
    // Serialize message field [blended_storage]
    bufferOffset = _serializer.float64(obj.blended_storage, buffer, bufferOffset);
    // Serialize message field [real_kinetic_energy]
    bufferOffset = _serializer.float64(obj.real_kinetic_energy, buffer, bufferOffset);
    // Serialize message field [nominal_unscaled_potential]
    bufferOffset = _serializer.float64(obj.nominal_unscaled_potential, buffer, bufferOffset);
    // Serialize message field [real_unscaled_potential]
    bufferOffset = _serializer.float64(obj.real_unscaled_potential, buffer, bufferOffset);
    // Serialize message field [real_energy]
    bufferOffset = _serializer.float64(obj.real_energy, buffer, bufferOffset);
    // Serialize message field [real_energy_at_rho_one]
    bufferOffset = _serializer.float64(obj.real_energy_at_rho_one, buffer, bufferOffset);
    // Serialize message field [motion_power_at_beta_one]
    bufferOffset = _serializer.float64(obj.motion_power_at_beta_one, buffer, bufferOffset);
    // Serialize message field [motion_power]
    bufferOffset = _serializer.float64(obj.motion_power, buffer, bufferOffset);
    // Serialize message field [tank_energy_before]
    bufferOffset = _serializer.float64(obj.tank_energy_before, buffer, bufferOffset);
    // Serialize message field [tank_energy_unclamped]
    bufferOffset = _serializer.float64(obj.tank_energy_unclamped, buffer, bufferOffset);
    // Serialize message field [tank_energy]
    bufferOffset = _serializer.float64(obj.tank_energy, buffer, bufferOffset);
    // Serialize message field [tank_recovery_power]
    bufferOffset = _serializer.float64(obj.tank_recovery_power, buffer, bufferOffset);
    // Serialize message field [tank_charge_power]
    bufferOffset = _serializer.float64(obj.tank_charge_power, buffer, bufferOffset);
    // Serialize message field [tank_draw_power]
    bufferOffset = _serializer.float64(obj.tank_draw_power, buffer, bufferOffset);
    // Serialize message field [tank_net_power]
    bufferOffset = _serializer.float64(obj.tank_net_power, buffer, bufferOffset);
    // Serialize message field [tank_clamp_energy_correction]
    bufferOffset = _serializer.float64(obj.tank_clamp_energy_correction, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type GrindingDiagnostics
    let len;
    let data = new GrindingDiagnostics(null);
    // Deserialize message field [header]
    data.header = std_msgs.msg.Header.deserialize(buffer, bufferOffset);
    // Deserialize message field [run_id]
    data.run_id = _deserializer.uint32(buffer, bufferOffset);
    // Deserialize message field [cycle]
    data.cycle = _deserializer.uint64(buffer, bufferOffset);
    // Deserialize message field [publish_drops]
    data.publish_drops = _deserializer.uint64(buffer, bufferOffset);
    // Deserialize message field [status]
    data.status = _deserializer.uint8(buffer, bufferOffset);
    // Deserialize message field [algorithm_status]
    data.algorithm_status = _deserializer.uint8(buffer, bufferOffset);
    // Deserialize message field [diagnostics_valid]
    data.diagnostics_valid = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [period]
    data.period = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [wrench_valid]
    data.wrench_valid = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [wrench_fresh]
    data.wrench_fresh = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [wrench_age]
    data.wrench_age = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [wrench]
    data.wrench = _arrayDeserializer.float64(buffer, bufferOffset, 6)
    // Deserialize message field [measured_torque]
    data.measured_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [estimated_external_joint_torque]
    data.estimated_external_joint_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [previous_torque]
    data.previous_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [calculated_torque]
    data.calculated_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [commanded_torque]
    data.commanded_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [torque_limited]
    data.torque_limited = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [trajectory_active]
    data.trajectory_active = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [trajectory_velocity_limit]
    data.trajectory_velocity_limit = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [p_goal]
    data.p_goal = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [p]
    data.p = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [dp]
    data.dp = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [p_des]
    data.p_des = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [dp_des]
    data.dp_des = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [ddp_des]
    data.ddp_des = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [p_n]
    data.p_n = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [dp_n]
    data.dp_n = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [p_des_minus_p_n]
    data.p_des_minus_p_n = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [p_des_minus_p]
    data.p_des_minus_p = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [p_n_minus_p]
    data.p_n_minus_p = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [external_force]
    data.external_force = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [external_moment]
    data.external_moment = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [orientation_error]
    data.orientation_error = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [nominal_orientation_error]
    data.nominal_orientation_error = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [angular_velocity]
    data.angular_velocity = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [nominal_angular_velocity]
    data.nominal_angular_velocity = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [q]
    data.q = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [dq]
    data.dq = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nominal_q]
    data.nominal_q = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nominal_dq]
    data.nominal_dq = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nominal_q_next]
    data.nominal_q_next = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nominal_dq_next]
    data.nominal_dq_next = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nominal_ddq]
    data.nominal_ddq = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [tracking_error]
    data.tracking_error = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [tracking_velocity_error]
    data.tracking_velocity_error = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [tracking_error_integral]
    data.tracking_error_integral = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [tracking_velocity_gain]
    data.tracking_velocity_gain = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [tracking_position_gain]
    data.tracking_position_gain = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [tracking_integral_gain]
    data.tracking_integral_gain = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [cartesian_tracking_enabled]
    data.cartesian_tracking_enabled = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [cartesian_tracking_error]
    data.cartesian_tracking_error = _arrayDeserializer.float64(buffer, bufferOffset, 6)
    // Deserialize message field [cartesian_tracking_velocity_error]
    data.cartesian_tracking_velocity_error = _arrayDeserializer.float64(buffer, bufferOffset, 6)
    // Deserialize message field [cartesian_tracking_integral]
    data.cartesian_tracking_integral = _arrayDeserializer.float64(buffer, bufferOffset, 6)
    // Deserialize message field [cartesian_compensation_wrench]
    data.cartesian_compensation_wrench = _arrayDeserializer.float64(buffer, bufferOffset, 6)
    // Deserialize message field [cartesian_tracking_velocity_gain]
    data.cartesian_tracking_velocity_gain = _arrayDeserializer.float64(buffer, bufferOffset, 6)
    // Deserialize message field [cartesian_tracking_position_gain]
    data.cartesian_tracking_position_gain = _arrayDeserializer.float64(buffer, bufferOffset, 6)
    // Deserialize message field [cartesian_tracking_integral_gain]
    data.cartesian_tracking_integral_gain = _arrayDeserializer.float64(buffer, bufferOffset, 6)
    // Deserialize message field [task_stiffness]
    data.task_stiffness = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [task_damping]
    data.task_damping = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [external_joint_torque]
    data.external_joint_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nominal_control_torque]
    data.nominal_control_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [compensation_torque]
    data.compensation_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [auxiliary_torque]
    data.auxiliary_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [orientation_torque]
    data.orientation_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [bidirectional_torque]
    data.bidirectional_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nominal_bidirectional_torque_applied]
    data.nominal_bidirectional_torque_applied = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nullspace_torque]
    data.nullspace_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nominal_nullspace_torque]
    data.nominal_nullspace_torque = _arrayDeserializer.float64(buffer, bufferOffset, 7)
    // Deserialize message field [nullspace_task_leakage]
    data.nullspace_task_leakage = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [nominal_nullspace_task_leakage]
    data.nominal_nullspace_task_leakage = _arrayDeserializer.float64(buffer, bufferOffset, 3)
    // Deserialize message field [alpha]
    data.alpha = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [alpha_previous]
    data.alpha_previous = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [alpha_dot]
    data.alpha_dot = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [rho]
    data.rho = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [rho_previous]
    data.rho_previous = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [rho_dot]
    data.rho_dot = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [rho_energy_candidate]
    data.rho_energy_candidate = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [gamma]
    data.gamma = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [beta]
    data.beta = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [beta_requested]
    data.beta_requested = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_charge_switch]
    data.tank_charge_switch = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [stiffness_recovery_switch]
    data.stiffness_recovery_switch = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [tank_at_lower_bound]
    data.tank_at_lower_bound = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [rho_energy_candidate_valid]
    data.rho_energy_candidate_valid = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [rho_within_bounds]
    data.rho_within_bounds = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [real_energy_constraint_satisfied]
    data.real_energy_constraint_satisfied = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [beta_saturated]
    data.beta_saturated = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [motion_power_limit_satisfied]
    data.motion_power_limit_satisfied = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [tank_below_lower_bound]
    data.tank_below_lower_bound = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [tank_zero_clamped]
    data.tank_zero_clamped = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [tank_upper_clamped]
    data.tank_upper_clamped = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [external_error_power_a]
    data.external_error_power_a = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [compensation_error_power_b]
    data.compensation_error_power_b = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [task_power_preview]
    data.task_power_preview = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [task_power_unscaled]
    data.task_power_unscaled = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [spring_power]
    data.spring_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [task_power]
    data.task_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [damping_power]
    data.damping_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [gamma_dissipation_power]
    data.gamma_dissipation_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [bidirectional_power]
    data.bidirectional_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [storage_difference_a]
    data.storage_difference_a = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [alpha_accounting_coefficient]
    data.alpha_accounting_coefficient = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [potential_coefficient_b]
    data.potential_coefficient_b = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [alpha_change_energy]
    data.alpha_change_energy = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [rho_change_energy]
    data.rho_change_energy = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [alpha_change_power]
    data.alpha_change_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [rho_change_power]
    data.rho_change_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [bidirectional_draw_power]
    data.bidirectional_draw_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [alpha_draw_power]
    data.alpha_draw_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [rho_draw_power]
    data.rho_draw_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [reference_input_power]
    data.reference_input_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [nullspace_power]
    data.nullspace_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [nominal_nullspace_power]
    data.nominal_nullspace_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [weighted_nullspace_power]
    data.weighted_nullspace_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [nominal_storage]
    data.nominal_storage = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [real_storage]
    data.real_storage = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [blended_storage]
    data.blended_storage = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [real_kinetic_energy]
    data.real_kinetic_energy = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [nominal_unscaled_potential]
    data.nominal_unscaled_potential = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [real_unscaled_potential]
    data.real_unscaled_potential = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [real_energy]
    data.real_energy = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [real_energy_at_rho_one]
    data.real_energy_at_rho_one = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [motion_power_at_beta_one]
    data.motion_power_at_beta_one = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [motion_power]
    data.motion_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_energy_before]
    data.tank_energy_before = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_energy_unclamped]
    data.tank_energy_unclamped = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_energy]
    data.tank_energy = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_recovery_power]
    data.tank_recovery_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_charge_power]
    data.tank_charge_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_draw_power]
    data.tank_draw_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_net_power]
    data.tank_net_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_clamp_energy_correction]
    data.tank_clamp_energy_correction = _deserializer.float64(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += std_msgs.msg.Header.getMessageSize(object.header);
    return length + 2887;
  }

  static datatype() {
    // Returns string type for a message object
    return 'grinding_experiment/GrindingDiagnostics';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '636d38ec35025f2bc682fc1a918b2673';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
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
    
    ================================================================================
    MSG: std_msgs/Header
    # Standard metadata for higher-level stamped data types.
    # This is generally used to communicate timestamped data 
    # in a particular coordinate frame.
    # 
    # sequence ID: consecutively increasing ID 
    uint32 seq
    #Two-integer timestamp that is expressed as:
    # * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')
    # * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')
    # time-handling sugar is provided by the client library
    time stamp
    #Frame this data is associated with
    string frame_id
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new GrindingDiagnostics(null);
    if (msg.header !== undefined) {
      resolved.header = std_msgs.msg.Header.Resolve(msg.header)
    }
    else {
      resolved.header = new std_msgs.msg.Header()
    }

    if (msg.run_id !== undefined) {
      resolved.run_id = msg.run_id;
    }
    else {
      resolved.run_id = 0
    }

    if (msg.cycle !== undefined) {
      resolved.cycle = msg.cycle;
    }
    else {
      resolved.cycle = 0
    }

    if (msg.publish_drops !== undefined) {
      resolved.publish_drops = msg.publish_drops;
    }
    else {
      resolved.publish_drops = 0
    }

    if (msg.status !== undefined) {
      resolved.status = msg.status;
    }
    else {
      resolved.status = 0
    }

    if (msg.algorithm_status !== undefined) {
      resolved.algorithm_status = msg.algorithm_status;
    }
    else {
      resolved.algorithm_status = 0
    }

    if (msg.diagnostics_valid !== undefined) {
      resolved.diagnostics_valid = msg.diagnostics_valid;
    }
    else {
      resolved.diagnostics_valid = false
    }

    if (msg.period !== undefined) {
      resolved.period = msg.period;
    }
    else {
      resolved.period = 0.0
    }

    if (msg.wrench_valid !== undefined) {
      resolved.wrench_valid = msg.wrench_valid;
    }
    else {
      resolved.wrench_valid = false
    }

    if (msg.wrench_fresh !== undefined) {
      resolved.wrench_fresh = msg.wrench_fresh;
    }
    else {
      resolved.wrench_fresh = false
    }

    if (msg.wrench_age !== undefined) {
      resolved.wrench_age = msg.wrench_age;
    }
    else {
      resolved.wrench_age = 0.0
    }

    if (msg.wrench !== undefined) {
      resolved.wrench = msg.wrench;
    }
    else {
      resolved.wrench = new Array(6).fill(0)
    }

    if (msg.measured_torque !== undefined) {
      resolved.measured_torque = msg.measured_torque;
    }
    else {
      resolved.measured_torque = new Array(7).fill(0)
    }

    if (msg.estimated_external_joint_torque !== undefined) {
      resolved.estimated_external_joint_torque = msg.estimated_external_joint_torque;
    }
    else {
      resolved.estimated_external_joint_torque = new Array(7).fill(0)
    }

    if (msg.previous_torque !== undefined) {
      resolved.previous_torque = msg.previous_torque;
    }
    else {
      resolved.previous_torque = new Array(7).fill(0)
    }

    if (msg.calculated_torque !== undefined) {
      resolved.calculated_torque = msg.calculated_torque;
    }
    else {
      resolved.calculated_torque = new Array(7).fill(0)
    }

    if (msg.commanded_torque !== undefined) {
      resolved.commanded_torque = msg.commanded_torque;
    }
    else {
      resolved.commanded_torque = new Array(7).fill(0)
    }

    if (msg.torque_limited !== undefined) {
      resolved.torque_limited = msg.torque_limited;
    }
    else {
      resolved.torque_limited = false
    }

    if (msg.trajectory_active !== undefined) {
      resolved.trajectory_active = msg.trajectory_active;
    }
    else {
      resolved.trajectory_active = false
    }

    if (msg.trajectory_velocity_limit !== undefined) {
      resolved.trajectory_velocity_limit = msg.trajectory_velocity_limit;
    }
    else {
      resolved.trajectory_velocity_limit = new Array(3).fill(0)
    }

    if (msg.p_goal !== undefined) {
      resolved.p_goal = msg.p_goal;
    }
    else {
      resolved.p_goal = new Array(3).fill(0)
    }

    if (msg.p !== undefined) {
      resolved.p = msg.p;
    }
    else {
      resolved.p = new Array(3).fill(0)
    }

    if (msg.dp !== undefined) {
      resolved.dp = msg.dp;
    }
    else {
      resolved.dp = new Array(3).fill(0)
    }

    if (msg.p_des !== undefined) {
      resolved.p_des = msg.p_des;
    }
    else {
      resolved.p_des = new Array(3).fill(0)
    }

    if (msg.dp_des !== undefined) {
      resolved.dp_des = msg.dp_des;
    }
    else {
      resolved.dp_des = new Array(3).fill(0)
    }

    if (msg.ddp_des !== undefined) {
      resolved.ddp_des = msg.ddp_des;
    }
    else {
      resolved.ddp_des = new Array(3).fill(0)
    }

    if (msg.p_n !== undefined) {
      resolved.p_n = msg.p_n;
    }
    else {
      resolved.p_n = new Array(3).fill(0)
    }

    if (msg.dp_n !== undefined) {
      resolved.dp_n = msg.dp_n;
    }
    else {
      resolved.dp_n = new Array(3).fill(0)
    }

    if (msg.p_des_minus_p_n !== undefined) {
      resolved.p_des_minus_p_n = msg.p_des_minus_p_n;
    }
    else {
      resolved.p_des_minus_p_n = new Array(3).fill(0)
    }

    if (msg.p_des_minus_p !== undefined) {
      resolved.p_des_minus_p = msg.p_des_minus_p;
    }
    else {
      resolved.p_des_minus_p = new Array(3).fill(0)
    }

    if (msg.p_n_minus_p !== undefined) {
      resolved.p_n_minus_p = msg.p_n_minus_p;
    }
    else {
      resolved.p_n_minus_p = new Array(3).fill(0)
    }

    if (msg.external_force !== undefined) {
      resolved.external_force = msg.external_force;
    }
    else {
      resolved.external_force = new Array(3).fill(0)
    }

    if (msg.external_moment !== undefined) {
      resolved.external_moment = msg.external_moment;
    }
    else {
      resolved.external_moment = new Array(3).fill(0)
    }

    if (msg.orientation_error !== undefined) {
      resolved.orientation_error = msg.orientation_error;
    }
    else {
      resolved.orientation_error = new Array(3).fill(0)
    }

    if (msg.nominal_orientation_error !== undefined) {
      resolved.nominal_orientation_error = msg.nominal_orientation_error;
    }
    else {
      resolved.nominal_orientation_error = new Array(3).fill(0)
    }

    if (msg.angular_velocity !== undefined) {
      resolved.angular_velocity = msg.angular_velocity;
    }
    else {
      resolved.angular_velocity = new Array(3).fill(0)
    }

    if (msg.nominal_angular_velocity !== undefined) {
      resolved.nominal_angular_velocity = msg.nominal_angular_velocity;
    }
    else {
      resolved.nominal_angular_velocity = new Array(3).fill(0)
    }

    if (msg.q !== undefined) {
      resolved.q = msg.q;
    }
    else {
      resolved.q = new Array(7).fill(0)
    }

    if (msg.dq !== undefined) {
      resolved.dq = msg.dq;
    }
    else {
      resolved.dq = new Array(7).fill(0)
    }

    if (msg.nominal_q !== undefined) {
      resolved.nominal_q = msg.nominal_q;
    }
    else {
      resolved.nominal_q = new Array(7).fill(0)
    }

    if (msg.nominal_dq !== undefined) {
      resolved.nominal_dq = msg.nominal_dq;
    }
    else {
      resolved.nominal_dq = new Array(7).fill(0)
    }

    if (msg.nominal_q_next !== undefined) {
      resolved.nominal_q_next = msg.nominal_q_next;
    }
    else {
      resolved.nominal_q_next = new Array(7).fill(0)
    }

    if (msg.nominal_dq_next !== undefined) {
      resolved.nominal_dq_next = msg.nominal_dq_next;
    }
    else {
      resolved.nominal_dq_next = new Array(7).fill(0)
    }

    if (msg.nominal_ddq !== undefined) {
      resolved.nominal_ddq = msg.nominal_ddq;
    }
    else {
      resolved.nominal_ddq = new Array(7).fill(0)
    }

    if (msg.tracking_error !== undefined) {
      resolved.tracking_error = msg.tracking_error;
    }
    else {
      resolved.tracking_error = new Array(7).fill(0)
    }

    if (msg.tracking_velocity_error !== undefined) {
      resolved.tracking_velocity_error = msg.tracking_velocity_error;
    }
    else {
      resolved.tracking_velocity_error = new Array(7).fill(0)
    }

    if (msg.tracking_error_integral !== undefined) {
      resolved.tracking_error_integral = msg.tracking_error_integral;
    }
    else {
      resolved.tracking_error_integral = new Array(7).fill(0)
    }

    if (msg.tracking_velocity_gain !== undefined) {
      resolved.tracking_velocity_gain = msg.tracking_velocity_gain;
    }
    else {
      resolved.tracking_velocity_gain = new Array(7).fill(0)
    }

    if (msg.tracking_position_gain !== undefined) {
      resolved.tracking_position_gain = msg.tracking_position_gain;
    }
    else {
      resolved.tracking_position_gain = new Array(7).fill(0)
    }

    if (msg.tracking_integral_gain !== undefined) {
      resolved.tracking_integral_gain = msg.tracking_integral_gain;
    }
    else {
      resolved.tracking_integral_gain = new Array(7).fill(0)
    }

    if (msg.cartesian_tracking_enabled !== undefined) {
      resolved.cartesian_tracking_enabled = msg.cartesian_tracking_enabled;
    }
    else {
      resolved.cartesian_tracking_enabled = false
    }

    if (msg.cartesian_tracking_error !== undefined) {
      resolved.cartesian_tracking_error = msg.cartesian_tracking_error;
    }
    else {
      resolved.cartesian_tracking_error = new Array(6).fill(0)
    }

    if (msg.cartesian_tracking_velocity_error !== undefined) {
      resolved.cartesian_tracking_velocity_error = msg.cartesian_tracking_velocity_error;
    }
    else {
      resolved.cartesian_tracking_velocity_error = new Array(6).fill(0)
    }

    if (msg.cartesian_tracking_integral !== undefined) {
      resolved.cartesian_tracking_integral = msg.cartesian_tracking_integral;
    }
    else {
      resolved.cartesian_tracking_integral = new Array(6).fill(0)
    }

    if (msg.cartesian_compensation_wrench !== undefined) {
      resolved.cartesian_compensation_wrench = msg.cartesian_compensation_wrench;
    }
    else {
      resolved.cartesian_compensation_wrench = new Array(6).fill(0)
    }

    if (msg.cartesian_tracking_velocity_gain !== undefined) {
      resolved.cartesian_tracking_velocity_gain = msg.cartesian_tracking_velocity_gain;
    }
    else {
      resolved.cartesian_tracking_velocity_gain = new Array(6).fill(0)
    }

    if (msg.cartesian_tracking_position_gain !== undefined) {
      resolved.cartesian_tracking_position_gain = msg.cartesian_tracking_position_gain;
    }
    else {
      resolved.cartesian_tracking_position_gain = new Array(6).fill(0)
    }

    if (msg.cartesian_tracking_integral_gain !== undefined) {
      resolved.cartesian_tracking_integral_gain = msg.cartesian_tracking_integral_gain;
    }
    else {
      resolved.cartesian_tracking_integral_gain = new Array(6).fill(0)
    }

    if (msg.task_stiffness !== undefined) {
      resolved.task_stiffness = msg.task_stiffness;
    }
    else {
      resolved.task_stiffness = new Array(3).fill(0)
    }

    if (msg.task_damping !== undefined) {
      resolved.task_damping = msg.task_damping;
    }
    else {
      resolved.task_damping = new Array(3).fill(0)
    }

    if (msg.external_joint_torque !== undefined) {
      resolved.external_joint_torque = msg.external_joint_torque;
    }
    else {
      resolved.external_joint_torque = new Array(7).fill(0)
    }

    if (msg.nominal_control_torque !== undefined) {
      resolved.nominal_control_torque = msg.nominal_control_torque;
    }
    else {
      resolved.nominal_control_torque = new Array(7).fill(0)
    }

    if (msg.compensation_torque !== undefined) {
      resolved.compensation_torque = msg.compensation_torque;
    }
    else {
      resolved.compensation_torque = new Array(7).fill(0)
    }

    if (msg.auxiliary_torque !== undefined) {
      resolved.auxiliary_torque = msg.auxiliary_torque;
    }
    else {
      resolved.auxiliary_torque = new Array(7).fill(0)
    }

    if (msg.orientation_torque !== undefined) {
      resolved.orientation_torque = msg.orientation_torque;
    }
    else {
      resolved.orientation_torque = new Array(7).fill(0)
    }

    if (msg.bidirectional_torque !== undefined) {
      resolved.bidirectional_torque = msg.bidirectional_torque;
    }
    else {
      resolved.bidirectional_torque = new Array(7).fill(0)
    }

    if (msg.nominal_bidirectional_torque_applied !== undefined) {
      resolved.nominal_bidirectional_torque_applied = msg.nominal_bidirectional_torque_applied;
    }
    else {
      resolved.nominal_bidirectional_torque_applied = new Array(7).fill(0)
    }

    if (msg.nullspace_torque !== undefined) {
      resolved.nullspace_torque = msg.nullspace_torque;
    }
    else {
      resolved.nullspace_torque = new Array(7).fill(0)
    }

    if (msg.nominal_nullspace_torque !== undefined) {
      resolved.nominal_nullspace_torque = msg.nominal_nullspace_torque;
    }
    else {
      resolved.nominal_nullspace_torque = new Array(7).fill(0)
    }

    if (msg.nullspace_task_leakage !== undefined) {
      resolved.nullspace_task_leakage = msg.nullspace_task_leakage;
    }
    else {
      resolved.nullspace_task_leakage = new Array(3).fill(0)
    }

    if (msg.nominal_nullspace_task_leakage !== undefined) {
      resolved.nominal_nullspace_task_leakage = msg.nominal_nullspace_task_leakage;
    }
    else {
      resolved.nominal_nullspace_task_leakage = new Array(3).fill(0)
    }

    if (msg.alpha !== undefined) {
      resolved.alpha = msg.alpha;
    }
    else {
      resolved.alpha = 0.0
    }

    if (msg.alpha_previous !== undefined) {
      resolved.alpha_previous = msg.alpha_previous;
    }
    else {
      resolved.alpha_previous = 0.0
    }

    if (msg.alpha_dot !== undefined) {
      resolved.alpha_dot = msg.alpha_dot;
    }
    else {
      resolved.alpha_dot = 0.0
    }

    if (msg.rho !== undefined) {
      resolved.rho = msg.rho;
    }
    else {
      resolved.rho = 0.0
    }

    if (msg.rho_previous !== undefined) {
      resolved.rho_previous = msg.rho_previous;
    }
    else {
      resolved.rho_previous = 0.0
    }

    if (msg.rho_dot !== undefined) {
      resolved.rho_dot = msg.rho_dot;
    }
    else {
      resolved.rho_dot = 0.0
    }

    if (msg.rho_energy_candidate !== undefined) {
      resolved.rho_energy_candidate = msg.rho_energy_candidate;
    }
    else {
      resolved.rho_energy_candidate = 0.0
    }

    if (msg.gamma !== undefined) {
      resolved.gamma = msg.gamma;
    }
    else {
      resolved.gamma = 0.0
    }

    if (msg.beta !== undefined) {
      resolved.beta = msg.beta;
    }
    else {
      resolved.beta = 0.0
    }

    if (msg.beta_requested !== undefined) {
      resolved.beta_requested = msg.beta_requested;
    }
    else {
      resolved.beta_requested = 0.0
    }

    if (msg.tank_charge_switch !== undefined) {
      resolved.tank_charge_switch = msg.tank_charge_switch;
    }
    else {
      resolved.tank_charge_switch = false
    }

    if (msg.stiffness_recovery_switch !== undefined) {
      resolved.stiffness_recovery_switch = msg.stiffness_recovery_switch;
    }
    else {
      resolved.stiffness_recovery_switch = false
    }

    if (msg.tank_at_lower_bound !== undefined) {
      resolved.tank_at_lower_bound = msg.tank_at_lower_bound;
    }
    else {
      resolved.tank_at_lower_bound = false
    }

    if (msg.rho_energy_candidate_valid !== undefined) {
      resolved.rho_energy_candidate_valid = msg.rho_energy_candidate_valid;
    }
    else {
      resolved.rho_energy_candidate_valid = false
    }

    if (msg.rho_within_bounds !== undefined) {
      resolved.rho_within_bounds = msg.rho_within_bounds;
    }
    else {
      resolved.rho_within_bounds = false
    }

    if (msg.real_energy_constraint_satisfied !== undefined) {
      resolved.real_energy_constraint_satisfied = msg.real_energy_constraint_satisfied;
    }
    else {
      resolved.real_energy_constraint_satisfied = false
    }

    if (msg.beta_saturated !== undefined) {
      resolved.beta_saturated = msg.beta_saturated;
    }
    else {
      resolved.beta_saturated = false
    }

    if (msg.motion_power_limit_satisfied !== undefined) {
      resolved.motion_power_limit_satisfied = msg.motion_power_limit_satisfied;
    }
    else {
      resolved.motion_power_limit_satisfied = false
    }

    if (msg.tank_below_lower_bound !== undefined) {
      resolved.tank_below_lower_bound = msg.tank_below_lower_bound;
    }
    else {
      resolved.tank_below_lower_bound = false
    }

    if (msg.tank_zero_clamped !== undefined) {
      resolved.tank_zero_clamped = msg.tank_zero_clamped;
    }
    else {
      resolved.tank_zero_clamped = false
    }

    if (msg.tank_upper_clamped !== undefined) {
      resolved.tank_upper_clamped = msg.tank_upper_clamped;
    }
    else {
      resolved.tank_upper_clamped = false
    }

    if (msg.external_error_power_a !== undefined) {
      resolved.external_error_power_a = msg.external_error_power_a;
    }
    else {
      resolved.external_error_power_a = 0.0
    }

    if (msg.compensation_error_power_b !== undefined) {
      resolved.compensation_error_power_b = msg.compensation_error_power_b;
    }
    else {
      resolved.compensation_error_power_b = 0.0
    }

    if (msg.task_power_preview !== undefined) {
      resolved.task_power_preview = msg.task_power_preview;
    }
    else {
      resolved.task_power_preview = 0.0
    }

    if (msg.task_power_unscaled !== undefined) {
      resolved.task_power_unscaled = msg.task_power_unscaled;
    }
    else {
      resolved.task_power_unscaled = 0.0
    }

    if (msg.spring_power !== undefined) {
      resolved.spring_power = msg.spring_power;
    }
    else {
      resolved.spring_power = 0.0
    }

    if (msg.task_power !== undefined) {
      resolved.task_power = msg.task_power;
    }
    else {
      resolved.task_power = 0.0
    }

    if (msg.damping_power !== undefined) {
      resolved.damping_power = msg.damping_power;
    }
    else {
      resolved.damping_power = 0.0
    }

    if (msg.gamma_dissipation_power !== undefined) {
      resolved.gamma_dissipation_power = msg.gamma_dissipation_power;
    }
    else {
      resolved.gamma_dissipation_power = 0.0
    }

    if (msg.bidirectional_power !== undefined) {
      resolved.bidirectional_power = msg.bidirectional_power;
    }
    else {
      resolved.bidirectional_power = 0.0
    }

    if (msg.storage_difference_a !== undefined) {
      resolved.storage_difference_a = msg.storage_difference_a;
    }
    else {
      resolved.storage_difference_a = 0.0
    }

    if (msg.alpha_accounting_coefficient !== undefined) {
      resolved.alpha_accounting_coefficient = msg.alpha_accounting_coefficient;
    }
    else {
      resolved.alpha_accounting_coefficient = 0.0
    }

    if (msg.potential_coefficient_b !== undefined) {
      resolved.potential_coefficient_b = msg.potential_coefficient_b;
    }
    else {
      resolved.potential_coefficient_b = 0.0
    }

    if (msg.alpha_change_energy !== undefined) {
      resolved.alpha_change_energy = msg.alpha_change_energy;
    }
    else {
      resolved.alpha_change_energy = 0.0
    }

    if (msg.rho_change_energy !== undefined) {
      resolved.rho_change_energy = msg.rho_change_energy;
    }
    else {
      resolved.rho_change_energy = 0.0
    }

    if (msg.alpha_change_power !== undefined) {
      resolved.alpha_change_power = msg.alpha_change_power;
    }
    else {
      resolved.alpha_change_power = 0.0
    }

    if (msg.rho_change_power !== undefined) {
      resolved.rho_change_power = msg.rho_change_power;
    }
    else {
      resolved.rho_change_power = 0.0
    }

    if (msg.bidirectional_draw_power !== undefined) {
      resolved.bidirectional_draw_power = msg.bidirectional_draw_power;
    }
    else {
      resolved.bidirectional_draw_power = 0.0
    }

    if (msg.alpha_draw_power !== undefined) {
      resolved.alpha_draw_power = msg.alpha_draw_power;
    }
    else {
      resolved.alpha_draw_power = 0.0
    }

    if (msg.rho_draw_power !== undefined) {
      resolved.rho_draw_power = msg.rho_draw_power;
    }
    else {
      resolved.rho_draw_power = 0.0
    }

    if (msg.reference_input_power !== undefined) {
      resolved.reference_input_power = msg.reference_input_power;
    }
    else {
      resolved.reference_input_power = 0.0
    }

    if (msg.nullspace_power !== undefined) {
      resolved.nullspace_power = msg.nullspace_power;
    }
    else {
      resolved.nullspace_power = 0.0
    }

    if (msg.nominal_nullspace_power !== undefined) {
      resolved.nominal_nullspace_power = msg.nominal_nullspace_power;
    }
    else {
      resolved.nominal_nullspace_power = 0.0
    }

    if (msg.weighted_nullspace_power !== undefined) {
      resolved.weighted_nullspace_power = msg.weighted_nullspace_power;
    }
    else {
      resolved.weighted_nullspace_power = 0.0
    }

    if (msg.nominal_storage !== undefined) {
      resolved.nominal_storage = msg.nominal_storage;
    }
    else {
      resolved.nominal_storage = 0.0
    }

    if (msg.real_storage !== undefined) {
      resolved.real_storage = msg.real_storage;
    }
    else {
      resolved.real_storage = 0.0
    }

    if (msg.blended_storage !== undefined) {
      resolved.blended_storage = msg.blended_storage;
    }
    else {
      resolved.blended_storage = 0.0
    }

    if (msg.real_kinetic_energy !== undefined) {
      resolved.real_kinetic_energy = msg.real_kinetic_energy;
    }
    else {
      resolved.real_kinetic_energy = 0.0
    }

    if (msg.nominal_unscaled_potential !== undefined) {
      resolved.nominal_unscaled_potential = msg.nominal_unscaled_potential;
    }
    else {
      resolved.nominal_unscaled_potential = 0.0
    }

    if (msg.real_unscaled_potential !== undefined) {
      resolved.real_unscaled_potential = msg.real_unscaled_potential;
    }
    else {
      resolved.real_unscaled_potential = 0.0
    }

    if (msg.real_energy !== undefined) {
      resolved.real_energy = msg.real_energy;
    }
    else {
      resolved.real_energy = 0.0
    }

    if (msg.real_energy_at_rho_one !== undefined) {
      resolved.real_energy_at_rho_one = msg.real_energy_at_rho_one;
    }
    else {
      resolved.real_energy_at_rho_one = 0.0
    }

    if (msg.motion_power_at_beta_one !== undefined) {
      resolved.motion_power_at_beta_one = msg.motion_power_at_beta_one;
    }
    else {
      resolved.motion_power_at_beta_one = 0.0
    }

    if (msg.motion_power !== undefined) {
      resolved.motion_power = msg.motion_power;
    }
    else {
      resolved.motion_power = 0.0
    }

    if (msg.tank_energy_before !== undefined) {
      resolved.tank_energy_before = msg.tank_energy_before;
    }
    else {
      resolved.tank_energy_before = 0.0
    }

    if (msg.tank_energy_unclamped !== undefined) {
      resolved.tank_energy_unclamped = msg.tank_energy_unclamped;
    }
    else {
      resolved.tank_energy_unclamped = 0.0
    }

    if (msg.tank_energy !== undefined) {
      resolved.tank_energy = msg.tank_energy;
    }
    else {
      resolved.tank_energy = 0.0
    }

    if (msg.tank_recovery_power !== undefined) {
      resolved.tank_recovery_power = msg.tank_recovery_power;
    }
    else {
      resolved.tank_recovery_power = 0.0
    }

    if (msg.tank_charge_power !== undefined) {
      resolved.tank_charge_power = msg.tank_charge_power;
    }
    else {
      resolved.tank_charge_power = 0.0
    }

    if (msg.tank_draw_power !== undefined) {
      resolved.tank_draw_power = msg.tank_draw_power;
    }
    else {
      resolved.tank_draw_power = 0.0
    }

    if (msg.tank_net_power !== undefined) {
      resolved.tank_net_power = msg.tank_net_power;
    }
    else {
      resolved.tank_net_power = 0.0
    }

    if (msg.tank_clamp_energy_correction !== undefined) {
      resolved.tank_clamp_energy_correction = msg.tank_clamp_energy_correction;
    }
    else {
      resolved.tank_clamp_energy_correction = 0.0
    }

    return resolved;
    }
};

// Constants for message
GrindingDiagnostics.Constants = {
  STATUS_OK: 0,
  STATUS_STALE_OR_INVALID_WRENCH: 1,
  STATUS_INVALID_STATE_OR_MODEL: 2,
  STATUS_INVALID_TARGET_OR_TRAJECTORY: 3,
  STATUS_INVALID_CONTROL_OUTPUT: 4,
  STATUS_SAFE_RETURN: 5,
  STATUS_INVALID_PARAMETERS: 6,
  ALGORITHM_OK: 0,
  ALGORITHM_NOT_INITIALIZED: 1,
  ALGORITHM_INVALID_PARAMETERS: 2,
  ALGORITHM_INVALID_INPUT: 3,
  ALGORITHM_INVALID_MODEL: 4,
  ALGORITHM_INVALID_RHO_CALCULATION: 5,
  ALGORITHM_INVALID_OUTPUT: 6,
}

module.exports = GrindingDiagnostics;
