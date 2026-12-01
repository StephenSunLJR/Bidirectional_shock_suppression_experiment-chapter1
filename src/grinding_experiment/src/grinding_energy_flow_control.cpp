#include "grinding_energy_flow_control.h"

#include <algorithm>
#include <cmath>
#include <exception>

#include <Eigen/Cholesky>

namespace grinding_experiment {
namespace {

constexpr double kMaximumPeriod = 0.1;

template <typename... Values>
bool finite(Values... values) {
  return (... && std::isfinite(values));
}

template <typename Matrix>
bool nonnegativeDiagonal(const Matrix& matrix) {
  return matrix.allFinite() && matrix.isDiagonal(0.0) &&
         (matrix.diagonal().array() >= 0.0).all();
}

bool validParameters(const GrindingEnergyFlowParameters& p) {
  return finite(p.nullspace_projection_damping,
                p.nullspace_projection_damping * p.nullspace_projection_damping,
                p.tank_initial_energy, p.tank_lower_bound, p.tank_upper_bound,
                p.damping_recovery_ratio, p.rho_min, p.maximum_real_energy,
                p.compensation_energy_budget, p.spring_power_limit,
                p.motion_power_limit, p.beta_max, p.nominal_orientation_stiffness,
                p.nominal_orientation_damping, p.real_orientation_stiffness,
                p.real_orientation_damping, p.alpha_power_a_min, p.alpha_power_b_min) &&
         p.alpha_power_a_min >= 0.0 && p.alpha_power_b_min >= 0.0 &&
         p.nominal_orientation_stiffness >= 0.0 && p.nominal_orientation_damping >= 0.0 &&
         p.real_orientation_stiffness >= 0.0 && p.real_orientation_damping >= 0.0 &&
         p.nullspace_projection_damping > 0.0 &&
         p.nullspace_projection_damping * p.nullspace_projection_damping > 0.0 &&
         0.0 < p.tank_lower_bound && p.tank_lower_bound < p.tank_upper_bound &&
         p.tank_initial_energy >= p.tank_lower_bound &&
         p.tank_initial_energy <= p.tank_upper_bound &&
         p.damping_recovery_ratio >= 0.0 && p.damping_recovery_ratio <= 1.0 &&
         p.rho_min > 0.0 && p.rho_min <= 1.0 &&
         p.maximum_real_energy > 0.0 && p.compensation_energy_budget >= 0.0 &&
         p.spring_power_limit >= 0.0 && p.motion_power_limit >= 0.0 &&
         p.beta_max >= 1.0 &&
         nonnegativeDiagonal(p.task_stiffness) &&
         nonnegativeDiagonal(p.task_damping) &&
         nonnegativeDiagonal(p.tracking_velocity_gain) &&
         nonnegativeDiagonal(p.tracking_position_gain) &&
         nonnegativeDiagonal(p.tracking_integral_gain) &&
         nonnegativeDiagonal(p.cartesian_tracking_velocity_gain) &&
         nonnegativeDiagonal(p.cartesian_tracking_position_gain) &&
         nonnegativeDiagonal(p.cartesian_tracking_integral_gain) &&
         p.cartesian_tracking_integral_limit.allFinite() &&
         (p.cartesian_tracking_integral_limit.array() >= 0.0).all() &&
         p.tracking_integral_limit.allFinite() &&
         (p.tracking_integral_limit.array() >= 0.0).all() &&
         nonnegativeDiagonal(p.nullspace_stiffness) &&
         nonnegativeDiagonal(p.nullspace_damping);
}

template <std::size_t Size>
bool finiteArray(const std::array<double, Size>& values) {
  return std::all_of(values.begin(), values.end(),
                     [](double value) { return std::isfinite(value); });
}

bool validInput(const ControlInput& input, const ControlTarget& target) {
  const auto& c = input.model_configuration;
  return input.joint_position.allFinite() && input.joint_velocity.allFinite() &&
         input.external_force.allFinite() && input.external_moment.allFinite() && target.position.allFinite() &&
         target.velocity.allFinite() && target.acceleration.allFinite() &&
         std::isfinite(c.total_mass) && c.total_mass >= 0.0 &&
         finiteArray(c.total_inertia) && finiteArray(c.flange_to_com) &&
         finiteArray(c.flange_to_end_effector) &&
         finiteArray(c.end_effector_to_stiffness);
}

bool validModel(const RobotModelState& model) {
  if (!model.mass.allFinite() ||
      !model.mass.isApprox(model.mass.transpose(), 1.0e-10) ||
      !model.coriolis.allFinite() || !model.linear_jacobian.allFinite() ||
      !model.angular_jacobian.allFinite() || !model.angular_velocity.allFinite() ||
      !model.end_effector_transform.matrix().allFinite() ||
      !model.linear_velocity.allFinite()) {
    return false;
  }
  const Eigen::LLT<Matrix7d> decomposition(model.mass);
  return decomposition.info() == Eigen::Success;
}

bool nominalModel(const RobotModelProvider& provider,
                  const NominalRobotState& state,
                  const ModelConfiguration& configuration,
                  RobotModelState* model) {
  try {
    return provider.compute(state.joint_position, state.joint_velocity,
                            configuration, model) && validModel(*model);
  } catch (const std::exception&) {
    return false;
  }
}

ControlOutput invalid(AlgorithmStatus status) {
  ControlOutput result;
  result.status = status;
  return result;
}

// This tolerance affects diagnostic flags only, not controller switching.
bool withinLimit(double value, double limit) {
  const double tolerance = 64.0 * std::numeric_limits<double>::epsilon() *
                           std::max({1.0, std::abs(value), std::abs(limit)});
  return value <= limit || value - limit <= tolerance;
}

struct NullspaceTerms {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Vector7d stiffness{Vector7d::Zero()};
  Matrix7d damping{Matrix7d::Zero()};
  Vector7d torque{Vector7d::Zero()};
  Vector3d leakage{Vector3d::Zero()};
};

// U=k/2*tr(I-R_d R^T), e=vee(R_d R^T-(R_d R^T)^T)/2.
// The potential is smooth on SO(3); as usual this law has an equilibrium at pi.
Vector3d orientationError(const Matrix3d& desired, const Matrix3d& current) {
  const Matrix3d relative = desired * current.transpose();
  return 0.5 * Vector3d(relative(2, 1) - relative(1, 2),
                       relative(0, 2) - relative(2, 0),
                       relative(1, 0) - relative(0, 1));
}

double orientationPotential(double stiffness, const Matrix3d& desired, const Matrix3d& current) {
  return 0.5 * stiffness * (3.0 - (desired * current.transpose()).trace());
}

bool nullspaceTerms(const RobotModelState& model, const Vector7d& q,
                    const Vector7d& dq, const Vector7d& reference,
                    const GrindingEnergyFlowParameters& p,
                    NullspaceTerms* terms) {
  const Eigen::LLT<Matrix7d> mass(model.mass);
  Matrix67d task_jacobian;
  task_jacobian.topRows<3>() = model.linear_jacobian;
  task_jacobian.bottomRows<3>() = (p.cartesian_tracking_enabled || p.nominal_orientation_stiffness > 0 ||
                                  p.nominal_orientation_damping > 0 || p.real_orientation_stiffness > 0 ||
                                  p.real_orientation_damping > 0)
      ? model.angular_jacobian : Matrix37d::Zero().eval();
  const Eigen::Matrix<double, 7, 6> inverse_mass_jacobian =
      mass.solve(task_jacobian.transpose());
  if (mass.info() != Eigen::Success || !inverse_mass_jacobian.allFinite()) {
    return false;
  }
  Eigen::Matrix<double, 6, 6> operational_inverse = task_jacobian * inverse_mass_jacobian;
  operational_inverse.diagonal().array() +=
      p.nullspace_projection_damping * p.nullspace_projection_damping;
  if (!operational_inverse.allFinite()) {
    return false;
  }
  const Eigen::LLT<Eigen::Matrix<double, 6, 6>> operational(operational_inverse);
  if (operational.info() != Eigen::Success) {
    return false;
  }
  const Eigen::Matrix<double, 6, 6> operational_mass =
      operational.solve(Eigen::Matrix<double, 6, 6>::Identity());
  if (operational.info() != Eigen::Success || !operational_mass.allFinite()) {
    return false;
  }
  const Matrix7d velocity_projector =
      Matrix7d::Identity() -
      inverse_mass_jacobian * operational_mass * task_jacobian;
  terms->stiffness.noalias() =
      velocity_projector.transpose() * p.nullspace_stiffness * (reference - q);
  terms->damping.noalias() =
      velocity_projector.transpose() * p.nullspace_damping * velocity_projector;
  terms->torque.noalias() = terms->stiffness - terms->damping * dq;
  const Vector7d acceleration = mass.solve(terms->torque);
  terms->leakage.noalias() = model.linear_jacobian * acceleration;
  return mass.info() == Eigen::Success && terms->stiffness.allFinite() &&
         terms->damping.allFinite() && terms->torque.allFinite() &&
         acceleration.allFinite() && terms->leakage.allFinite();
}

bool advanceNominal(const RobotModelState& model, const ControlInput& input,
                    const GrindingEnergyFlowParameters& p,
                    const NullspaceTerms& posture, double h,
                    ControlDiagnostics* d, NominalRobotState* next) {
  // Implicit task/posture damping and nominal-side tracking velocity feedback.
  // Position, integral, force, spring and Coriolis terms remain at k.
  const Matrix7d damping =
      d->beta * model.linear_jacobian.transpose() * p.task_damping *
          model.linear_jacobian +
      d->beta * p.nominal_orientation_damping * model.angular_jacobian.transpose() * model.angular_jacobian +
      posture.damping;
  Matrix67d nominal_jacobian;
  nominal_jacobian.topRows<3>() = model.linear_jacobian;
  nominal_jacobian.bottomRows<3>() = model.angular_jacobian;
  const Matrix7d implicit_tracking = p.cartesian_tracking_enabled
      ? (d->alpha * nominal_jacobian.transpose() * p.cartesian_tracking_velocity_gain * nominal_jacobian).eval()
      : (d->alpha * p.tracking_velocity_gain).eval();
  const Matrix7d system = model.mass + h * (damping + implicit_tracking);
  const Vector7d explicit_torque =
      model.linear_jacobian.transpose() *
          (input.external_force + d->gamma * d->rho * p.task_stiffness *
                                      d->p_des_minus_p_n) +
      model.angular_jacobian.transpose() *
          (((p.cartesian_tracking_enabled || p.nominal_orientation_stiffness > 0 ||
             p.nominal_orientation_damping > 0 || p.real_orientation_stiffness > 0 ||
             p.real_orientation_damping > 0) ? input.external_moment : Vector3d::Zero().eval()) +
           d->gamma * d->rho * p.nominal_orientation_stiffness * d->nominal_orientation_error) -
      d->bidirectional_torque - model.coriolis + posture.stiffness;
  // The explicit torque includes the k-velocity feedback. Adding this term
  // replaces its nominal-side velocity with dq_n,k+1, including Jn mapping.
  const Vector7d rhs = model.mass * d->nominal_dq +
      h * (explicit_torque + implicit_tracking * d->nominal_dq);
  if (!system.allFinite() || !rhs.allFinite()) {
    return false;
  }
  const Eigen::LLT<Matrix7d> solve(system);
  if (solve.info() != Eigen::Success) {
    return false;
  }
  next->joint_velocity = solve.solve(rhs);
  d->nominal_bidirectional_torque_applied = d->bidirectional_torque +
      implicit_tracking * (next->joint_velocity - d->nominal_dq);
  next->joint_position = d->nominal_q + h * next->joint_velocity;
  d->nominal_ddq = (next->joint_velocity - d->nominal_dq) / h;
  d->nominal_q_next = next->joint_position;
  d->nominal_dq_next = next->joint_velocity;
  return solve.info() == Eigen::Success && d->nominal_bidirectional_torque_applied.allFinite() && next->joint_position.allFinite() &&
         next->joint_velocity.allFinite() && d->nominal_ddq.allFinite();
}

}  // namespace

bool GrindingEnergyFlowControl::configure(
    const GrindingEnergyFlowParameters& parameters,
    const RobotModelProvider* model_provider) {
  configured_ = initialized_ = false;
  if (model_provider == nullptr || !validParameters(parameters)) {
    return false;
  }
  parameters_ = parameters;
  model_provider_ = model_provider;
  state_ = ControlState{};
  diagnostics_ = ControlDiagnostics{};
  configured_ = true;
  return true;
}

bool GrindingEnergyFlowControl::initialize(
    const ControlInput& input, const ControlTarget& target) {
  initialized_ = false;
  if (!configured_ || !validInput(input, target) || !validModel(input.real_model)) {
    return false;
  }
  ControlState candidate;
  candidate.nominal.joint_position = input.joint_position;
  candidate.nominal.joint_velocity = input.joint_velocity;
  candidate.nullspace_reference = input.joint_position;
  candidate.orientation_reference = input.real_model.end_effector_transform.linear();
  candidate.tank_energy = parameters_.tank_initial_energy;
  RobotModelState nominal;
  if (!nominalModel(*model_provider_, candidate.nominal,
                    input.model_configuration, &nominal)) {
    return false;
  }
  state_ = candidate;
  diagnostics_ = ControlDiagnostics{};
  initialized_ = true;
  return true;
}

bool GrindingEnergyFlowControl::setTrackingGains(
    const Vector7d& velocity_gain, const Vector7d& position_gain,
    const Vector7d& integral_gain) {
  return setControlGains(velocity_gain, position_gain, integral_gain,
      parameters_.task_stiffness.diagonal(), parameters_.task_damping.diagonal());
}

bool GrindingEnergyFlowControl::setControlGains(
    const Vector7d& velocity_gain, const Vector7d& position_gain,
    const Vector7d& integral_gain, const Vector3d& task_stiffness,
    const Vector3d& task_damping) {
  if (!configured_ || !velocity_gain.allFinite() || !position_gain.allFinite() ||
      !integral_gain.allFinite() || !task_stiffness.allFinite() ||
      !task_damping.allFinite() || (velocity_gain.array() < 0.0).any() ||
      (position_gain.array() < 0.0).any() || (integral_gain.array() < 0.0).any() ||
      (task_stiffness.array() < 0.0).any() || (task_damping.array() < 0.0).any()) {
    return false;
  }
  parameters_.tracking_velocity_gain = velocity_gain.asDiagonal();
  parameters_.tracking_position_gain = position_gain.asDiagonal();
  parameters_.tracking_integral_gain = integral_gain.asDiagonal();
  parameters_.task_stiffness = task_stiffness.asDiagonal();
  parameters_.task_damping = task_damping.asDiagonal();
  return true;
}

void GrindingEnergyFlowControl::resetTrackingIntegral() {
  state_.tracking_error_integral.setZero();
  state_.cartesian_tracking_integral.setZero();
}

ControlOutput GrindingEnergyFlowControl::computeControl(
    const ControlInput& input, const ControlTarget& target, double h) {
  if (!initialized_) {
    return invalid(AlgorithmStatus::kNotInitialized);
  }
  if (!std::isfinite(h) || h <= 0.0 || h > kMaximumPeriod ||
      !validInput(input, target)) {
    return invalid(AlgorithmStatus::kInvalidInput);
  }
  RobotModelState nominal;
  if (!validModel(input.real_model) ||
      !nominalModel(*model_provider_, state_.nominal,
                    input.model_configuration, &nominal)) {
    return invalid(AlgorithmStatus::kInvalidModel);
  }

  const auto& p = parameters_;
  ControlState next = state_;
  ControlDiagnostics d;
  d.p = input.real_model.end_effector_transform.translation();
  d.dp = input.real_model.linear_velocity;
  d.p_n = nominal.end_effector_transform.translation();
  d.dp_n = nominal.linear_velocity;
  d.p_des = target.position;
  d.dp_des = target.velocity;
  d.ddp_des = target.acceleration;
  d.p_des_minus_p_n = d.p_des - d.p_n;
  d.p_des_minus_p = d.p_des - d.p;
  d.p_n_minus_p = d.p_n - d.p;
  d.external_force = input.external_force;
  d.external_moment = input.external_moment;
  d.orientation_error = orientationError(state_.orientation_reference,
                                           input.real_model.end_effector_transform.linear());
  d.nominal_orientation_error = orientationError(state_.orientation_reference,
                                                   nominal.end_effector_transform.linear());
  d.angular_velocity = input.real_model.angular_velocity;
  d.nominal_angular_velocity = nominal.angular_velocity;
  d.q = input.joint_position;
  d.dq = input.joint_velocity;
  d.nominal_q = state_.nominal.joint_position;
  d.nominal_dq = state_.nominal.joint_velocity;
  d.tracking_error = d.nominal_q - d.q;
  d.tracking_velocity_error = d.nominal_dq - d.dq;
  if (!p.cartesian_tracking_enabled) next.tracking_error_integral += h * d.tracking_error;
  if (!d.p_des_minus_p_n.allFinite() || !d.p_des_minus_p.allFinite() ||
      !d.p_n_minus_p.allFinite() || !d.tracking_error.allFinite() ||
      !d.tracking_velocity_error.allFinite() ||
      !next.tracking_error_integral.allFinite()) {
    return invalid(AlgorithmStatus::kInvalidOutput);
  }
  next.tracking_error_integral = next.tracking_error_integral
      .cwiseMax(-p.tracking_integral_limit).cwiseMin(p.tracking_integral_limit);
  d.tracking_error_integral = next.tracking_error_integral;
  d.tracking_velocity_gain = p.tracking_velocity_gain.diagonal();
  d.tracking_position_gain = p.tracking_position_gain.diagonal();
  d.tracking_integral_gain = p.tracking_integral_gain.diagonal();
  d.cartesian_tracking_enabled = p.cartesian_tracking_enabled;
  d.cartesian_tracking_error.head<3>() = d.p_n_minus_p;
  d.cartesian_tracking_error.tail<3>() = orientationError(
      nominal.end_effector_transform.linear(), input.real_model.end_effector_transform.linear());
  d.cartesian_tracking_velocity_error.head<3>() = d.dp_n - d.dp;
  d.cartesian_tracking_velocity_error.tail<3>() = d.nominal_angular_velocity - d.angular_velocity;
  next.cartesian_tracking_integral += h * d.cartesian_tracking_error;
  if (!next.cartesian_tracking_integral.allFinite() || !d.cartesian_tracking_error.allFinite() ||
      !d.cartesian_tracking_velocity_error.allFinite()) return invalid(AlgorithmStatus::kInvalidOutput);
  next.cartesian_tracking_integral = next.cartesian_tracking_integral
      .cwiseMax(-p.cartesian_tracking_integral_limit).cwiseMin(p.cartesian_tracking_integral_limit);
  d.cartesian_tracking_integral = next.cartesian_tracking_integral;
  d.cartesian_compensation_wrench = p.cartesian_tracking_velocity_gain * d.cartesian_tracking_velocity_error +
      p.cartesian_tracking_position_gain * d.cartesian_tracking_error +
      p.cartesian_tracking_integral_gain * d.cartesian_tracking_integral;
  Matrix67d real_jacobian, nominal_jacobian;
  real_jacobian.topRows<3>() = input.real_model.linear_jacobian;
  real_jacobian.bottomRows<3>() = input.real_model.angular_jacobian;
  nominal_jacobian.topRows<3>() = nominal.linear_jacobian;
  nominal_jacobian.bottomRows<3>() = nominal.angular_jacobian;
  d.compensation_torque = p.cartesian_tracking_enabled
      ? (real_jacobian.transpose() * d.cartesian_compensation_wrench).eval()
      : (p.tracking_velocity_gain * d.tracking_velocity_error +
         p.tracking_position_gain * d.tracking_error +
         p.tracking_integral_gain * d.tracking_error_integral).eval();
  d.external_joint_torque = input.real_model.linear_jacobian.transpose() * input.external_force;
  if (p.cartesian_tracking_enabled || p.nominal_orientation_stiffness > 0 ||
      p.nominal_orientation_damping > 0 || p.real_orientation_stiffness > 0 ||
      p.real_orientation_damping > 0) {
    d.external_joint_torque += input.real_model.angular_jacobian.transpose() * input.external_moment;
  }
  if (!d.compensation_torque.allFinite() || !d.external_joint_torque.allFinite()) {
    return invalid(AlgorithmStatus::kInvalidOutput);
  }

  const Vector3d nominal_spring = p.task_stiffness * d.p_des_minus_p_n;
  const Vector3d real_spring = p.task_stiffness * d.p_des_minus_p;
  const double nominal_kinetic = 0.5 * d.nominal_dq.dot(nominal.mass * d.nominal_dq);
  d.real_kinetic_energy = 0.5 * d.dq.dot(input.real_model.mass * d.dq);
  d.nominal_unscaled_potential = 0.5 * d.p_des_minus_p_n.dot(nominal_spring) +
      orientationPotential(p.nominal_orientation_stiffness, state_.orientation_reference,
                           nominal.end_effector_transform.linear());
  d.real_unscaled_potential = 0.5 * d.p_des_minus_p.dot(real_spring) +
      orientationPotential(p.real_orientation_stiffness, state_.orientation_reference,
                           input.real_model.end_effector_transform.linear());
  const bool orientation_enabled = p.cartesian_tracking_enabled || p.nominal_orientation_stiffness > 0 ||
      p.nominal_orientation_damping > 0 || p.real_orientation_stiffness > 0 || p.real_orientation_damping > 0;
  d.external_error_power_a = (d.dp_n - d.dp).dot(input.external_force) +
      (orientation_enabled ? (d.nominal_angular_velocity - d.angular_velocity).dot(input.external_moment) : 0.0);
  d.compensation_error_power_b = p.cartesian_tracking_enabled
      ? d.cartesian_tracking_velocity_error.dot(d.cartesian_compensation_wrench)
      : d.tracking_velocity_error.dot(d.compensation_torque);
  const double nominal_spring_power = nominal_spring.dot(d.dp_n) +
      p.nominal_orientation_stiffness * d.nominal_orientation_error.dot(d.nominal_angular_velocity);
  const double real_spring_power = real_spring.dot(d.dp) +
      p.real_orientation_stiffness * d.orientation_error.dot(d.angular_velocity);
  if (!finite(nominal_kinetic, d.real_kinetic_energy,
              d.nominal_unscaled_potential, d.real_unscaled_potential,
              d.external_error_power_a, d.compensation_error_power_b,
              nominal_spring_power, real_spring_power)) {
    return invalid(AlgorithmStatus::kInvalidOutput);
  }

  d.alpha_previous = state_.alpha;
  d.rho_previous = state_.rho;
  d.tank_energy_before = state_.tank_energy;
  d.tank_at_lower_bound = state_.tank_energy <= p.tank_lower_bound;
  d.tank_charge_switch = state_.tank_energy < p.tank_upper_bound;
  const double a = d.external_error_power_a;
  const double b = d.compensation_error_power_b;
  if (d.tank_at_lower_bound) {
    d.alpha = 1.0;
  } else if (a <= p.alpha_power_a_min || b <= p.alpha_power_b_min) {
    d.alpha = 0.0;
  } else {
    d.alpha = a >= b ? 1.0 : a / b;
  }

  const double spring_power =
      (1.0 - d.alpha) * nominal_spring_power + d.alpha * real_spring_power;
  d.task_power_preview = state_.rho * spring_power;
  d.real_energy_at_rho_one = d.real_kinetic_energy +
                            d.real_unscaled_potential + p.compensation_energy_budget;
  if (!finite(spring_power, d.task_power_preview, d.real_energy_at_rho_one)) {
    return invalid(AlgorithmStatus::kInvalidOutput);
  }
  // Equivalent to the corrected K_T/P_task equations, without self-reference.
  d.stiffness_recovery_switch =
      !(d.tank_at_lower_bound && d.task_power_preview >= 0.0);
  if (d.stiffness_recovery_switch &&
      d.real_energy_at_rho_one <= p.maximum_real_energy) {
    d.rho = 1.0;
  } else if (!d.stiffness_recovery_switch) {
    d.rho = state_.rho;
  } else {
    if (d.real_unscaled_potential == 0.0) {
      return invalid(AlgorithmStatus::kInvalidRhoCalculation);
    }
    d.rho_energy_candidate =
        (p.maximum_real_energy - p.compensation_energy_budget - d.real_kinetic_energy) /
        d.real_unscaled_potential;
    if (!std::isfinite(d.rho_energy_candidate)) {
      return invalid(AlgorithmStatus::kInvalidRhoCalculation);
    }
    d.rho_energy_candidate_valid = true;
    // Keep the raw energy candidate for diagnostics, but never apply negative
    // stiffness or a value outside the configured admissible interval.
    d.rho = std::clamp(d.rho_energy_candidate, p.rho_min, 1.0);
  }
  d.rho_within_bounds = d.rho >= p.rho_min && d.rho <= 1.0;
  d.task_power_unscaled = d.rho * spring_power;
  if (!std::isfinite(d.task_power_unscaled)) {
    return invalid(AlgorithmStatus::kInvalidOutput);
  }
  d.gamma = d.task_power_unscaled > p.spring_power_limit
                ? p.spring_power_limit / d.task_power_unscaled : 1.0;
  d.task_power = d.task_power_unscaled >= 0.0
                    ? (d.stiffness_recovery_switch ? d.gamma * d.task_power_unscaled : 0.0)
                    : (d.tank_charge_switch ? d.task_power_unscaled : 0.0);

  const double nominal_damping = d.dp_n.dot(p.task_damping * d.dp_n) +
      p.nominal_orientation_damping * d.nominal_angular_velocity.squaredNorm();
  const double real_damping = d.dp.dot(p.task_damping * d.dp) +
      p.real_orientation_damping * d.angular_velocity.squaredNorm();
  const double active_power = d.gamma * d.rho * real_spring_power +
                             (1.0 - d.alpha) * d.dq.dot(d.compensation_torque);
  d.motion_power_at_beta_one = active_power - real_damping;
  if (!finite(nominal_damping, real_damping, active_power, d.motion_power_at_beta_one)) {
    return invalid(AlgorithmStatus::kInvalidOutput);
  }
  if (d.motion_power_at_beta_one > p.motion_power_limit) {
    if (real_damping == 0.0) {
      d.beta_requested = p.beta_max;
      d.beta_saturated = true;  // No task damper can dissipate this power.
    } else {
      d.beta_requested = (active_power - p.motion_power_limit) / real_damping;
      if (!std::isfinite(d.beta_requested)) {
        return invalid(AlgorithmStatus::kInvalidOutput);
      }
      d.beta_saturated = d.beta_requested > p.beta_max;
    }
  }
  d.beta = std::min(d.beta_requested, p.beta_max);
  d.motion_power = active_power - d.beta * real_damping;
  d.motion_power_limit_satisfied = withinLimit(d.motion_power, p.motion_power_limit);

  d.alpha_dot = (d.alpha - state_.alpha) / h;
  d.rho_dot = (d.rho - state_.rho) / h;
  d.nominal_storage = nominal_kinetic + d.rho * d.nominal_unscaled_potential;
  d.real_storage = d.real_kinetic_energy + d.rho * d.real_unscaled_potential;
  d.blended_storage = (1.0 - d.alpha) * d.nominal_storage + d.alpha * d.real_storage;
  d.storage_difference_a = d.real_storage - d.nominal_storage;
  d.alpha_accounting_coefficient =
      (d.real_kinetic_energy + state_.rho * d.real_unscaled_potential) -
      (nominal_kinetic + state_.rho * d.nominal_unscaled_potential);
  d.potential_coefficient_b = (1.0 - d.alpha) * d.nominal_unscaled_potential +
                            d.alpha * d.real_unscaled_potential;
  // Exact finite changes on the frozen state: alpha first, then rho.
  d.alpha_change_energy = d.alpha_accounting_coefficient * (d.alpha - state_.alpha);
  d.rho_change_energy = d.potential_coefficient_b * (d.rho - state_.rho);
  d.alpha_change_power = d.alpha_change_energy / h;
  d.rho_change_power = d.rho_change_energy / h;
  d.damping_power = d.beta * ((1.0 - d.alpha) * nominal_damping + d.alpha * real_damping);
  d.gamma_dissipation_power = (1.0 - d.gamma) * d.task_power_unscaled;
  d.bidirectional_power = (1.0 - d.alpha) * (a - d.alpha * b);
  d.reference_input_power = target.velocity.dot(
      d.rho * ((1.0 - d.alpha) * nominal_spring + d.alpha * real_spring));
  d.real_energy = d.real_storage + p.compensation_energy_budget;
  if (!finite(d.alpha_dot, d.rho_dot, d.nominal_storage, d.real_storage,
              d.blended_storage, d.storage_difference_a, d.alpha_accounting_coefficient,
              d.potential_coefficient_b, d.alpha_change_energy, d.rho_change_energy,
              d.alpha_change_power, d.rho_change_power, d.damping_power,
              d.gamma_dissipation_power, d.bidirectional_power,
              d.reference_input_power, d.real_energy, d.motion_power)) {
    return invalid(AlgorithmStatus::kInvalidOutput);
  }
  d.real_energy_constraint_satisfied = withinLimit(d.real_energy, p.maximum_real_energy);
  d.bidirectional_draw_power = std::max(d.bidirectional_power, 0.0);
  d.alpha_draw_power = std::max(d.alpha_change_power, 0.0);
  d.rho_draw_power = std::max(d.rho_change_power, 0.0);
  // Keep both signs of each accounting term. At the upper bound, recovered
  // power can offset simultaneous draws; any surplus is clipped below.
  d.tank_recovery_power = std::max(-d.bidirectional_power, 0.0) +
                          std::max(-d.alpha_change_power, 0.0) +
                          std::max(-d.rho_change_power, 0.0);
  d.tank_charge_power = (d.tank_charge_switch ? p.damping_recovery_ratio * d.damping_power : 0.0) +
                        d.tank_recovery_power;
  d.tank_draw_power = d.bidirectional_draw_power + d.alpha_draw_power + d.rho_draw_power;
  d.tank_net_power = d.tank_charge_power - d.tank_draw_power;
  d.tank_energy_unclamped = state_.tank_energy + h * d.tank_net_power;
  if (!finite(d.tank_recovery_power, d.tank_charge_power, d.tank_draw_power, d.tank_net_power,
              d.tank_energy_unclamped)) {
    return invalid(AlgorithmStatus::kInvalidOutput);
  }
  d.tank_energy = std::clamp(d.tank_energy_unclamped, 0.0, p.tank_upper_bound);
  d.tank_clamp_energy_correction = d.tank_energy - d.tank_energy_unclamped;
  d.tank_zero_clamped = d.tank_energy_unclamped < 0.0;
  d.tank_upper_clamped = d.tank_energy_unclamped > p.tank_upper_bound;
  d.tank_below_lower_bound = d.tank_energy < p.tank_lower_bound;

  NullspaceTerms real_posture, nominal_posture;
  if (!nullspaceTerms(input.real_model, d.q, d.dq, state_.nullspace_reference,
                      p, &real_posture) ||
      !nullspaceTerms(nominal, d.nominal_q, d.nominal_dq, state_.nullspace_reference,
                      p, &nominal_posture)) {
    return invalid(AlgorithmStatus::kInvalidModel);
  }
  d.nullspace_torque = real_posture.torque;
  d.nominal_nullspace_torque = nominal_posture.torque;
  d.nullspace_task_leakage = real_posture.leakage;
  d.nominal_nullspace_task_leakage = nominal_posture.leakage;
  d.nullspace_power = d.dq.dot(d.nullspace_torque);
  d.nominal_nullspace_power = d.nominal_dq.dot(d.nominal_nullspace_torque);
  d.weighted_nullspace_power = (1.0 - d.alpha) * d.nominal_nullspace_power +
                               d.alpha * d.nullspace_power;
  d.nominal_control_torque = nominal.linear_jacobian.transpose() *
      (d.gamma * d.rho * nominal_spring - d.beta * p.task_damping * d.dp_n) +
      nominal.angular_jacobian.transpose() *
      (d.gamma * d.rho * p.nominal_orientation_stiffness * d.nominal_orientation_error -
       d.beta * p.nominal_orientation_damping * d.nominal_angular_velocity);
  d.orientation_torque = input.real_model.angular_jacobian.transpose() *
      (d.gamma * d.rho * p.real_orientation_stiffness * d.orientation_error -
       d.beta * p.real_orientation_damping * d.angular_velocity);
  d.auxiliary_torque = input.real_model.linear_jacobian.transpose() *
      (d.gamma * d.rho * real_spring - d.beta * p.task_damping * d.dp) + d.orientation_torque;
  d.bidirectional_torque = p.cartesian_tracking_enabled
      ? (d.alpha * nominal_jacobian.transpose() * d.cartesian_compensation_wrench).eval()
      : (d.alpha * d.compensation_torque).eval();
  ControlOutput output;
  output.total_joint_torque = d.auxiliary_torque +
      (1.0 - d.alpha) * d.compensation_torque + d.nullspace_torque;
  if (!finite(d.nullspace_power, d.nominal_nullspace_power, d.weighted_nullspace_power) ||
      !d.nominal_control_torque.allFinite() || !d.auxiliary_torque.allFinite() ||
      !d.bidirectional_torque.allFinite() || !output.total_joint_torque.allFinite() ||
      !advanceNominal(nominal, input, p, nominal_posture, h, &d, &next.nominal)) {
    return invalid(AlgorithmStatus::kInvalidOutput);
  }
  next.alpha = d.alpha;
  next.rho = d.rho;
  next.gamma = d.gamma;
  next.beta = d.beta;
  next.tank_energy = d.tank_energy;
  state_ = next;
  diagnostics_ = d;
  output.status = AlgorithmStatus::kOk;
  output.valid = true;
  return output;
}

}  // namespace grinding_experiment
