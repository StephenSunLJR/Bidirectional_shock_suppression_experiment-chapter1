#include "cartesian_admittance_control.h"
#include <algorithm>
#include <cmath>
#include <limits>
namespace grinding_experiment {
bool CartesianAdmittanceControl::configure(const AdmittanceParameters& p) {
  configured_ = initialized_ = false;
  if (!p.mass.allFinite() || !p.damping.allFinite() || !p.stiffness.allFinite() ||
      !p.tracking_stiffness.allFinite() || !p.tracking_damping.allFinite() ||
      (p.mass.array() <= 0).any() || (p.damping.array() <= 0).any() ||
      (p.stiffness.array() <= 0).any() ||
      (p.tracking_stiffness.diagonal().array() < 0).any() ||
      (p.tracking_damping.diagonal().array() < 0).any()) return false;
  p_ = p; configured_ = true; return true;
}
bool CartesianAdmittanceControl::initialize(const ControlInput& input) {
  initialized_ = false;
  if (!configured_ || !input.joint_position.allFinite() ||
      !input.real_model.end_effector_transform.matrix().allFinite()) return false;
  q_reference_ = input.joint_position;
  rotation_reference_ = input.real_model.end_effector_transform.linear();
  displacement_.setZero(); velocity_.setZero(); diagnostics_ = ControlDiagnostics{};
  initialized_ = true; return true;
}
ControlOutput CartesianAdmittanceControl::compute(const ControlInput& input, const ControlTarget& target, double h) {
  ControlOutput out;
  out.status = AlgorithmStatus::kInvalidInput;
  const auto& m = input.real_model;
  if (!initialized_ || !std::isfinite(h) || h <= 0 || h > 0.1 ||
      !input.joint_position.allFinite() || !input.joint_velocity.allFinite() ||
      !input.external_force.allFinite() || !target.position.allFinite() || !target.velocity.allFinite() ||
      !m.mass.allFinite() || !m.coriolis.allFinite() || !m.linear_jacobian.allFinite() ||
      !m.angular_jacobian.allFinite() || !m.linear_velocity.allFinite() ||
      !m.angular_velocity.allFinite() || !m.end_effector_transform.matrix().allFinite()) return out;
  // Backward Euler: M(v+ - v)/h + D v+ + K(x + h v+) = F.
  Vector3d next_v = (p_.mass.array() * velocity_.array() + h *
      (input.external_force.array() - p_.stiffness.array() * displacement_.array())) /
      (p_.mass.array() + h * p_.damping.array() + h*h*p_.stiffness.array());
  Vector3d next_x = displacement_ + h * next_v;
  const Vector3d desired = target.position + next_x;
  const Vector3d desired_velocity = target.velocity + next_v;
  const Matrix3d relative = rotation_reference_ * m.end_effector_transform.linear().transpose();
  const Vector3d er(0.5*(relative(2,1)-relative(1,2)), 0.5*(relative(0,2)-relative(2,0)), 0.5*(relative(1,0)-relative(0,1)));
  Vector7d ns; Vector3d leakage;
  if (!computeAdmittanceNullspace(m, input.joint_position, input.joint_velocity, q_reference_, p_.nullspace, &ns, &leakage)) {
    out.status = AlgorithmStatus::kInvalidModel; return out;
  }
  const Vector3d tracking_force = p_.tracking_stiffness * (desired - m.end_effector_transform.translation()) +
                                 p_.tracking_damping * (desired_velocity - m.linear_velocity);
  const Vector7d orientation = m.angular_jacobian.transpose() *
      (p_.nullspace.real_orientation_stiffness * er - p_.nullspace.real_orientation_damping * m.angular_velocity);
  const Vector7d torque = m.coriolis + m.linear_jacobian.transpose() * tracking_force + orientation + ns;
  if (!next_x.allFinite() || !next_v.allFinite() || !torque.allFinite()) { out.status = AlgorithmStatus::kInvalidOutput; return out; }
  ControlDiagnostics d{};
  d.p = m.end_effector_transform.translation(); d.dp = m.linear_velocity;
  d.p_des = target.position; d.dp_des = target.velocity; d.ddp_des = target.acceleration;
  // p_n is the virtual admittance reference in this controller; there is no nominal robot.
  d.p_n = desired; d.dp_n = desired_velocity;
  d.p_des_minus_p_n = d.p_des - d.p_n; d.p_des_minus_p = d.p_des - d.p; d.p_n_minus_p = d.p_n - d.p;
  d.external_force = input.external_force; d.external_moment = input.external_moment;
  d.orientation_error = er; d.angular_velocity = m.angular_velocity; d.orientation_torque = orientation;
  d.q = input.joint_position; d.dq = input.joint_velocity; d.nullspace_torque = ns; d.nullspace_task_leakage = leakage;
  // Explicitly mark quantities not defined for this baseline as unavailable.
  const double nan = std::numeric_limits<double>::quiet_NaN();
  d.alpha = d.rho = d.gamma = d.beta = d.tank_energy = d.real_energy = d.real_energy_at_rho_one = nan;
  d.tank_net_power = d.motion_power = d.nominal_storage = d.real_storage = nan;
  displacement_ = next_x; velocity_ = next_v; diagnostics_ = d;
  out.total_joint_torque = torque; out.status = AlgorithmStatus::kOk; out.valid = true; return out;
}
}
