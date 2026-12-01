#include "cartesian_admittance_control.h"
#include <Eigen/Cholesky>
namespace grinding_experiment {
namespace {
struct NullspaceTerms {
  Vector7d stiffness{Vector7d::Zero()};
  Matrix7d damping{Matrix7d::Zero()};
  Vector7d torque{Vector7d::Zero()};
  Vector3d leakage{Vector3d::Zero()};
};
// Algorithm copied from GrindingEnergyFlowControl::nullspaceTerms so the
// original controller source and library remain unchanged.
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

} // namespace
bool computeAdmittanceNullspace(const RobotModelState& model, const Vector7d& q,
    const Vector7d& dq, const Vector7d& reference, const GrindingEnergyFlowParameters& p,
    Vector7d* torque, Vector3d* leakage) {
  if (!torque || !leakage) return false;
  NullspaceTerms terms;
  if (!nullspaceTerms(model,q,dq,reference,p,&terms)) return false;
  *torque = terms.torque; *leakage = terms.leakage; return true;
}
} // namespace grinding_experiment
