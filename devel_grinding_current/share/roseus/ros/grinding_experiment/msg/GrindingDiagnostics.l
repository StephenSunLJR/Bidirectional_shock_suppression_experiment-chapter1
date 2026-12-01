;; Auto-generated. Do not edit!


(when (boundp 'grinding_experiment::GrindingDiagnostics)
  (if (not (find-package "GRINDING_EXPERIMENT"))
    (make-package "GRINDING_EXPERIMENT"))
  (shadow 'GrindingDiagnostics (find-package "GRINDING_EXPERIMENT")))
(unless (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS")
  (make-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))

(in-package "ROS")
;;//! \htmlinclude GrindingDiagnostics.msg.html
(if (not (find-package "STD_MSGS"))
  (ros::roseus-add-msgs "std_msgs"))


(intern "*STATUS_OK*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*STATUS_OK* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*STATUS_OK* 0)
(intern "*STATUS_STALE_OR_INVALID_WRENCH*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*STATUS_STALE_OR_INVALID_WRENCH* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*STATUS_STALE_OR_INVALID_WRENCH* 1)
(intern "*STATUS_INVALID_STATE_OR_MODEL*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*STATUS_INVALID_STATE_OR_MODEL* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*STATUS_INVALID_STATE_OR_MODEL* 2)
(intern "*STATUS_INVALID_TARGET_OR_TRAJECTORY*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*STATUS_INVALID_TARGET_OR_TRAJECTORY* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*STATUS_INVALID_TARGET_OR_TRAJECTORY* 3)
(intern "*STATUS_INVALID_CONTROL_OUTPUT*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*STATUS_INVALID_CONTROL_OUTPUT* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*STATUS_INVALID_CONTROL_OUTPUT* 4)
(intern "*STATUS_SAFE_RETURN*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*STATUS_SAFE_RETURN* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*STATUS_SAFE_RETURN* 5)
(intern "*STATUS_INVALID_PARAMETERS*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*STATUS_INVALID_PARAMETERS* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*STATUS_INVALID_PARAMETERS* 6)
(intern "*ALGORITHM_OK*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*ALGORITHM_OK* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*ALGORITHM_OK* 0)
(intern "*ALGORITHM_NOT_INITIALIZED*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*ALGORITHM_NOT_INITIALIZED* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*ALGORITHM_NOT_INITIALIZED* 1)
(intern "*ALGORITHM_INVALID_PARAMETERS*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*ALGORITHM_INVALID_PARAMETERS* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_PARAMETERS* 2)
(intern "*ALGORITHM_INVALID_INPUT*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*ALGORITHM_INVALID_INPUT* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_INPUT* 3)
(intern "*ALGORITHM_INVALID_MODEL*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*ALGORITHM_INVALID_MODEL* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_MODEL* 4)
(intern "*ALGORITHM_INVALID_RHO_CALCULATION*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*ALGORITHM_INVALID_RHO_CALCULATION* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_RHO_CALCULATION* 5)
(intern "*ALGORITHM_INVALID_OUTPUT*" (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(shadow '*ALGORITHM_INVALID_OUTPUT* (find-package "GRINDING_EXPERIMENT::GRINDINGDIAGNOSTICS"))
(defconstant grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_OUTPUT* 6)

(defun grinding_experiment::GrindingDiagnostics-to-symbol (const)
  (cond
        ((= const 0) 'grinding_experiment::GrindingDiagnostics::*STATUS_OK*)
        ((= const 1) 'grinding_experiment::GrindingDiagnostics::*STATUS_STALE_OR_INVALID_WRENCH*)
        ((= const 2) 'grinding_experiment::GrindingDiagnostics::*STATUS_INVALID_STATE_OR_MODEL*)
        ((= const 3) 'grinding_experiment::GrindingDiagnostics::*STATUS_INVALID_TARGET_OR_TRAJECTORY*)
        ((= const 4) 'grinding_experiment::GrindingDiagnostics::*STATUS_INVALID_CONTROL_OUTPUT*)
        ((= const 5) 'grinding_experiment::GrindingDiagnostics::*STATUS_SAFE_RETURN*)
        ((= const 6) 'grinding_experiment::GrindingDiagnostics::*STATUS_INVALID_PARAMETERS*)
        ((= const 0) 'grinding_experiment::GrindingDiagnostics::*ALGORITHM_OK*)
        ((= const 1) 'grinding_experiment::GrindingDiagnostics::*ALGORITHM_NOT_INITIALIZED*)
        ((= const 2) 'grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_PARAMETERS*)
        ((= const 3) 'grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_INPUT*)
        ((= const 4) 'grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_MODEL*)
        ((= const 5) 'grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_RHO_CALCULATION*)
        ((= const 6) 'grinding_experiment::GrindingDiagnostics::*ALGORITHM_INVALID_OUTPUT*)
        (t nil)))

(defclass grinding_experiment::GrindingDiagnostics
  :super ros::object
  :slots (_header _run_id _cycle _publish_drops _status _algorithm_status _diagnostics_valid _period _wrench_valid _wrench_fresh _wrench_age _wrench _measured_torque _estimated_external_joint_torque _previous_torque _calculated_torque _commanded_torque _torque_limited _trajectory_active _trajectory_velocity_limit _p_goal _p _dp _p_des _dp_des _ddp_des _p_n _dp_n _p_des_minus_p_n _p_des_minus_p _p_n_minus_p _external_force _external_moment _orientation_error _nominal_orientation_error _angular_velocity _nominal_angular_velocity _q _dq _nominal_q _nominal_dq _nominal_q_next _nominal_dq_next _nominal_ddq _tracking_error _tracking_velocity_error _tracking_error_integral _tracking_velocity_gain _tracking_position_gain _tracking_integral_gain _cartesian_tracking_enabled _cartesian_tracking_error _cartesian_tracking_velocity_error _cartesian_tracking_integral _cartesian_compensation_wrench _cartesian_tracking_velocity_gain _cartesian_tracking_position_gain _cartesian_tracking_integral_gain _task_stiffness _task_damping _external_joint_torque _nominal_control_torque _compensation_torque _auxiliary_torque _orientation_torque _bidirectional_torque _nominal_bidirectional_torque_applied _nullspace_torque _nominal_nullspace_torque _nullspace_task_leakage _nominal_nullspace_task_leakage _alpha _alpha_previous _alpha_dot _rho _rho_previous _rho_dot _rho_energy_candidate _gamma _beta _beta_requested _tank_charge_switch _stiffness_recovery_switch _tank_at_lower_bound _rho_energy_candidate_valid _rho_within_bounds _real_energy_constraint_satisfied _beta_saturated _motion_power_limit_satisfied _tank_below_lower_bound _tank_zero_clamped _tank_upper_clamped _external_error_power_a _compensation_error_power_b _task_power_preview _task_power_unscaled _spring_power _task_power _damping_power _gamma_dissipation_power _bidirectional_power _storage_difference_a _alpha_accounting_coefficient _potential_coefficient_b _alpha_change_energy _rho_change_energy _alpha_change_power _rho_change_power _bidirectional_draw_power _alpha_draw_power _rho_draw_power _reference_input_power _nullspace_power _nominal_nullspace_power _weighted_nullspace_power _nominal_storage _real_storage _blended_storage _real_kinetic_energy _nominal_unscaled_potential _real_unscaled_potential _real_energy _real_energy_at_rho_one _motion_power_at_beta_one _motion_power _tank_energy_before _tank_energy_unclamped _tank_energy _tank_recovery_power _tank_charge_power _tank_draw_power _tank_net_power _tank_clamp_energy_correction ))

(defmethod grinding_experiment::GrindingDiagnostics
  (:init
   (&key
    ((:header __header) (instance std_msgs::Header :init))
    ((:run_id __run_id) 0)
    ((:cycle __cycle) 0)
    ((:publish_drops __publish_drops) 0)
    ((:status __status) 0)
    ((:algorithm_status __algorithm_status) 0)
    ((:diagnostics_valid __diagnostics_valid) nil)
    ((:period __period) 0.0)
    ((:wrench_valid __wrench_valid) nil)
    ((:wrench_fresh __wrench_fresh) nil)
    ((:wrench_age __wrench_age) 0.0)
    ((:wrench __wrench) (make-array 6 :initial-element 0.0 :element-type :float))
    ((:measured_torque __measured_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:estimated_external_joint_torque __estimated_external_joint_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:previous_torque __previous_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:calculated_torque __calculated_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:commanded_torque __commanded_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:torque_limited __torque_limited) nil)
    ((:trajectory_active __trajectory_active) nil)
    ((:trajectory_velocity_limit __trajectory_velocity_limit) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:p_goal __p_goal) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:p __p) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:dp __dp) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:p_des __p_des) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:dp_des __dp_des) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:ddp_des __ddp_des) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:p_n __p_n) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:dp_n __dp_n) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:p_des_minus_p_n __p_des_minus_p_n) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:p_des_minus_p __p_des_minus_p) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:p_n_minus_p __p_n_minus_p) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:external_force __external_force) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:external_moment __external_moment) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:orientation_error __orientation_error) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:nominal_orientation_error __nominal_orientation_error) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:angular_velocity __angular_velocity) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:nominal_angular_velocity __nominal_angular_velocity) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:q __q) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:dq __dq) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nominal_q __nominal_q) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nominal_dq __nominal_dq) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nominal_q_next __nominal_q_next) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nominal_dq_next __nominal_dq_next) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nominal_ddq __nominal_ddq) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:tracking_error __tracking_error) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:tracking_velocity_error __tracking_velocity_error) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:tracking_error_integral __tracking_error_integral) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:tracking_velocity_gain __tracking_velocity_gain) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:tracking_position_gain __tracking_position_gain) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:tracking_integral_gain __tracking_integral_gain) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:cartesian_tracking_enabled __cartesian_tracking_enabled) nil)
    ((:cartesian_tracking_error __cartesian_tracking_error) (make-array 6 :initial-element 0.0 :element-type :float))
    ((:cartesian_tracking_velocity_error __cartesian_tracking_velocity_error) (make-array 6 :initial-element 0.0 :element-type :float))
    ((:cartesian_tracking_integral __cartesian_tracking_integral) (make-array 6 :initial-element 0.0 :element-type :float))
    ((:cartesian_compensation_wrench __cartesian_compensation_wrench) (make-array 6 :initial-element 0.0 :element-type :float))
    ((:cartesian_tracking_velocity_gain __cartesian_tracking_velocity_gain) (make-array 6 :initial-element 0.0 :element-type :float))
    ((:cartesian_tracking_position_gain __cartesian_tracking_position_gain) (make-array 6 :initial-element 0.0 :element-type :float))
    ((:cartesian_tracking_integral_gain __cartesian_tracking_integral_gain) (make-array 6 :initial-element 0.0 :element-type :float))
    ((:task_stiffness __task_stiffness) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:task_damping __task_damping) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:external_joint_torque __external_joint_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nominal_control_torque __nominal_control_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:compensation_torque __compensation_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:auxiliary_torque __auxiliary_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:orientation_torque __orientation_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:bidirectional_torque __bidirectional_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nominal_bidirectional_torque_applied __nominal_bidirectional_torque_applied) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nullspace_torque __nullspace_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nominal_nullspace_torque __nominal_nullspace_torque) (make-array 7 :initial-element 0.0 :element-type :float))
    ((:nullspace_task_leakage __nullspace_task_leakage) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:nominal_nullspace_task_leakage __nominal_nullspace_task_leakage) (make-array 3 :initial-element 0.0 :element-type :float))
    ((:alpha __alpha) 0.0)
    ((:alpha_previous __alpha_previous) 0.0)
    ((:alpha_dot __alpha_dot) 0.0)
    ((:rho __rho) 0.0)
    ((:rho_previous __rho_previous) 0.0)
    ((:rho_dot __rho_dot) 0.0)
    ((:rho_energy_candidate __rho_energy_candidate) 0.0)
    ((:gamma __gamma) 0.0)
    ((:beta __beta) 0.0)
    ((:beta_requested __beta_requested) 0.0)
    ((:tank_charge_switch __tank_charge_switch) nil)
    ((:stiffness_recovery_switch __stiffness_recovery_switch) nil)
    ((:tank_at_lower_bound __tank_at_lower_bound) nil)
    ((:rho_energy_candidate_valid __rho_energy_candidate_valid) nil)
    ((:rho_within_bounds __rho_within_bounds) nil)
    ((:real_energy_constraint_satisfied __real_energy_constraint_satisfied) nil)
    ((:beta_saturated __beta_saturated) nil)
    ((:motion_power_limit_satisfied __motion_power_limit_satisfied) nil)
    ((:tank_below_lower_bound __tank_below_lower_bound) nil)
    ((:tank_zero_clamped __tank_zero_clamped) nil)
    ((:tank_upper_clamped __tank_upper_clamped) nil)
    ((:external_error_power_a __external_error_power_a) 0.0)
    ((:compensation_error_power_b __compensation_error_power_b) 0.0)
    ((:task_power_preview __task_power_preview) 0.0)
    ((:task_power_unscaled __task_power_unscaled) 0.0)
    ((:spring_power __spring_power) 0.0)
    ((:task_power __task_power) 0.0)
    ((:damping_power __damping_power) 0.0)
    ((:gamma_dissipation_power __gamma_dissipation_power) 0.0)
    ((:bidirectional_power __bidirectional_power) 0.0)
    ((:storage_difference_a __storage_difference_a) 0.0)
    ((:alpha_accounting_coefficient __alpha_accounting_coefficient) 0.0)
    ((:potential_coefficient_b __potential_coefficient_b) 0.0)
    ((:alpha_change_energy __alpha_change_energy) 0.0)
    ((:rho_change_energy __rho_change_energy) 0.0)
    ((:alpha_change_power __alpha_change_power) 0.0)
    ((:rho_change_power __rho_change_power) 0.0)
    ((:bidirectional_draw_power __bidirectional_draw_power) 0.0)
    ((:alpha_draw_power __alpha_draw_power) 0.0)
    ((:rho_draw_power __rho_draw_power) 0.0)
    ((:reference_input_power __reference_input_power) 0.0)
    ((:nullspace_power __nullspace_power) 0.0)
    ((:nominal_nullspace_power __nominal_nullspace_power) 0.0)
    ((:weighted_nullspace_power __weighted_nullspace_power) 0.0)
    ((:nominal_storage __nominal_storage) 0.0)
    ((:real_storage __real_storage) 0.0)
    ((:blended_storage __blended_storage) 0.0)
    ((:real_kinetic_energy __real_kinetic_energy) 0.0)
    ((:nominal_unscaled_potential __nominal_unscaled_potential) 0.0)
    ((:real_unscaled_potential __real_unscaled_potential) 0.0)
    ((:real_energy __real_energy) 0.0)
    ((:real_energy_at_rho_one __real_energy_at_rho_one) 0.0)
    ((:motion_power_at_beta_one __motion_power_at_beta_one) 0.0)
    ((:motion_power __motion_power) 0.0)
    ((:tank_energy_before __tank_energy_before) 0.0)
    ((:tank_energy_unclamped __tank_energy_unclamped) 0.0)
    ((:tank_energy __tank_energy) 0.0)
    ((:tank_recovery_power __tank_recovery_power) 0.0)
    ((:tank_charge_power __tank_charge_power) 0.0)
    ((:tank_draw_power __tank_draw_power) 0.0)
    ((:tank_net_power __tank_net_power) 0.0)
    ((:tank_clamp_energy_correction __tank_clamp_energy_correction) 0.0)
    )
   (send-super :init)
   (setq _header __header)
   (setq _run_id (round __run_id))
   (setq _cycle (round __cycle))
   (setq _publish_drops (round __publish_drops))
   (setq _status (round __status))
   (setq _algorithm_status (round __algorithm_status))
   (setq _diagnostics_valid __diagnostics_valid)
   (setq _period (float __period))
   (setq _wrench_valid __wrench_valid)
   (setq _wrench_fresh __wrench_fresh)
   (setq _wrench_age (float __wrench_age))
   (setq _wrench __wrench)
   (setq _measured_torque __measured_torque)
   (setq _estimated_external_joint_torque __estimated_external_joint_torque)
   (setq _previous_torque __previous_torque)
   (setq _calculated_torque __calculated_torque)
   (setq _commanded_torque __commanded_torque)
   (setq _torque_limited __torque_limited)
   (setq _trajectory_active __trajectory_active)
   (setq _trajectory_velocity_limit __trajectory_velocity_limit)
   (setq _p_goal __p_goal)
   (setq _p __p)
   (setq _dp __dp)
   (setq _p_des __p_des)
   (setq _dp_des __dp_des)
   (setq _ddp_des __ddp_des)
   (setq _p_n __p_n)
   (setq _dp_n __dp_n)
   (setq _p_des_minus_p_n __p_des_minus_p_n)
   (setq _p_des_minus_p __p_des_minus_p)
   (setq _p_n_minus_p __p_n_minus_p)
   (setq _external_force __external_force)
   (setq _external_moment __external_moment)
   (setq _orientation_error __orientation_error)
   (setq _nominal_orientation_error __nominal_orientation_error)
   (setq _angular_velocity __angular_velocity)
   (setq _nominal_angular_velocity __nominal_angular_velocity)
   (setq _q __q)
   (setq _dq __dq)
   (setq _nominal_q __nominal_q)
   (setq _nominal_dq __nominal_dq)
   (setq _nominal_q_next __nominal_q_next)
   (setq _nominal_dq_next __nominal_dq_next)
   (setq _nominal_ddq __nominal_ddq)
   (setq _tracking_error __tracking_error)
   (setq _tracking_velocity_error __tracking_velocity_error)
   (setq _tracking_error_integral __tracking_error_integral)
   (setq _tracking_velocity_gain __tracking_velocity_gain)
   (setq _tracking_position_gain __tracking_position_gain)
   (setq _tracking_integral_gain __tracking_integral_gain)
   (setq _cartesian_tracking_enabled __cartesian_tracking_enabled)
   (setq _cartesian_tracking_error __cartesian_tracking_error)
   (setq _cartesian_tracking_velocity_error __cartesian_tracking_velocity_error)
   (setq _cartesian_tracking_integral __cartesian_tracking_integral)
   (setq _cartesian_compensation_wrench __cartesian_compensation_wrench)
   (setq _cartesian_tracking_velocity_gain __cartesian_tracking_velocity_gain)
   (setq _cartesian_tracking_position_gain __cartesian_tracking_position_gain)
   (setq _cartesian_tracking_integral_gain __cartesian_tracking_integral_gain)
   (setq _task_stiffness __task_stiffness)
   (setq _task_damping __task_damping)
   (setq _external_joint_torque __external_joint_torque)
   (setq _nominal_control_torque __nominal_control_torque)
   (setq _compensation_torque __compensation_torque)
   (setq _auxiliary_torque __auxiliary_torque)
   (setq _orientation_torque __orientation_torque)
   (setq _bidirectional_torque __bidirectional_torque)
   (setq _nominal_bidirectional_torque_applied __nominal_bidirectional_torque_applied)
   (setq _nullspace_torque __nullspace_torque)
   (setq _nominal_nullspace_torque __nominal_nullspace_torque)
   (setq _nullspace_task_leakage __nullspace_task_leakage)
   (setq _nominal_nullspace_task_leakage __nominal_nullspace_task_leakage)
   (setq _alpha (float __alpha))
   (setq _alpha_previous (float __alpha_previous))
   (setq _alpha_dot (float __alpha_dot))
   (setq _rho (float __rho))
   (setq _rho_previous (float __rho_previous))
   (setq _rho_dot (float __rho_dot))
   (setq _rho_energy_candidate (float __rho_energy_candidate))
   (setq _gamma (float __gamma))
   (setq _beta (float __beta))
   (setq _beta_requested (float __beta_requested))
   (setq _tank_charge_switch __tank_charge_switch)
   (setq _stiffness_recovery_switch __stiffness_recovery_switch)
   (setq _tank_at_lower_bound __tank_at_lower_bound)
   (setq _rho_energy_candidate_valid __rho_energy_candidate_valid)
   (setq _rho_within_bounds __rho_within_bounds)
   (setq _real_energy_constraint_satisfied __real_energy_constraint_satisfied)
   (setq _beta_saturated __beta_saturated)
   (setq _motion_power_limit_satisfied __motion_power_limit_satisfied)
   (setq _tank_below_lower_bound __tank_below_lower_bound)
   (setq _tank_zero_clamped __tank_zero_clamped)
   (setq _tank_upper_clamped __tank_upper_clamped)
   (setq _external_error_power_a (float __external_error_power_a))
   (setq _compensation_error_power_b (float __compensation_error_power_b))
   (setq _task_power_preview (float __task_power_preview))
   (setq _task_power_unscaled (float __task_power_unscaled))
   (setq _spring_power (float __spring_power))
   (setq _task_power (float __task_power))
   (setq _damping_power (float __damping_power))
   (setq _gamma_dissipation_power (float __gamma_dissipation_power))
   (setq _bidirectional_power (float __bidirectional_power))
   (setq _storage_difference_a (float __storage_difference_a))
   (setq _alpha_accounting_coefficient (float __alpha_accounting_coefficient))
   (setq _potential_coefficient_b (float __potential_coefficient_b))
   (setq _alpha_change_energy (float __alpha_change_energy))
   (setq _rho_change_energy (float __rho_change_energy))
   (setq _alpha_change_power (float __alpha_change_power))
   (setq _rho_change_power (float __rho_change_power))
   (setq _bidirectional_draw_power (float __bidirectional_draw_power))
   (setq _alpha_draw_power (float __alpha_draw_power))
   (setq _rho_draw_power (float __rho_draw_power))
   (setq _reference_input_power (float __reference_input_power))
   (setq _nullspace_power (float __nullspace_power))
   (setq _nominal_nullspace_power (float __nominal_nullspace_power))
   (setq _weighted_nullspace_power (float __weighted_nullspace_power))
   (setq _nominal_storage (float __nominal_storage))
   (setq _real_storage (float __real_storage))
   (setq _blended_storage (float __blended_storage))
   (setq _real_kinetic_energy (float __real_kinetic_energy))
   (setq _nominal_unscaled_potential (float __nominal_unscaled_potential))
   (setq _real_unscaled_potential (float __real_unscaled_potential))
   (setq _real_energy (float __real_energy))
   (setq _real_energy_at_rho_one (float __real_energy_at_rho_one))
   (setq _motion_power_at_beta_one (float __motion_power_at_beta_one))
   (setq _motion_power (float __motion_power))
   (setq _tank_energy_before (float __tank_energy_before))
   (setq _tank_energy_unclamped (float __tank_energy_unclamped))
   (setq _tank_energy (float __tank_energy))
   (setq _tank_recovery_power (float __tank_recovery_power))
   (setq _tank_charge_power (float __tank_charge_power))
   (setq _tank_draw_power (float __tank_draw_power))
   (setq _tank_net_power (float __tank_net_power))
   (setq _tank_clamp_energy_correction (float __tank_clamp_energy_correction))
   self)
  (:header
   (&rest __header)
   (if (keywordp (car __header))
       (send* _header __header)
     (progn
       (if __header (setq _header (car __header)))
       _header)))
  (:run_id
   (&optional __run_id)
   (if __run_id (setq _run_id __run_id)) _run_id)
  (:cycle
   (&optional __cycle)
   (if __cycle (setq _cycle __cycle)) _cycle)
  (:publish_drops
   (&optional __publish_drops)
   (if __publish_drops (setq _publish_drops __publish_drops)) _publish_drops)
  (:status
   (&optional __status)
   (if __status (setq _status __status)) _status)
  (:algorithm_status
   (&optional __algorithm_status)
   (if __algorithm_status (setq _algorithm_status __algorithm_status)) _algorithm_status)
  (:diagnostics_valid
   (&optional (__diagnostics_valid :null))
   (if (not (eq __diagnostics_valid :null)) (setq _diagnostics_valid __diagnostics_valid)) _diagnostics_valid)
  (:period
   (&optional __period)
   (if __period (setq _period __period)) _period)
  (:wrench_valid
   (&optional (__wrench_valid :null))
   (if (not (eq __wrench_valid :null)) (setq _wrench_valid __wrench_valid)) _wrench_valid)
  (:wrench_fresh
   (&optional (__wrench_fresh :null))
   (if (not (eq __wrench_fresh :null)) (setq _wrench_fresh __wrench_fresh)) _wrench_fresh)
  (:wrench_age
   (&optional __wrench_age)
   (if __wrench_age (setq _wrench_age __wrench_age)) _wrench_age)
  (:wrench
   (&optional __wrench)
   (if __wrench (setq _wrench __wrench)) _wrench)
  (:measured_torque
   (&optional __measured_torque)
   (if __measured_torque (setq _measured_torque __measured_torque)) _measured_torque)
  (:estimated_external_joint_torque
   (&optional __estimated_external_joint_torque)
   (if __estimated_external_joint_torque (setq _estimated_external_joint_torque __estimated_external_joint_torque)) _estimated_external_joint_torque)
  (:previous_torque
   (&optional __previous_torque)
   (if __previous_torque (setq _previous_torque __previous_torque)) _previous_torque)
  (:calculated_torque
   (&optional __calculated_torque)
   (if __calculated_torque (setq _calculated_torque __calculated_torque)) _calculated_torque)
  (:commanded_torque
   (&optional __commanded_torque)
   (if __commanded_torque (setq _commanded_torque __commanded_torque)) _commanded_torque)
  (:torque_limited
   (&optional (__torque_limited :null))
   (if (not (eq __torque_limited :null)) (setq _torque_limited __torque_limited)) _torque_limited)
  (:trajectory_active
   (&optional (__trajectory_active :null))
   (if (not (eq __trajectory_active :null)) (setq _trajectory_active __trajectory_active)) _trajectory_active)
  (:trajectory_velocity_limit
   (&optional __trajectory_velocity_limit)
   (if __trajectory_velocity_limit (setq _trajectory_velocity_limit __trajectory_velocity_limit)) _trajectory_velocity_limit)
  (:p_goal
   (&optional __p_goal)
   (if __p_goal (setq _p_goal __p_goal)) _p_goal)
  (:p
   (&optional __p)
   (if __p (setq _p __p)) _p)
  (:dp
   (&optional __dp)
   (if __dp (setq _dp __dp)) _dp)
  (:p_des
   (&optional __p_des)
   (if __p_des (setq _p_des __p_des)) _p_des)
  (:dp_des
   (&optional __dp_des)
   (if __dp_des (setq _dp_des __dp_des)) _dp_des)
  (:ddp_des
   (&optional __ddp_des)
   (if __ddp_des (setq _ddp_des __ddp_des)) _ddp_des)
  (:p_n
   (&optional __p_n)
   (if __p_n (setq _p_n __p_n)) _p_n)
  (:dp_n
   (&optional __dp_n)
   (if __dp_n (setq _dp_n __dp_n)) _dp_n)
  (:p_des_minus_p_n
   (&optional __p_des_minus_p_n)
   (if __p_des_minus_p_n (setq _p_des_minus_p_n __p_des_minus_p_n)) _p_des_minus_p_n)
  (:p_des_minus_p
   (&optional __p_des_minus_p)
   (if __p_des_minus_p (setq _p_des_minus_p __p_des_minus_p)) _p_des_minus_p)
  (:p_n_minus_p
   (&optional __p_n_minus_p)
   (if __p_n_minus_p (setq _p_n_minus_p __p_n_minus_p)) _p_n_minus_p)
  (:external_force
   (&optional __external_force)
   (if __external_force (setq _external_force __external_force)) _external_force)
  (:external_moment
   (&optional __external_moment)
   (if __external_moment (setq _external_moment __external_moment)) _external_moment)
  (:orientation_error
   (&optional __orientation_error)
   (if __orientation_error (setq _orientation_error __orientation_error)) _orientation_error)
  (:nominal_orientation_error
   (&optional __nominal_orientation_error)
   (if __nominal_orientation_error (setq _nominal_orientation_error __nominal_orientation_error)) _nominal_orientation_error)
  (:angular_velocity
   (&optional __angular_velocity)
   (if __angular_velocity (setq _angular_velocity __angular_velocity)) _angular_velocity)
  (:nominal_angular_velocity
   (&optional __nominal_angular_velocity)
   (if __nominal_angular_velocity (setq _nominal_angular_velocity __nominal_angular_velocity)) _nominal_angular_velocity)
  (:q
   (&optional __q)
   (if __q (setq _q __q)) _q)
  (:dq
   (&optional __dq)
   (if __dq (setq _dq __dq)) _dq)
  (:nominal_q
   (&optional __nominal_q)
   (if __nominal_q (setq _nominal_q __nominal_q)) _nominal_q)
  (:nominal_dq
   (&optional __nominal_dq)
   (if __nominal_dq (setq _nominal_dq __nominal_dq)) _nominal_dq)
  (:nominal_q_next
   (&optional __nominal_q_next)
   (if __nominal_q_next (setq _nominal_q_next __nominal_q_next)) _nominal_q_next)
  (:nominal_dq_next
   (&optional __nominal_dq_next)
   (if __nominal_dq_next (setq _nominal_dq_next __nominal_dq_next)) _nominal_dq_next)
  (:nominal_ddq
   (&optional __nominal_ddq)
   (if __nominal_ddq (setq _nominal_ddq __nominal_ddq)) _nominal_ddq)
  (:tracking_error
   (&optional __tracking_error)
   (if __tracking_error (setq _tracking_error __tracking_error)) _tracking_error)
  (:tracking_velocity_error
   (&optional __tracking_velocity_error)
   (if __tracking_velocity_error (setq _tracking_velocity_error __tracking_velocity_error)) _tracking_velocity_error)
  (:tracking_error_integral
   (&optional __tracking_error_integral)
   (if __tracking_error_integral (setq _tracking_error_integral __tracking_error_integral)) _tracking_error_integral)
  (:tracking_velocity_gain
   (&optional __tracking_velocity_gain)
   (if __tracking_velocity_gain (setq _tracking_velocity_gain __tracking_velocity_gain)) _tracking_velocity_gain)
  (:tracking_position_gain
   (&optional __tracking_position_gain)
   (if __tracking_position_gain (setq _tracking_position_gain __tracking_position_gain)) _tracking_position_gain)
  (:tracking_integral_gain
   (&optional __tracking_integral_gain)
   (if __tracking_integral_gain (setq _tracking_integral_gain __tracking_integral_gain)) _tracking_integral_gain)
  (:cartesian_tracking_enabled
   (&optional (__cartesian_tracking_enabled :null))
   (if (not (eq __cartesian_tracking_enabled :null)) (setq _cartesian_tracking_enabled __cartesian_tracking_enabled)) _cartesian_tracking_enabled)
  (:cartesian_tracking_error
   (&optional __cartesian_tracking_error)
   (if __cartesian_tracking_error (setq _cartesian_tracking_error __cartesian_tracking_error)) _cartesian_tracking_error)
  (:cartesian_tracking_velocity_error
   (&optional __cartesian_tracking_velocity_error)
   (if __cartesian_tracking_velocity_error (setq _cartesian_tracking_velocity_error __cartesian_tracking_velocity_error)) _cartesian_tracking_velocity_error)
  (:cartesian_tracking_integral
   (&optional __cartesian_tracking_integral)
   (if __cartesian_tracking_integral (setq _cartesian_tracking_integral __cartesian_tracking_integral)) _cartesian_tracking_integral)
  (:cartesian_compensation_wrench
   (&optional __cartesian_compensation_wrench)
   (if __cartesian_compensation_wrench (setq _cartesian_compensation_wrench __cartesian_compensation_wrench)) _cartesian_compensation_wrench)
  (:cartesian_tracking_velocity_gain
   (&optional __cartesian_tracking_velocity_gain)
   (if __cartesian_tracking_velocity_gain (setq _cartesian_tracking_velocity_gain __cartesian_tracking_velocity_gain)) _cartesian_tracking_velocity_gain)
  (:cartesian_tracking_position_gain
   (&optional __cartesian_tracking_position_gain)
   (if __cartesian_tracking_position_gain (setq _cartesian_tracking_position_gain __cartesian_tracking_position_gain)) _cartesian_tracking_position_gain)
  (:cartesian_tracking_integral_gain
   (&optional __cartesian_tracking_integral_gain)
   (if __cartesian_tracking_integral_gain (setq _cartesian_tracking_integral_gain __cartesian_tracking_integral_gain)) _cartesian_tracking_integral_gain)
  (:task_stiffness
   (&optional __task_stiffness)
   (if __task_stiffness (setq _task_stiffness __task_stiffness)) _task_stiffness)
  (:task_damping
   (&optional __task_damping)
   (if __task_damping (setq _task_damping __task_damping)) _task_damping)
  (:external_joint_torque
   (&optional __external_joint_torque)
   (if __external_joint_torque (setq _external_joint_torque __external_joint_torque)) _external_joint_torque)
  (:nominal_control_torque
   (&optional __nominal_control_torque)
   (if __nominal_control_torque (setq _nominal_control_torque __nominal_control_torque)) _nominal_control_torque)
  (:compensation_torque
   (&optional __compensation_torque)
   (if __compensation_torque (setq _compensation_torque __compensation_torque)) _compensation_torque)
  (:auxiliary_torque
   (&optional __auxiliary_torque)
   (if __auxiliary_torque (setq _auxiliary_torque __auxiliary_torque)) _auxiliary_torque)
  (:orientation_torque
   (&optional __orientation_torque)
   (if __orientation_torque (setq _orientation_torque __orientation_torque)) _orientation_torque)
  (:bidirectional_torque
   (&optional __bidirectional_torque)
   (if __bidirectional_torque (setq _bidirectional_torque __bidirectional_torque)) _bidirectional_torque)
  (:nominal_bidirectional_torque_applied
   (&optional __nominal_bidirectional_torque_applied)
   (if __nominal_bidirectional_torque_applied (setq _nominal_bidirectional_torque_applied __nominal_bidirectional_torque_applied)) _nominal_bidirectional_torque_applied)
  (:nullspace_torque
   (&optional __nullspace_torque)
   (if __nullspace_torque (setq _nullspace_torque __nullspace_torque)) _nullspace_torque)
  (:nominal_nullspace_torque
   (&optional __nominal_nullspace_torque)
   (if __nominal_nullspace_torque (setq _nominal_nullspace_torque __nominal_nullspace_torque)) _nominal_nullspace_torque)
  (:nullspace_task_leakage
   (&optional __nullspace_task_leakage)
   (if __nullspace_task_leakage (setq _nullspace_task_leakage __nullspace_task_leakage)) _nullspace_task_leakage)
  (:nominal_nullspace_task_leakage
   (&optional __nominal_nullspace_task_leakage)
   (if __nominal_nullspace_task_leakage (setq _nominal_nullspace_task_leakage __nominal_nullspace_task_leakage)) _nominal_nullspace_task_leakage)
  (:alpha
   (&optional __alpha)
   (if __alpha (setq _alpha __alpha)) _alpha)
  (:alpha_previous
   (&optional __alpha_previous)
   (if __alpha_previous (setq _alpha_previous __alpha_previous)) _alpha_previous)
  (:alpha_dot
   (&optional __alpha_dot)
   (if __alpha_dot (setq _alpha_dot __alpha_dot)) _alpha_dot)
  (:rho
   (&optional __rho)
   (if __rho (setq _rho __rho)) _rho)
  (:rho_previous
   (&optional __rho_previous)
   (if __rho_previous (setq _rho_previous __rho_previous)) _rho_previous)
  (:rho_dot
   (&optional __rho_dot)
   (if __rho_dot (setq _rho_dot __rho_dot)) _rho_dot)
  (:rho_energy_candidate
   (&optional __rho_energy_candidate)
   (if __rho_energy_candidate (setq _rho_energy_candidate __rho_energy_candidate)) _rho_energy_candidate)
  (:gamma
   (&optional __gamma)
   (if __gamma (setq _gamma __gamma)) _gamma)
  (:beta
   (&optional __beta)
   (if __beta (setq _beta __beta)) _beta)
  (:beta_requested
   (&optional __beta_requested)
   (if __beta_requested (setq _beta_requested __beta_requested)) _beta_requested)
  (:tank_charge_switch
   (&optional (__tank_charge_switch :null))
   (if (not (eq __tank_charge_switch :null)) (setq _tank_charge_switch __tank_charge_switch)) _tank_charge_switch)
  (:stiffness_recovery_switch
   (&optional (__stiffness_recovery_switch :null))
   (if (not (eq __stiffness_recovery_switch :null)) (setq _stiffness_recovery_switch __stiffness_recovery_switch)) _stiffness_recovery_switch)
  (:tank_at_lower_bound
   (&optional (__tank_at_lower_bound :null))
   (if (not (eq __tank_at_lower_bound :null)) (setq _tank_at_lower_bound __tank_at_lower_bound)) _tank_at_lower_bound)
  (:rho_energy_candidate_valid
   (&optional (__rho_energy_candidate_valid :null))
   (if (not (eq __rho_energy_candidate_valid :null)) (setq _rho_energy_candidate_valid __rho_energy_candidate_valid)) _rho_energy_candidate_valid)
  (:rho_within_bounds
   (&optional (__rho_within_bounds :null))
   (if (not (eq __rho_within_bounds :null)) (setq _rho_within_bounds __rho_within_bounds)) _rho_within_bounds)
  (:real_energy_constraint_satisfied
   (&optional (__real_energy_constraint_satisfied :null))
   (if (not (eq __real_energy_constraint_satisfied :null)) (setq _real_energy_constraint_satisfied __real_energy_constraint_satisfied)) _real_energy_constraint_satisfied)
  (:beta_saturated
   (&optional (__beta_saturated :null))
   (if (not (eq __beta_saturated :null)) (setq _beta_saturated __beta_saturated)) _beta_saturated)
  (:motion_power_limit_satisfied
   (&optional (__motion_power_limit_satisfied :null))
   (if (not (eq __motion_power_limit_satisfied :null)) (setq _motion_power_limit_satisfied __motion_power_limit_satisfied)) _motion_power_limit_satisfied)
  (:tank_below_lower_bound
   (&optional (__tank_below_lower_bound :null))
   (if (not (eq __tank_below_lower_bound :null)) (setq _tank_below_lower_bound __tank_below_lower_bound)) _tank_below_lower_bound)
  (:tank_zero_clamped
   (&optional (__tank_zero_clamped :null))
   (if (not (eq __tank_zero_clamped :null)) (setq _tank_zero_clamped __tank_zero_clamped)) _tank_zero_clamped)
  (:tank_upper_clamped
   (&optional (__tank_upper_clamped :null))
   (if (not (eq __tank_upper_clamped :null)) (setq _tank_upper_clamped __tank_upper_clamped)) _tank_upper_clamped)
  (:external_error_power_a
   (&optional __external_error_power_a)
   (if __external_error_power_a (setq _external_error_power_a __external_error_power_a)) _external_error_power_a)
  (:compensation_error_power_b
   (&optional __compensation_error_power_b)
   (if __compensation_error_power_b (setq _compensation_error_power_b __compensation_error_power_b)) _compensation_error_power_b)
  (:task_power_preview
   (&optional __task_power_preview)
   (if __task_power_preview (setq _task_power_preview __task_power_preview)) _task_power_preview)
  (:task_power_unscaled
   (&optional __task_power_unscaled)
   (if __task_power_unscaled (setq _task_power_unscaled __task_power_unscaled)) _task_power_unscaled)
  (:spring_power
   (&optional __spring_power)
   (if __spring_power (setq _spring_power __spring_power)) _spring_power)
  (:task_power
   (&optional __task_power)
   (if __task_power (setq _task_power __task_power)) _task_power)
  (:damping_power
   (&optional __damping_power)
   (if __damping_power (setq _damping_power __damping_power)) _damping_power)
  (:gamma_dissipation_power
   (&optional __gamma_dissipation_power)
   (if __gamma_dissipation_power (setq _gamma_dissipation_power __gamma_dissipation_power)) _gamma_dissipation_power)
  (:bidirectional_power
   (&optional __bidirectional_power)
   (if __bidirectional_power (setq _bidirectional_power __bidirectional_power)) _bidirectional_power)
  (:storage_difference_a
   (&optional __storage_difference_a)
   (if __storage_difference_a (setq _storage_difference_a __storage_difference_a)) _storage_difference_a)
  (:alpha_accounting_coefficient
   (&optional __alpha_accounting_coefficient)
   (if __alpha_accounting_coefficient (setq _alpha_accounting_coefficient __alpha_accounting_coefficient)) _alpha_accounting_coefficient)
  (:potential_coefficient_b
   (&optional __potential_coefficient_b)
   (if __potential_coefficient_b (setq _potential_coefficient_b __potential_coefficient_b)) _potential_coefficient_b)
  (:alpha_change_energy
   (&optional __alpha_change_energy)
   (if __alpha_change_energy (setq _alpha_change_energy __alpha_change_energy)) _alpha_change_energy)
  (:rho_change_energy
   (&optional __rho_change_energy)
   (if __rho_change_energy (setq _rho_change_energy __rho_change_energy)) _rho_change_energy)
  (:alpha_change_power
   (&optional __alpha_change_power)
   (if __alpha_change_power (setq _alpha_change_power __alpha_change_power)) _alpha_change_power)
  (:rho_change_power
   (&optional __rho_change_power)
   (if __rho_change_power (setq _rho_change_power __rho_change_power)) _rho_change_power)
  (:bidirectional_draw_power
   (&optional __bidirectional_draw_power)
   (if __bidirectional_draw_power (setq _bidirectional_draw_power __bidirectional_draw_power)) _bidirectional_draw_power)
  (:alpha_draw_power
   (&optional __alpha_draw_power)
   (if __alpha_draw_power (setq _alpha_draw_power __alpha_draw_power)) _alpha_draw_power)
  (:rho_draw_power
   (&optional __rho_draw_power)
   (if __rho_draw_power (setq _rho_draw_power __rho_draw_power)) _rho_draw_power)
  (:reference_input_power
   (&optional __reference_input_power)
   (if __reference_input_power (setq _reference_input_power __reference_input_power)) _reference_input_power)
  (:nullspace_power
   (&optional __nullspace_power)
   (if __nullspace_power (setq _nullspace_power __nullspace_power)) _nullspace_power)
  (:nominal_nullspace_power
   (&optional __nominal_nullspace_power)
   (if __nominal_nullspace_power (setq _nominal_nullspace_power __nominal_nullspace_power)) _nominal_nullspace_power)
  (:weighted_nullspace_power
   (&optional __weighted_nullspace_power)
   (if __weighted_nullspace_power (setq _weighted_nullspace_power __weighted_nullspace_power)) _weighted_nullspace_power)
  (:nominal_storage
   (&optional __nominal_storage)
   (if __nominal_storage (setq _nominal_storage __nominal_storage)) _nominal_storage)
  (:real_storage
   (&optional __real_storage)
   (if __real_storage (setq _real_storage __real_storage)) _real_storage)
  (:blended_storage
   (&optional __blended_storage)
   (if __blended_storage (setq _blended_storage __blended_storage)) _blended_storage)
  (:real_kinetic_energy
   (&optional __real_kinetic_energy)
   (if __real_kinetic_energy (setq _real_kinetic_energy __real_kinetic_energy)) _real_kinetic_energy)
  (:nominal_unscaled_potential
   (&optional __nominal_unscaled_potential)
   (if __nominal_unscaled_potential (setq _nominal_unscaled_potential __nominal_unscaled_potential)) _nominal_unscaled_potential)
  (:real_unscaled_potential
   (&optional __real_unscaled_potential)
   (if __real_unscaled_potential (setq _real_unscaled_potential __real_unscaled_potential)) _real_unscaled_potential)
  (:real_energy
   (&optional __real_energy)
   (if __real_energy (setq _real_energy __real_energy)) _real_energy)
  (:real_energy_at_rho_one
   (&optional __real_energy_at_rho_one)
   (if __real_energy_at_rho_one (setq _real_energy_at_rho_one __real_energy_at_rho_one)) _real_energy_at_rho_one)
  (:motion_power_at_beta_one
   (&optional __motion_power_at_beta_one)
   (if __motion_power_at_beta_one (setq _motion_power_at_beta_one __motion_power_at_beta_one)) _motion_power_at_beta_one)
  (:motion_power
   (&optional __motion_power)
   (if __motion_power (setq _motion_power __motion_power)) _motion_power)
  (:tank_energy_before
   (&optional __tank_energy_before)
   (if __tank_energy_before (setq _tank_energy_before __tank_energy_before)) _tank_energy_before)
  (:tank_energy_unclamped
   (&optional __tank_energy_unclamped)
   (if __tank_energy_unclamped (setq _tank_energy_unclamped __tank_energy_unclamped)) _tank_energy_unclamped)
  (:tank_energy
   (&optional __tank_energy)
   (if __tank_energy (setq _tank_energy __tank_energy)) _tank_energy)
  (:tank_recovery_power
   (&optional __tank_recovery_power)
   (if __tank_recovery_power (setq _tank_recovery_power __tank_recovery_power)) _tank_recovery_power)
  (:tank_charge_power
   (&optional __tank_charge_power)
   (if __tank_charge_power (setq _tank_charge_power __tank_charge_power)) _tank_charge_power)
  (:tank_draw_power
   (&optional __tank_draw_power)
   (if __tank_draw_power (setq _tank_draw_power __tank_draw_power)) _tank_draw_power)
  (:tank_net_power
   (&optional __tank_net_power)
   (if __tank_net_power (setq _tank_net_power __tank_net_power)) _tank_net_power)
  (:tank_clamp_energy_correction
   (&optional __tank_clamp_energy_correction)
   (if __tank_clamp_energy_correction (setq _tank_clamp_energy_correction __tank_clamp_energy_correction)) _tank_clamp_energy_correction)
  (:serialization-length
   ()
   (+
    ;; std_msgs/Header _header
    (send _header :serialization-length)
    ;; uint32 _run_id
    4
    ;; uint64 _cycle
    8
    ;; uint64 _publish_drops
    8
    ;; uint8 _status
    1
    ;; uint8 _algorithm_status
    1
    ;; bool _diagnostics_valid
    1
    ;; float64 _period
    8
    ;; bool _wrench_valid
    1
    ;; bool _wrench_fresh
    1
    ;; float64 _wrench_age
    8
    ;; float64[6] _wrench
    (* 8    6)
    ;; float64[7] _measured_torque
    (* 8    7)
    ;; float64[7] _estimated_external_joint_torque
    (* 8    7)
    ;; float64[7] _previous_torque
    (* 8    7)
    ;; float64[7] _calculated_torque
    (* 8    7)
    ;; float64[7] _commanded_torque
    (* 8    7)
    ;; bool _torque_limited
    1
    ;; bool _trajectory_active
    1
    ;; float64[3] _trajectory_velocity_limit
    (* 8    3)
    ;; float64[3] _p_goal
    (* 8    3)
    ;; float64[3] _p
    (* 8    3)
    ;; float64[3] _dp
    (* 8    3)
    ;; float64[3] _p_des
    (* 8    3)
    ;; float64[3] _dp_des
    (* 8    3)
    ;; float64[3] _ddp_des
    (* 8    3)
    ;; float64[3] _p_n
    (* 8    3)
    ;; float64[3] _dp_n
    (* 8    3)
    ;; float64[3] _p_des_minus_p_n
    (* 8    3)
    ;; float64[3] _p_des_minus_p
    (* 8    3)
    ;; float64[3] _p_n_minus_p
    (* 8    3)
    ;; float64[3] _external_force
    (* 8    3)
    ;; float64[3] _external_moment
    (* 8    3)
    ;; float64[3] _orientation_error
    (* 8    3)
    ;; float64[3] _nominal_orientation_error
    (* 8    3)
    ;; float64[3] _angular_velocity
    (* 8    3)
    ;; float64[3] _nominal_angular_velocity
    (* 8    3)
    ;; float64[7] _q
    (* 8    7)
    ;; float64[7] _dq
    (* 8    7)
    ;; float64[7] _nominal_q
    (* 8    7)
    ;; float64[7] _nominal_dq
    (* 8    7)
    ;; float64[7] _nominal_q_next
    (* 8    7)
    ;; float64[7] _nominal_dq_next
    (* 8    7)
    ;; float64[7] _nominal_ddq
    (* 8    7)
    ;; float64[7] _tracking_error
    (* 8    7)
    ;; float64[7] _tracking_velocity_error
    (* 8    7)
    ;; float64[7] _tracking_error_integral
    (* 8    7)
    ;; float64[7] _tracking_velocity_gain
    (* 8    7)
    ;; float64[7] _tracking_position_gain
    (* 8    7)
    ;; float64[7] _tracking_integral_gain
    (* 8    7)
    ;; bool _cartesian_tracking_enabled
    1
    ;; float64[6] _cartesian_tracking_error
    (* 8    6)
    ;; float64[6] _cartesian_tracking_velocity_error
    (* 8    6)
    ;; float64[6] _cartesian_tracking_integral
    (* 8    6)
    ;; float64[6] _cartesian_compensation_wrench
    (* 8    6)
    ;; float64[6] _cartesian_tracking_velocity_gain
    (* 8    6)
    ;; float64[6] _cartesian_tracking_position_gain
    (* 8    6)
    ;; float64[6] _cartesian_tracking_integral_gain
    (* 8    6)
    ;; float64[3] _task_stiffness
    (* 8    3)
    ;; float64[3] _task_damping
    (* 8    3)
    ;; float64[7] _external_joint_torque
    (* 8    7)
    ;; float64[7] _nominal_control_torque
    (* 8    7)
    ;; float64[7] _compensation_torque
    (* 8    7)
    ;; float64[7] _auxiliary_torque
    (* 8    7)
    ;; float64[7] _orientation_torque
    (* 8    7)
    ;; float64[7] _bidirectional_torque
    (* 8    7)
    ;; float64[7] _nominal_bidirectional_torque_applied
    (* 8    7)
    ;; float64[7] _nullspace_torque
    (* 8    7)
    ;; float64[7] _nominal_nullspace_torque
    (* 8    7)
    ;; float64[3] _nullspace_task_leakage
    (* 8    3)
    ;; float64[3] _nominal_nullspace_task_leakage
    (* 8    3)
    ;; float64 _alpha
    8
    ;; float64 _alpha_previous
    8
    ;; float64 _alpha_dot
    8
    ;; float64 _rho
    8
    ;; float64 _rho_previous
    8
    ;; float64 _rho_dot
    8
    ;; float64 _rho_energy_candidate
    8
    ;; float64 _gamma
    8
    ;; float64 _beta
    8
    ;; float64 _beta_requested
    8
    ;; bool _tank_charge_switch
    1
    ;; bool _stiffness_recovery_switch
    1
    ;; bool _tank_at_lower_bound
    1
    ;; bool _rho_energy_candidate_valid
    1
    ;; bool _rho_within_bounds
    1
    ;; bool _real_energy_constraint_satisfied
    1
    ;; bool _beta_saturated
    1
    ;; bool _motion_power_limit_satisfied
    1
    ;; bool _tank_below_lower_bound
    1
    ;; bool _tank_zero_clamped
    1
    ;; bool _tank_upper_clamped
    1
    ;; float64 _external_error_power_a
    8
    ;; float64 _compensation_error_power_b
    8
    ;; float64 _task_power_preview
    8
    ;; float64 _task_power_unscaled
    8
    ;; float64 _spring_power
    8
    ;; float64 _task_power
    8
    ;; float64 _damping_power
    8
    ;; float64 _gamma_dissipation_power
    8
    ;; float64 _bidirectional_power
    8
    ;; float64 _storage_difference_a
    8
    ;; float64 _alpha_accounting_coefficient
    8
    ;; float64 _potential_coefficient_b
    8
    ;; float64 _alpha_change_energy
    8
    ;; float64 _rho_change_energy
    8
    ;; float64 _alpha_change_power
    8
    ;; float64 _rho_change_power
    8
    ;; float64 _bidirectional_draw_power
    8
    ;; float64 _alpha_draw_power
    8
    ;; float64 _rho_draw_power
    8
    ;; float64 _reference_input_power
    8
    ;; float64 _nullspace_power
    8
    ;; float64 _nominal_nullspace_power
    8
    ;; float64 _weighted_nullspace_power
    8
    ;; float64 _nominal_storage
    8
    ;; float64 _real_storage
    8
    ;; float64 _blended_storage
    8
    ;; float64 _real_kinetic_energy
    8
    ;; float64 _nominal_unscaled_potential
    8
    ;; float64 _real_unscaled_potential
    8
    ;; float64 _real_energy
    8
    ;; float64 _real_energy_at_rho_one
    8
    ;; float64 _motion_power_at_beta_one
    8
    ;; float64 _motion_power
    8
    ;; float64 _tank_energy_before
    8
    ;; float64 _tank_energy_unclamped
    8
    ;; float64 _tank_energy
    8
    ;; float64 _tank_recovery_power
    8
    ;; float64 _tank_charge_power
    8
    ;; float64 _tank_draw_power
    8
    ;; float64 _tank_net_power
    8
    ;; float64 _tank_clamp_energy_correction
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; std_msgs/Header _header
       (send _header :serialize s)
     ;; uint32 _run_id
       (write-long _run_id s)
     ;; uint64 _cycle
#+(or :alpha :irix6 :x86_64)
       (progn (sys::poke _cycle (send s :buffer) (send s :count) :long) (incf (stream-count s) 8))
#-(or :alpha :irix6 :x86_64)
       (cond ((and (class _cycle) (= (length (_cycle . bv)) 2)) ;; bignum
              (write-long (ash (elt (_cycle . bv) 0) 0) s)
              (write-long (ash (elt (_cycle . bv) 1) -1) s))
             ((and (class _cycle) (= (length (_cycle . bv)) 1)) ;; big1
              (write-long (elt (_cycle . bv) 0) s)
              (write-long (if (>= _cycle 0) 0 #xffffffff) s))
             (t                                         ;; integer
              (write-long _cycle s)(write-long (if (>= _cycle 0) 0 #xffffffff) s)))
     ;; uint64 _publish_drops
#+(or :alpha :irix6 :x86_64)
       (progn (sys::poke _publish_drops (send s :buffer) (send s :count) :long) (incf (stream-count s) 8))
#-(or :alpha :irix6 :x86_64)
       (cond ((and (class _publish_drops) (= (length (_publish_drops . bv)) 2)) ;; bignum
              (write-long (ash (elt (_publish_drops . bv) 0) 0) s)
              (write-long (ash (elt (_publish_drops . bv) 1) -1) s))
             ((and (class _publish_drops) (= (length (_publish_drops . bv)) 1)) ;; big1
              (write-long (elt (_publish_drops . bv) 0) s)
              (write-long (if (>= _publish_drops 0) 0 #xffffffff) s))
             (t                                         ;; integer
              (write-long _publish_drops s)(write-long (if (>= _publish_drops 0) 0 #xffffffff) s)))
     ;; uint8 _status
       (write-byte _status s)
     ;; uint8 _algorithm_status
       (write-byte _algorithm_status s)
     ;; bool _diagnostics_valid
       (if _diagnostics_valid (write-byte -1 s) (write-byte 0 s))
     ;; float64 _period
       (sys::poke _period (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; bool _wrench_valid
       (if _wrench_valid (write-byte -1 s) (write-byte 0 s))
     ;; bool _wrench_fresh
       (if _wrench_fresh (write-byte -1 s) (write-byte 0 s))
     ;; float64 _wrench_age
       (sys::poke _wrench_age (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64[6] _wrench
     (dotimes (i 6)
       (sys::poke (elt _wrench i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _measured_torque
     (dotimes (i 7)
       (sys::poke (elt _measured_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _estimated_external_joint_torque
     (dotimes (i 7)
       (sys::poke (elt _estimated_external_joint_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _previous_torque
     (dotimes (i 7)
       (sys::poke (elt _previous_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _calculated_torque
     (dotimes (i 7)
       (sys::poke (elt _calculated_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _commanded_torque
     (dotimes (i 7)
       (sys::poke (elt _commanded_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; bool _torque_limited
       (if _torque_limited (write-byte -1 s) (write-byte 0 s))
     ;; bool _trajectory_active
       (if _trajectory_active (write-byte -1 s) (write-byte 0 s))
     ;; float64[3] _trajectory_velocity_limit
     (dotimes (i 3)
       (sys::poke (elt _trajectory_velocity_limit i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _p_goal
     (dotimes (i 3)
       (sys::poke (elt _p_goal i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _p
     (dotimes (i 3)
       (sys::poke (elt _p i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _dp
     (dotimes (i 3)
       (sys::poke (elt _dp i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _p_des
     (dotimes (i 3)
       (sys::poke (elt _p_des i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _dp_des
     (dotimes (i 3)
       (sys::poke (elt _dp_des i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _ddp_des
     (dotimes (i 3)
       (sys::poke (elt _ddp_des i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _p_n
     (dotimes (i 3)
       (sys::poke (elt _p_n i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _dp_n
     (dotimes (i 3)
       (sys::poke (elt _dp_n i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _p_des_minus_p_n
     (dotimes (i 3)
       (sys::poke (elt _p_des_minus_p_n i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _p_des_minus_p
     (dotimes (i 3)
       (sys::poke (elt _p_des_minus_p i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _p_n_minus_p
     (dotimes (i 3)
       (sys::poke (elt _p_n_minus_p i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _external_force
     (dotimes (i 3)
       (sys::poke (elt _external_force i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _external_moment
     (dotimes (i 3)
       (sys::poke (elt _external_moment i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _orientation_error
     (dotimes (i 3)
       (sys::poke (elt _orientation_error i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _nominal_orientation_error
     (dotimes (i 3)
       (sys::poke (elt _nominal_orientation_error i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _angular_velocity
     (dotimes (i 3)
       (sys::poke (elt _angular_velocity i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _nominal_angular_velocity
     (dotimes (i 3)
       (sys::poke (elt _nominal_angular_velocity i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _q
     (dotimes (i 7)
       (sys::poke (elt _q i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _dq
     (dotimes (i 7)
       (sys::poke (elt _dq i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _nominal_q
     (dotimes (i 7)
       (sys::poke (elt _nominal_q i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _nominal_dq
     (dotimes (i 7)
       (sys::poke (elt _nominal_dq i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _nominal_q_next
     (dotimes (i 7)
       (sys::poke (elt _nominal_q_next i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _nominal_dq_next
     (dotimes (i 7)
       (sys::poke (elt _nominal_dq_next i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _nominal_ddq
     (dotimes (i 7)
       (sys::poke (elt _nominal_ddq i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _tracking_error
     (dotimes (i 7)
       (sys::poke (elt _tracking_error i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _tracking_velocity_error
     (dotimes (i 7)
       (sys::poke (elt _tracking_velocity_error i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _tracking_error_integral
     (dotimes (i 7)
       (sys::poke (elt _tracking_error_integral i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _tracking_velocity_gain
     (dotimes (i 7)
       (sys::poke (elt _tracking_velocity_gain i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _tracking_position_gain
     (dotimes (i 7)
       (sys::poke (elt _tracking_position_gain i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _tracking_integral_gain
     (dotimes (i 7)
       (sys::poke (elt _tracking_integral_gain i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; bool _cartesian_tracking_enabled
       (if _cartesian_tracking_enabled (write-byte -1 s) (write-byte 0 s))
     ;; float64[6] _cartesian_tracking_error
     (dotimes (i 6)
       (sys::poke (elt _cartesian_tracking_error i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[6] _cartesian_tracking_velocity_error
     (dotimes (i 6)
       (sys::poke (elt _cartesian_tracking_velocity_error i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[6] _cartesian_tracking_integral
     (dotimes (i 6)
       (sys::poke (elt _cartesian_tracking_integral i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[6] _cartesian_compensation_wrench
     (dotimes (i 6)
       (sys::poke (elt _cartesian_compensation_wrench i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[6] _cartesian_tracking_velocity_gain
     (dotimes (i 6)
       (sys::poke (elt _cartesian_tracking_velocity_gain i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[6] _cartesian_tracking_position_gain
     (dotimes (i 6)
       (sys::poke (elt _cartesian_tracking_position_gain i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[6] _cartesian_tracking_integral_gain
     (dotimes (i 6)
       (sys::poke (elt _cartesian_tracking_integral_gain i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _task_stiffness
     (dotimes (i 3)
       (sys::poke (elt _task_stiffness i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _task_damping
     (dotimes (i 3)
       (sys::poke (elt _task_damping i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _external_joint_torque
     (dotimes (i 7)
       (sys::poke (elt _external_joint_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _nominal_control_torque
     (dotimes (i 7)
       (sys::poke (elt _nominal_control_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _compensation_torque
     (dotimes (i 7)
       (sys::poke (elt _compensation_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _auxiliary_torque
     (dotimes (i 7)
       (sys::poke (elt _auxiliary_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _orientation_torque
     (dotimes (i 7)
       (sys::poke (elt _orientation_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _bidirectional_torque
     (dotimes (i 7)
       (sys::poke (elt _bidirectional_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _nominal_bidirectional_torque_applied
     (dotimes (i 7)
       (sys::poke (elt _nominal_bidirectional_torque_applied i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _nullspace_torque
     (dotimes (i 7)
       (sys::poke (elt _nullspace_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[7] _nominal_nullspace_torque
     (dotimes (i 7)
       (sys::poke (elt _nominal_nullspace_torque i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _nullspace_task_leakage
     (dotimes (i 3)
       (sys::poke (elt _nullspace_task_leakage i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64[3] _nominal_nullspace_task_leakage
     (dotimes (i 3)
       (sys::poke (elt _nominal_nullspace_task_leakage i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;; float64 _alpha
       (sys::poke _alpha (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _alpha_previous
       (sys::poke _alpha_previous (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _alpha_dot
       (sys::poke _alpha_dot (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _rho
       (sys::poke _rho (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _rho_previous
       (sys::poke _rho_previous (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _rho_dot
       (sys::poke _rho_dot (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _rho_energy_candidate
       (sys::poke _rho_energy_candidate (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _gamma
       (sys::poke _gamma (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _beta
       (sys::poke _beta (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _beta_requested
       (sys::poke _beta_requested (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; bool _tank_charge_switch
       (if _tank_charge_switch (write-byte -1 s) (write-byte 0 s))
     ;; bool _stiffness_recovery_switch
       (if _stiffness_recovery_switch (write-byte -1 s) (write-byte 0 s))
     ;; bool _tank_at_lower_bound
       (if _tank_at_lower_bound (write-byte -1 s) (write-byte 0 s))
     ;; bool _rho_energy_candidate_valid
       (if _rho_energy_candidate_valid (write-byte -1 s) (write-byte 0 s))
     ;; bool _rho_within_bounds
       (if _rho_within_bounds (write-byte -1 s) (write-byte 0 s))
     ;; bool _real_energy_constraint_satisfied
       (if _real_energy_constraint_satisfied (write-byte -1 s) (write-byte 0 s))
     ;; bool _beta_saturated
       (if _beta_saturated (write-byte -1 s) (write-byte 0 s))
     ;; bool _motion_power_limit_satisfied
       (if _motion_power_limit_satisfied (write-byte -1 s) (write-byte 0 s))
     ;; bool _tank_below_lower_bound
       (if _tank_below_lower_bound (write-byte -1 s) (write-byte 0 s))
     ;; bool _tank_zero_clamped
       (if _tank_zero_clamped (write-byte -1 s) (write-byte 0 s))
     ;; bool _tank_upper_clamped
       (if _tank_upper_clamped (write-byte -1 s) (write-byte 0 s))
     ;; float64 _external_error_power_a
       (sys::poke _external_error_power_a (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _compensation_error_power_b
       (sys::poke _compensation_error_power_b (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _task_power_preview
       (sys::poke _task_power_preview (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _task_power_unscaled
       (sys::poke _task_power_unscaled (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _spring_power
       (sys::poke _spring_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _task_power
       (sys::poke _task_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _damping_power
       (sys::poke _damping_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _gamma_dissipation_power
       (sys::poke _gamma_dissipation_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _bidirectional_power
       (sys::poke _bidirectional_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _storage_difference_a
       (sys::poke _storage_difference_a (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _alpha_accounting_coefficient
       (sys::poke _alpha_accounting_coefficient (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _potential_coefficient_b
       (sys::poke _potential_coefficient_b (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _alpha_change_energy
       (sys::poke _alpha_change_energy (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _rho_change_energy
       (sys::poke _rho_change_energy (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _alpha_change_power
       (sys::poke _alpha_change_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _rho_change_power
       (sys::poke _rho_change_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _bidirectional_draw_power
       (sys::poke _bidirectional_draw_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _alpha_draw_power
       (sys::poke _alpha_draw_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _rho_draw_power
       (sys::poke _rho_draw_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _reference_input_power
       (sys::poke _reference_input_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _nullspace_power
       (sys::poke _nullspace_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _nominal_nullspace_power
       (sys::poke _nominal_nullspace_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _weighted_nullspace_power
       (sys::poke _weighted_nullspace_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _nominal_storage
       (sys::poke _nominal_storage (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _real_storage
       (sys::poke _real_storage (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _blended_storage
       (sys::poke _blended_storage (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _real_kinetic_energy
       (sys::poke _real_kinetic_energy (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _nominal_unscaled_potential
       (sys::poke _nominal_unscaled_potential (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _real_unscaled_potential
       (sys::poke _real_unscaled_potential (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _real_energy
       (sys::poke _real_energy (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _real_energy_at_rho_one
       (sys::poke _real_energy_at_rho_one (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _motion_power_at_beta_one
       (sys::poke _motion_power_at_beta_one (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _motion_power
       (sys::poke _motion_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_energy_before
       (sys::poke _tank_energy_before (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_energy_unclamped
       (sys::poke _tank_energy_unclamped (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_energy
       (sys::poke _tank_energy (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_recovery_power
       (sys::poke _tank_recovery_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_charge_power
       (sys::poke _tank_charge_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_draw_power
       (sys::poke _tank_draw_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_net_power
       (sys::poke _tank_net_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_clamp_energy_correction
       (sys::poke _tank_clamp_energy_correction (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; std_msgs/Header _header
     (send _header :deserialize buf ptr-) (incf ptr- (send _header :serialization-length))
   ;; uint32 _run_id
     (setq _run_id (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; uint64 _cycle
     
#+(or :alpha :irix6 :x86_64)
      (setf _cycle (prog1 (sys::peek buf ptr- :long) (incf ptr- 8)))
#-(or :alpha :irix6 :x86_64)
      (setf _cycle (let ((b0 (prog1 (sys::peek buf ptr- :integer) (incf ptr- 4)))
                  (b1 (prog1 (sys::peek buf ptr- :integer) (incf ptr- 4))))
              (cond ((= b1 -1) b0)
                     ((and (= b1  0)
                           (<= lisp::most-negative-fixnum b0 lisp::most-positive-fixnum))
                      b0)
                    ((= b1  0) (make-instance bignum :size 1 :bv (integer-vector b0)))
                    (t (make-instance bignum :size 2 :bv (integer-vector b0 (ash b1 1)))))))
   ;; uint64 _publish_drops
     
#+(or :alpha :irix6 :x86_64)
      (setf _publish_drops (prog1 (sys::peek buf ptr- :long) (incf ptr- 8)))
#-(or :alpha :irix6 :x86_64)
      (setf _publish_drops (let ((b0 (prog1 (sys::peek buf ptr- :integer) (incf ptr- 4)))
                  (b1 (prog1 (sys::peek buf ptr- :integer) (incf ptr- 4))))
              (cond ((= b1 -1) b0)
                     ((and (= b1  0)
                           (<= lisp::most-negative-fixnum b0 lisp::most-positive-fixnum))
                      b0)
                    ((= b1  0) (make-instance bignum :size 1 :bv (integer-vector b0)))
                    (t (make-instance bignum :size 2 :bv (integer-vector b0 (ash b1 1)))))))
   ;; uint8 _status
     (setq _status (sys::peek buf ptr- :char)) (incf ptr- 1)
   ;; uint8 _algorithm_status
     (setq _algorithm_status (sys::peek buf ptr- :char)) (incf ptr- 1)
   ;; bool _diagnostics_valid
     (setq _diagnostics_valid (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; float64 _period
     (setq _period (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; bool _wrench_valid
     (setq _wrench_valid (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _wrench_fresh
     (setq _wrench_fresh (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; float64 _wrench_age
     (setq _wrench_age (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64[6] _wrench
   (dotimes (i (length _wrench))
     (setf (elt _wrench i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _measured_torque
   (dotimes (i (length _measured_torque))
     (setf (elt _measured_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _estimated_external_joint_torque
   (dotimes (i (length _estimated_external_joint_torque))
     (setf (elt _estimated_external_joint_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _previous_torque
   (dotimes (i (length _previous_torque))
     (setf (elt _previous_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _calculated_torque
   (dotimes (i (length _calculated_torque))
     (setf (elt _calculated_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _commanded_torque
   (dotimes (i (length _commanded_torque))
     (setf (elt _commanded_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; bool _torque_limited
     (setq _torque_limited (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _trajectory_active
     (setq _trajectory_active (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; float64[3] _trajectory_velocity_limit
   (dotimes (i (length _trajectory_velocity_limit))
     (setf (elt _trajectory_velocity_limit i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _p_goal
   (dotimes (i (length _p_goal))
     (setf (elt _p_goal i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _p
   (dotimes (i (length _p))
     (setf (elt _p i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _dp
   (dotimes (i (length _dp))
     (setf (elt _dp i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _p_des
   (dotimes (i (length _p_des))
     (setf (elt _p_des i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _dp_des
   (dotimes (i (length _dp_des))
     (setf (elt _dp_des i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _ddp_des
   (dotimes (i (length _ddp_des))
     (setf (elt _ddp_des i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _p_n
   (dotimes (i (length _p_n))
     (setf (elt _p_n i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _dp_n
   (dotimes (i (length _dp_n))
     (setf (elt _dp_n i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _p_des_minus_p_n
   (dotimes (i (length _p_des_minus_p_n))
     (setf (elt _p_des_minus_p_n i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _p_des_minus_p
   (dotimes (i (length _p_des_minus_p))
     (setf (elt _p_des_minus_p i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _p_n_minus_p
   (dotimes (i (length _p_n_minus_p))
     (setf (elt _p_n_minus_p i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _external_force
   (dotimes (i (length _external_force))
     (setf (elt _external_force i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _external_moment
   (dotimes (i (length _external_moment))
     (setf (elt _external_moment i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _orientation_error
   (dotimes (i (length _orientation_error))
     (setf (elt _orientation_error i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _nominal_orientation_error
   (dotimes (i (length _nominal_orientation_error))
     (setf (elt _nominal_orientation_error i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _angular_velocity
   (dotimes (i (length _angular_velocity))
     (setf (elt _angular_velocity i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _nominal_angular_velocity
   (dotimes (i (length _nominal_angular_velocity))
     (setf (elt _nominal_angular_velocity i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _q
   (dotimes (i (length _q))
     (setf (elt _q i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _dq
   (dotimes (i (length _dq))
     (setf (elt _dq i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _nominal_q
   (dotimes (i (length _nominal_q))
     (setf (elt _nominal_q i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _nominal_dq
   (dotimes (i (length _nominal_dq))
     (setf (elt _nominal_dq i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _nominal_q_next
   (dotimes (i (length _nominal_q_next))
     (setf (elt _nominal_q_next i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _nominal_dq_next
   (dotimes (i (length _nominal_dq_next))
     (setf (elt _nominal_dq_next i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _nominal_ddq
   (dotimes (i (length _nominal_ddq))
     (setf (elt _nominal_ddq i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _tracking_error
   (dotimes (i (length _tracking_error))
     (setf (elt _tracking_error i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _tracking_velocity_error
   (dotimes (i (length _tracking_velocity_error))
     (setf (elt _tracking_velocity_error i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _tracking_error_integral
   (dotimes (i (length _tracking_error_integral))
     (setf (elt _tracking_error_integral i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _tracking_velocity_gain
   (dotimes (i (length _tracking_velocity_gain))
     (setf (elt _tracking_velocity_gain i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _tracking_position_gain
   (dotimes (i (length _tracking_position_gain))
     (setf (elt _tracking_position_gain i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _tracking_integral_gain
   (dotimes (i (length _tracking_integral_gain))
     (setf (elt _tracking_integral_gain i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; bool _cartesian_tracking_enabled
     (setq _cartesian_tracking_enabled (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; float64[6] _cartesian_tracking_error
   (dotimes (i (length _cartesian_tracking_error))
     (setf (elt _cartesian_tracking_error i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[6] _cartesian_tracking_velocity_error
   (dotimes (i (length _cartesian_tracking_velocity_error))
     (setf (elt _cartesian_tracking_velocity_error i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[6] _cartesian_tracking_integral
   (dotimes (i (length _cartesian_tracking_integral))
     (setf (elt _cartesian_tracking_integral i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[6] _cartesian_compensation_wrench
   (dotimes (i (length _cartesian_compensation_wrench))
     (setf (elt _cartesian_compensation_wrench i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[6] _cartesian_tracking_velocity_gain
   (dotimes (i (length _cartesian_tracking_velocity_gain))
     (setf (elt _cartesian_tracking_velocity_gain i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[6] _cartesian_tracking_position_gain
   (dotimes (i (length _cartesian_tracking_position_gain))
     (setf (elt _cartesian_tracking_position_gain i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[6] _cartesian_tracking_integral_gain
   (dotimes (i (length _cartesian_tracking_integral_gain))
     (setf (elt _cartesian_tracking_integral_gain i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _task_stiffness
   (dotimes (i (length _task_stiffness))
     (setf (elt _task_stiffness i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _task_damping
   (dotimes (i (length _task_damping))
     (setf (elt _task_damping i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _external_joint_torque
   (dotimes (i (length _external_joint_torque))
     (setf (elt _external_joint_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _nominal_control_torque
   (dotimes (i (length _nominal_control_torque))
     (setf (elt _nominal_control_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _compensation_torque
   (dotimes (i (length _compensation_torque))
     (setf (elt _compensation_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _auxiliary_torque
   (dotimes (i (length _auxiliary_torque))
     (setf (elt _auxiliary_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _orientation_torque
   (dotimes (i (length _orientation_torque))
     (setf (elt _orientation_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _bidirectional_torque
   (dotimes (i (length _bidirectional_torque))
     (setf (elt _bidirectional_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _nominal_bidirectional_torque_applied
   (dotimes (i (length _nominal_bidirectional_torque_applied))
     (setf (elt _nominal_bidirectional_torque_applied i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _nullspace_torque
   (dotimes (i (length _nullspace_torque))
     (setf (elt _nullspace_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[7] _nominal_nullspace_torque
   (dotimes (i (length _nominal_nullspace_torque))
     (setf (elt _nominal_nullspace_torque i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _nullspace_task_leakage
   (dotimes (i (length _nullspace_task_leakage))
     (setf (elt _nullspace_task_leakage i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64[3] _nominal_nullspace_task_leakage
   (dotimes (i (length _nominal_nullspace_task_leakage))
     (setf (elt _nominal_nullspace_task_leakage i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;; float64 _alpha
     (setq _alpha (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _alpha_previous
     (setq _alpha_previous (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _alpha_dot
     (setq _alpha_dot (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _rho
     (setq _rho (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _rho_previous
     (setq _rho_previous (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _rho_dot
     (setq _rho_dot (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _rho_energy_candidate
     (setq _rho_energy_candidate (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _gamma
     (setq _gamma (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _beta
     (setq _beta (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _beta_requested
     (setq _beta_requested (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; bool _tank_charge_switch
     (setq _tank_charge_switch (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _stiffness_recovery_switch
     (setq _stiffness_recovery_switch (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _tank_at_lower_bound
     (setq _tank_at_lower_bound (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _rho_energy_candidate_valid
     (setq _rho_energy_candidate_valid (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _rho_within_bounds
     (setq _rho_within_bounds (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _real_energy_constraint_satisfied
     (setq _real_energy_constraint_satisfied (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _beta_saturated
     (setq _beta_saturated (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _motion_power_limit_satisfied
     (setq _motion_power_limit_satisfied (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _tank_below_lower_bound
     (setq _tank_below_lower_bound (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _tank_zero_clamped
     (setq _tank_zero_clamped (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _tank_upper_clamped
     (setq _tank_upper_clamped (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; float64 _external_error_power_a
     (setq _external_error_power_a (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _compensation_error_power_b
     (setq _compensation_error_power_b (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _task_power_preview
     (setq _task_power_preview (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _task_power_unscaled
     (setq _task_power_unscaled (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _spring_power
     (setq _spring_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _task_power
     (setq _task_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _damping_power
     (setq _damping_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _gamma_dissipation_power
     (setq _gamma_dissipation_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _bidirectional_power
     (setq _bidirectional_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _storage_difference_a
     (setq _storage_difference_a (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _alpha_accounting_coefficient
     (setq _alpha_accounting_coefficient (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _potential_coefficient_b
     (setq _potential_coefficient_b (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _alpha_change_energy
     (setq _alpha_change_energy (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _rho_change_energy
     (setq _rho_change_energy (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _alpha_change_power
     (setq _alpha_change_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _rho_change_power
     (setq _rho_change_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _bidirectional_draw_power
     (setq _bidirectional_draw_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _alpha_draw_power
     (setq _alpha_draw_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _rho_draw_power
     (setq _rho_draw_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _reference_input_power
     (setq _reference_input_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _nullspace_power
     (setq _nullspace_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _nominal_nullspace_power
     (setq _nominal_nullspace_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _weighted_nullspace_power
     (setq _weighted_nullspace_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _nominal_storage
     (setq _nominal_storage (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _real_storage
     (setq _real_storage (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _blended_storage
     (setq _blended_storage (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _real_kinetic_energy
     (setq _real_kinetic_energy (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _nominal_unscaled_potential
     (setq _nominal_unscaled_potential (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _real_unscaled_potential
     (setq _real_unscaled_potential (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _real_energy
     (setq _real_energy (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _real_energy_at_rho_one
     (setq _real_energy_at_rho_one (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _motion_power_at_beta_one
     (setq _motion_power_at_beta_one (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _motion_power
     (setq _motion_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_energy_before
     (setq _tank_energy_before (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_energy_unclamped
     (setq _tank_energy_unclamped (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_energy
     (setq _tank_energy (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_recovery_power
     (setq _tank_recovery_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_charge_power
     (setq _tank_charge_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_draw_power
     (setq _tank_draw_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_net_power
     (setq _tank_net_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_clamp_energy_correction
     (setq _tank_clamp_energy_correction (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(setf (get grinding_experiment::GrindingDiagnostics :md5sum-) "636d38ec35025f2bc682fc1a918b2673")
(setf (get grinding_experiment::GrindingDiagnostics :datatype-) "grinding_experiment/GrindingDiagnostics")
(setf (get grinding_experiment::GrindingDiagnostics :definition-)
      "# Transport status is separate from the algorithm result.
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

")



(provide :grinding_experiment/GrindingDiagnostics "636d38ec35025f2bc682fc1a918b2673")


