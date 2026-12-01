#include "../include/bidirectional_energy_flow_control.h"

#include <algorithm>
#include <cmath>

namespace variable_stiffness_controllers {
namespace {
constexpr double kNumericalEpsilon = 1.0e-9;
constexpr double kMaximumPeriod = 0.1;
constexpr double kTwoPi = 2.0 * 3.14159265358979323846;
}  // namespace

bool BidirectionalEnergyFlowControl::configure(
    const BidirectionalEnergyFlowParameters& parameters,
    const RobotModelProvider* model_provider) {
  if (model_provider == nullptr || parameters.inertia_scale <= 0.0 ||
      parameters.tank_initial_energy < 0.0 ||
      parameters.tank_lower_bound <= 0.0 ||
      parameters.tank_upper_bound <= parameters.tank_lower_bound ||
      parameters.tank_initial_energy > parameters.tank_upper_bound ||
      !std::isfinite(parameters.external_power_deadband) ||
      parameters.external_power_deadband < 0.0 ||
      parameters.alpha_filter_cutoff <= 0.0 ||
      !std::isfinite(parameters.forced_alpha) ||
      parameters.forced_alpha < 0.0 || parameters.forced_alpha > 1.0 ||
      !parameters.task_stiffness.allFinite() ||
      !parameters.task_damping.allFinite() ||
      !parameters.tracking_velocity_gain.allFinite() ||
      !parameters.tracking_position_gain.allFinite() ||
      !parameters.tracking_integral_gain.allFinite() ||
      (parameters.tracking_velocity_gain.diagonal().array() < 0.0).any() ||
      (parameters.tracking_position_gain.diagonal().array() < 0.0).any() ||
      (parameters.tracking_integral_gain.diagonal().array() < 0.0).any() ||
      !parameters.tracking_integral_limit.allFinite() ||
      !parameters.nullspace_stiffness.allFinite() ||
      !parameters.nullspace_damping.allFinite() ||
      parameters.nullspace_projection_damping <= 0.0 ||
      (parameters.nullspace_stiffness.diagonal().array() < 0.0).any() ||
      (parameters.nullspace_damping.diagonal().array() < 0.0).any()) {
    return false;
  }
  parameters_ = parameters;
  model_provider_ = model_provider;
  configured_ = true;
  initialized_ = false;
  return true;
}

bool BidirectionalEnergyFlowControl::initialize(
    const ControlInput& initial_input, const ControlTarget& initial_target) {
  if (!configured_ || !validateInput(initial_input, initial_target, 1.0e-3)) {
    return false;
  }
  nominal_joint_position_ = initial_input.joint_position;
  nominal_joint_velocity_ = initial_input.joint_velocity;
  nominal_joint_acceleration_.setZero();
  nullspace_reference_ = initial_input.joint_position;
  real_nullspace_torque_.setZero();
  nominal_nullspace_torque_.setZero();
  nominal_nullspace_stiffness_torque_.setZero();
  nominal_nullspace_damping_matrix_.setZero();
  real_nullspace_task_leakage_.setZero();
  nominal_nullspace_task_leakage_.setZero();
  tracking_error_integral_.setZero();
  alpha_raw_ = alpha_ = alpha_previous_ = alpha_dot_ = 0.0;
  tank_energy_ = parameters_.tank_initial_energy;
  tank_state_ = std::sqrt(2.0 * tank_energy_);
  tank_power_ = 0.0;
  initialized_ = updateNominalModel(initial_input);
  return initialized_;
}

bool BidirectionalEnergyFlowControl::setTrackingGains(
    const Vector6d& velocity_gain, const Vector6d& position_gain,
    const Vector6d& integral_gain) {
  if (!velocity_gain.allFinite() || !position_gain.allFinite() ||
      !integral_gain.allFinite() ||
      (velocity_gain.array() < 0.0).any() ||
      (position_gain.array() < 0.0).any() ||
      (integral_gain.array() < 0.0).any()) {
    return false;
  }
  parameters_.tracking_velocity_gain.setZero();
  parameters_.tracking_position_gain.setZero();
  parameters_.tracking_integral_gain.setZero();
  parameters_.tracking_velocity_gain.diagonal() = velocity_gain;
  parameters_.tracking_position_gain.diagonal() = position_gain;
  parameters_.tracking_integral_gain.diagonal() = integral_gain;
  return true;
}

void BidirectionalEnergyFlowControl::resetTrackingIntegral() {
  tracking_error_integral_.setZero();
}

ControlOutput BidirectionalEnergyFlowControl::computeControl(
    const ControlInput& input, const ControlTarget& target, double period) {
  ControlOutput invalid;
  if (!initialized_ || !validateInput(input, target, period) ||
      !updateNominalModel(input)) {
    return invalid;
  }

  // Complete paper data flow. Hardware safety limiting is intentionally left
  // to the ROS/Franka business layer.
  external_joint_torque_.noalias() =
      input.real_model.jacobian.transpose() * input.external_wrench;
  computeTaskSpaceErrors(input, target);
  computeCartesianTrackingErrors(input, period);
  computeNominalControlTorque();
  computeCompensationTorque(input);
  computeStorageFunctions(input);
  computeEnergyFlowIndicators(input);
  updateModulationAndTank(input, period);
  computeAuxiliaryTorque(input);
  computeBidirectionalTorque();
  if (!computeDynamicallyConsistentNullspaceControl(input)) {
    return invalid;
  }
  if (!computeNominalAcceleration(input, period)) {
    return invalid;
  }
  ControlOutput output = computeTotalMotorTorque();
  if (!output.valid) {
    return output;
  }
  integrateNominalRobot(period);

  diagnostics_.actual_position =
      input.real_model.end_effector_transform.translation();
  diagnostics_.actual_linear_velocity =
      input.real_model.end_effector_velocity.head<3>();
  diagnostics_.nominal_position =
      nominal_model_.end_effector_transform.translation();
  diagnostics_.nominal_linear_velocity =
      nominal_model_.end_effector_velocity.head<3>();
  diagnostics_.nominal_joint_position = nominal_joint_position_;
  diagnostics_.nominal_joint_velocity = nominal_joint_velocity_;
  diagnostics_.nominal_joint_acceleration = nominal_joint_acceleration_;
  diagnostics_.external_joint_torque = external_joint_torque_;
  diagnostics_.nominal_control_torque = nominal_control_torque_;
  diagnostics_.compensation_torque = compensation_torque_;
  diagnostics_.auxiliary_torque = auxiliary_torque_;
  diagnostics_.bidirectional_torque = bidirectional_torque_;
  diagnostics_.nominal_bidirectional_torque_applied = nominal_bidirectional_torque_applied_;
  diagnostics_.cartesian_tracking_error = tracking_error_;
  diagnostics_.cartesian_tracking_velocity_error = tracking_velocity_error_;
  diagnostics_.cartesian_tracking_integral = tracking_error_integral_;
  diagnostics_.cartesian_compensation_wrench = compensation_wrench_;
  diagnostics_.nullspace_torque = real_nullspace_torque_;
  diagnostics_.nominal_nullspace_torque = nominal_nullspace_torque_;
  diagnostics_.nullspace_task_leakage = real_nullspace_task_leakage_;
  diagnostics_.nominal_nullspace_task_leakage =
      nominal_nullspace_task_leakage_;
  diagnostics_.real_task_error = real_task_error_;
  diagnostics_.nominal_task_error = nominal_task_error_;
  diagnostics_.alpha_raw = alpha_raw_;
  diagnostics_.alpha = alpha_;
  diagnostics_.alpha_dot = alpha_dot_;
  diagnostics_.nominal_storage = nominal_storage_;
  diagnostics_.estimated_real_storage = estimated_real_storage_;
  diagnostics_.tank_energy = tank_energy_;
  diagnostics_.tank_power = tank_power_;
  diagnostics_.external_error_power = external_error_power_;
  diagnostics_.compensation_error_power = compensation_error_power_;
  return output;
}

bool BidirectionalEnergyFlowControl::validateInput(
    const ControlInput& input, const ControlTarget& target,
    double period) const {
  return period > 0.0 && period <= kMaximumPeriod &&
         input.joint_position.allFinite() && input.joint_velocity.allFinite() &&
         input.previous_desired_torque.allFinite() &&
         input.external_wrench.allFinite() && input.real_model.mass.allFinite() &&
         input.real_model.coriolis.allFinite() &&
         input.real_model.jacobian.allFinite() &&
         input.real_model.end_effector_transform.matrix().allFinite() &&
         input.real_model.end_effector_velocity.allFinite() &&
         target.position.allFinite() && target.orientation.coeffs().allFinite() &&
         target.orientation.norm() > kNumericalEpsilon &&
         target.velocity.allFinite() && target.acceleration.allFinite();
}

bool BidirectionalEnergyFlowControl::updateNominalModel(
    const ControlInput& input) {
  if (!model_provider_->compute(nominal_joint_position_,
                                nominal_joint_velocity_,
                                input.model_configuration, &nominal_model_)) {
    return false;
  }
  nominal_model_.mass *= parameters_.inertia_scale;
  nominal_model_.coriolis *= parameters_.inertia_scale;
  return nominal_model_.mass.allFinite() && nominal_model_.coriolis.allFinite();
}

void BidirectionalEnergyFlowControl::computeTaskSpaceErrors(
    const ControlInput& input, const ControlTarget& target) {
  real_task_error_ =
      computePoseError(target, input.real_model.end_effector_transform);
  nominal_task_error_ =
      computePoseError(target, nominal_model_.end_effector_transform);
}

void BidirectionalEnergyFlowControl::computeCartesianTrackingErrors(
    const ControlInput& input, double period) {
  tracking_error_.head<3>() = nominal_model_.end_effector_transform.translation() -
                              input.real_model.end_effector_transform.translation();
  const Eigen::Matrix3d relative = nominal_model_.end_effector_transform.linear() *
                                   input.real_model.end_effector_transform.linear().transpose();
  tracking_error_.tail<3>() = 0.5 * Eigen::Vector3d(
      relative(2, 1) - relative(1, 2), relative(0, 2) - relative(2, 0),
      relative(1, 0) - relative(0, 1));
  tracking_velocity_error_ = nominal_model_.end_effector_velocity -
                             input.real_model.end_effector_velocity;
  tracking_error_integral_.noalias() += tracking_error_ * period;
  for (std::size_t i = 0; i < 6; ++i) {
    const double limit = std::abs(parameters_.tracking_integral_limit[i]);
    tracking_error_integral_[i] =
        clamp(tracking_error_integral_[i], -limit, limit);
  }
}

void BidirectionalEnergyFlowControl::computeNominalControlTorque() {
  // Paper (5): tau_v = J_n^T (K * epsilon_dn - D * p_dot_n).
  // p_des is the equilibrium pose of the virtual spring.  The damper is
  // connected to the inertial frame, so it acts on the absolute nominal
  // end-effector velocity rather than on a target-velocity tracking error.
  const Vector6d wrench =
      parameters_.task_stiffness * nominal_task_error_ -
      parameters_.task_damping * nominal_model_.end_effector_velocity;
  nominal_control_torque_.noalias() = nominal_model_.jacobian.transpose() * wrench;
}

void BidirectionalEnergyFlowControl::computeCompensationTorque(const ControlInput& input) {
  compensation_wrench_.noalias() =
      parameters_.tracking_velocity_gain * tracking_velocity_error_ +
      parameters_.tracking_position_gain * tracking_error_ +
      parameters_.tracking_integral_gain * tracking_error_integral_;
  compensation_torque_.noalias() = input.real_model.jacobian.transpose() * compensation_wrench_;
}

void BidirectionalEnergyFlowControl::computeStorageFunctions(
    const ControlInput& input) {
  nominal_storage_ =
      0.5 * nominal_joint_velocity_.dot(nominal_model_.mass * nominal_joint_velocity_) +
      0.5 * nominal_task_error_.dot(parameters_.task_stiffness * nominal_task_error_);
  estimated_real_storage_ =
      0.5 * parameters_.inertia_scale *
          input.joint_velocity.dot(input.real_model.mass * input.joint_velocity) +
      0.5 * real_task_error_.dot(parameters_.task_stiffness * real_task_error_);
}

void BidirectionalEnergyFlowControl::computeEnergyFlowIndicators(const ControlInput& input) {
  external_error_power_ = tracking_velocity_error_.dot(input.external_wrench);
  compensation_error_power_ =
      parameters_.inertia_scale * tracking_velocity_error_.dot(compensation_wrench_);
  unopposed_generation_power_ =
      (compensation_error_power_ <= 0.0 && external_error_power_ > 0.0)
          ? external_error_power_
          : 0.0;
}

void BidirectionalEnergyFlowControl::updateModulationAndTank(
    const ControlInput& input, double period) {
  const bool tank_at_lower_bound =
      tank_energy_ <= parameters_.tank_lower_bound;

  // Ignore the small positive power caused by free-space sensor and velocity
  // noise. Subtracting the threshold avoids introducing a step at the edge of
  // the deadband.
  const double external_power_threshold =
      parameters_.filter_external_power
          ? parameters_.external_power_deadband
          : 0.0;
  const double effective_external_power =
      std::max(0.0, external_error_power_ - external_power_threshold);

  if (parameters_.force_alpha_enabled) {
    alpha_raw_ = parameters_.forced_alpha;
  } else if (tank_at_lower_bound) {
    alpha_raw_ = 1.0;
  } else if (effective_external_power <= 0.0 ||
             compensation_error_power_ <= kNumericalEpsilon) {
    alpha_raw_ = 0.0;
  } else {
    alpha_raw_ =
        clamp(effective_external_power / compensation_error_power_, 0.0, 1.0);
  }

  // The lower tank bound is a safety condition and must take effect in the
  // current control cycle instead of being delayed by the alpha low-pass.
  if (parameters_.force_alpha_enabled) {
    alpha_ = parameters_.forced_alpha;
  } else if (tank_at_lower_bound) {
    alpha_ = 1.0;
  } else if (parameters_.filter_alpha) {
    const double coefficient =
        1.0 - std::exp(-kTwoPi * parameters_.alpha_filter_cutoff * period);
    alpha_ += coefficient * (alpha_raw_ - alpha_);
  } else {
    alpha_ = alpha_raw_;
  }
  alpha_ = clamp(alpha_, 0.0, 1.0);
  alpha_dot_ = (alpha_ - alpha_previous_) / period;

  const double nominal_dissipation =
      nominal_model_.end_effector_velocity.dot(
          parameters_.task_damping * nominal_model_.end_effector_velocity);
  const double real_dissipation = input.real_model.end_effector_velocity.dot(
      parameters_.task_damping * input.real_model.end_effector_velocity);
  tank_power_ =
      (1.0 - alpha_) * nominal_dissipation + alpha_ * real_dissipation -
      alpha_dot_ * (estimated_real_storage_ - nominal_storage_) -
      (1.0 - alpha_) * unopposed_generation_power_;

  if ((tank_energy_ < parameters_.tank_upper_bound || tank_power_ < 0.0) &&
      tank_state_ > kNumericalEpsilon) {
    tank_state_ += (tank_power_ / tank_state_) * period;
    tank_state_ = std::max(0.0, tank_state_);
  }
  tank_energy_ = clamp(0.5 * tank_state_ * tank_state_, 0.0,
                       parameters_.tank_upper_bound);
  tank_state_ = std::sqrt(2.0 * tank_energy_);
  alpha_previous_ = alpha_;
}

void BidirectionalEnergyFlowControl::computeAuxiliaryTorque(
    const ControlInput& input) {
  const double inverse_lambda = 1.0 / parameters_.inertia_scale;
  // Paper (14): K * epsilon_dr - D * p_dot.  As in the nominal controller,
  // damping is absolute end-effector velocity feedback, not velocity-error
  // feedback with respect to p_dot_des.
  const Vector6d wrench =
      parameters_.task_stiffness * real_task_error_ -
      parameters_.task_damping * input.real_model.end_effector_velocity;
  // Franka's torque interface already compensates gravity; do not duplicate
  // the explicit g(q) term in paper equation (14).
  auxiliary_torque_.noalias() =
      (inverse_lambda - 1.0) * external_joint_torque_ +
      inverse_lambda * input.real_model.jacobian.transpose() * wrench;
}

void BidirectionalEnergyFlowControl::computeBidirectionalTorque() {
  bidirectional_torque_ = parameters_.inertia_scale * alpha_ *
      nominal_model_.jacobian.transpose() * compensation_wrench_;
}

bool BidirectionalEnergyFlowControl::computeTaskLeakage(
    const RobotModelState& model, const Vector7d& torque,
    Vector6d* task_leakage) {
  if (task_leakage == nullptr) {
    return false;
  }
  const Eigen::LDLT<Matrix7d> mass_decomposition(model.mass);
  if (mass_decomposition.info() != Eigen::Success) {
    return false;
  }
  const Vector7d acceleration = mass_decomposition.solve(torque);
  if (mass_decomposition.info() != Eigen::Success ||
      !acceleration.allFinite()) {
    return false;
  }
  task_leakage->noalias() = model.jacobian * acceleration;
  return task_leakage->allFinite();
}

bool BidirectionalEnergyFlowControl::
    computeDynamicallyConsistentNullspaceTerms(
        const RobotModelState& model, const Vector7d& joint_position,
        const Vector7d& joint_velocity, Vector7d* stiffness_torque,
        Matrix7d* damping_matrix, Vector7d* total_torque,
        Vector6d* task_leakage) const {
  if (stiffness_torque == nullptr || damping_matrix == nullptr ||
      total_torque == nullptr || task_leakage == nullptr) {
    return false;
  }

  // Dynamically consistent generalized inverse and projectors:
  //   J_bar = M^-1 J^T (J M^-1 J^T + mu^2 I)^-1
  //   N_v   = I - J_bar J
  //   N_tau = N_v^T
  // Therefore J M^-1 N_tau = 0 for mu = 0 and a full-rank task.
  // A small mu is retained for bounded behavior near singularities; the
  // resulting task leakage is published explicitly for supervision.
  const Eigen::LDLT<Matrix7d> mass_decomposition(model.mass);
  if (mass_decomposition.info() != Eigen::Success) {
    return false;
  }
  const Matrix76d mass_inverse_jacobian_transpose =
      mass_decomposition.solve(model.jacobian.transpose());
  if (mass_decomposition.info() != Eigen::Success ||
      !mass_inverse_jacobian_transpose.allFinite()) {
    return false;
  }

  Matrix6d operational_inverse =
      model.jacobian * mass_inverse_jacobian_transpose;
  const double damping_squared =
      parameters_.nullspace_projection_damping *
      parameters_.nullspace_projection_damping;
  operational_inverse.diagonal().array() += damping_squared;
  const Eigen::LDLT<Matrix6d> operational_decomposition(operational_inverse);
  if (operational_decomposition.info() != Eigen::Success) {
    return false;
  }

  const Matrix6d operational_inertia =
      operational_decomposition.solve(Matrix6d::Identity());
  if (operational_decomposition.info() != Eigen::Success ||
      !operational_inertia.allFinite()) {
    return false;
  }
  const Matrix76d dynamically_consistent_inverse =
      mass_inverse_jacobian_transpose * operational_inertia;
  const Matrix7d velocity_nullspace =
      Matrix7d::Identity() - dynamically_consistent_inverse * model.jacobian;
  const Matrix7d torque_nullspace = velocity_nullspace.transpose();

  stiffness_torque->noalias() =
      torque_nullspace * parameters_.nullspace_stiffness *
      (nullspace_reference_ - joint_position);
  // N_v^T D N_v is symmetric positive semidefinite for D >= 0, so the
  // null-space damping cannot inject power through the ideal model.
  damping_matrix->noalias() =
      torque_nullspace * parameters_.nullspace_damping * velocity_nullspace;
  total_torque->noalias() =
      *stiffness_torque - *damping_matrix * joint_velocity;
  return stiffness_torque->allFinite() && damping_matrix->allFinite() &&
         total_torque->allFinite() &&
         computeTaskLeakage(model, *total_torque, task_leakage);
}

bool BidirectionalEnergyFlowControl::
    computeDynamicallyConsistentNullspaceControl(
        const ControlInput& input) {
  Vector7d real_stiffness_torque = Vector7d::Zero();
  Matrix7d real_damping_matrix = Matrix7d::Zero();
  if (!computeDynamicallyConsistentNullspaceTerms(
          input.real_model, input.joint_position, input.joint_velocity,
          &real_stiffness_torque, &real_damping_matrix,
          &real_nullspace_torque_, &real_nullspace_task_leakage_)) {
    return false;
  }
  return computeDynamicallyConsistentNullspaceTerms(
      nominal_model_, nominal_joint_position_, nominal_joint_velocity_,
      &nominal_nullspace_stiffness_torque_,
      &nominal_nullspace_damping_matrix_, &nominal_nullspace_torque_,
      &nominal_nullspace_task_leakage_);
}

bool BidirectionalEnergyFlowControl::computeNominalAcceleration(
    const ControlInput& input, double period) {
  // Treat Cartesian damping implicitly while keeping the remaining terms
  // explicit over this control period:
  //
  //   (M + h J^T D J + h B_ns) dq_{k+1}
  //       = M dq_k + h [J^T(F_ext + K e) - tau_b - C + tau_ns,K].
  //
  // The previous explicit update contains the factor
  // I - h M^-1 J^T D J.  With a large task damping that factor can leave the
  // unit circle and make the simulated nominal robot diverge even though the
  // corresponding continuous-time damper is passive.
  const Matrix7d joint_damping =
      nominal_model_.jacobian.transpose() * parameters_.task_damping *
      nominal_model_.jacobian;
  const Matrix7d implicit_tracking = parameters_.inertia_scale * alpha_ *
      nominal_model_.jacobian.transpose() * parameters_.tracking_velocity_gain * nominal_model_.jacobian;
  const Matrix7d implicit_matrix =
      nominal_model_.mass +
      period * (joint_damping + nominal_nullspace_damping_matrix_ + implicit_tracking);
  const Vector7d explicit_torque =
      nominal_model_.jacobian.transpose() *
          (input.external_wrench +
           parameters_.task_stiffness * nominal_task_error_) -
      bidirectional_torque_ - nominal_model_.coriolis +
      nominal_nullspace_stiffness_torque_;
  const Vector7d right_hand_side =
      nominal_model_.mass * nominal_joint_velocity_ +
      period * (explicit_torque + implicit_tracking * nominal_joint_velocity_);

  const Eigen::LDLT<Matrix7d> decomposition(implicit_matrix);
  if (decomposition.info() != Eigen::Success) {
    return false;
  }
  const Vector7d next_velocity = decomposition.solve(right_hand_side);
  if (decomposition.info() != Eigen::Success || !next_velocity.allFinite()) {
    return false;
  }
  nominal_joint_acceleration_ =
      (next_velocity - nominal_joint_velocity_) / period;
  nominal_bidirectional_torque_applied_ = bidirectional_torque_ +
      implicit_tracking * (next_velocity - nominal_joint_velocity_);
  nominal_nullspace_torque_.noalias() =
      nominal_nullspace_stiffness_torque_ -
      nominal_nullspace_damping_matrix_ * next_velocity;
  return nominal_joint_acceleration_.allFinite() && nominal_bidirectional_torque_applied_.allFinite() &&
         nominal_nullspace_torque_.allFinite() &&
         computeTaskLeakage(nominal_model_, nominal_nullspace_torque_,
                            &nominal_nullspace_task_leakage_);
}

void BidirectionalEnergyFlowControl::integrateNominalRobot(double period) {
  nominal_joint_velocity_.noalias() += nominal_joint_acceleration_ * period;
  nominal_joint_position_.noalias() += nominal_joint_velocity_ * period;
}

ControlOutput BidirectionalEnergyFlowControl::computeTotalMotorTorque() const {
  ControlOutput output;
  output.total_joint_torque =
      auxiliary_torque_ + (1.0 - alpha_) * compensation_torque_ +
      real_nullspace_torque_;
  output.valid = output.total_joint_torque.allFinite();
  return output;
}

Vector6d BidirectionalEnergyFlowControl::computePoseError(
    const ControlTarget& target, const Eigen::Affine3d& actual_transform) {
  Vector6d error;
  error.head<3>() = target.position - actual_transform.translation();
  Eigen::Quaterniond desired = target.orientation.normalized();
  const Eigen::Quaterniond actual(actual_transform.linear());
  if (actual.coeffs().dot(desired.coeffs()) < 0.0) {
    desired.coeffs() *= -1.0;
  }
  const Eigen::Quaterniond difference = actual.inverse() * desired;
  error.tail<3>() = 2.0 * actual_transform.linear() * difference.vec();
  return error;
}

double BidirectionalEnergyFlowControl::clamp(double value, double lower,
                                             double upper) {
  return std::max(lower, std::min(value, upper));
}

}  // namespace variable_stiffness_controllers
