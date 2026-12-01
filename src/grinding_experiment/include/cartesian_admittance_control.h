#pragma once
#include "grinding_energy_flow_control.h"

namespace grinding_experiment {
bool computeAdmittanceNullspace(const RobotModelState&, const Vector7d&, const Vector7d&,
                                const Vector7d&, const GrindingEnergyFlowParameters&,
                                Vector7d*, Vector3d*);
struct AdmittanceParameters {
  Vector3d mass{Vector3d::Ones()};
  Vector3d damping{Vector3d::Ones()};
  Vector3d stiffness{Vector3d::Ones()};
  Matrix3d tracking_stiffness{Matrix3d::Identity()};
  Matrix3d tracking_damping{Matrix3d::Identity()};
  GrindingEnergyFlowParameters nullspace;
};
class CartesianAdmittanceControl {
 public:
  bool configure(const AdmittanceParameters& p);
  bool initialize(const ControlInput& input);
  ControlOutput compute(const ControlInput& input, const ControlTarget& target, double h);
  const ControlDiagnostics& diagnostics() const { return diagnostics_; }
  const Vector3d& displacement() const { return displacement_; }
  const Vector3d& velocity() const { return velocity_; }
 private:
  AdmittanceParameters p_;
  Vector3d displacement_{Vector3d::Zero()}, velocity_{Vector3d::Zero()};
  Vector7d q_reference_{Vector7d::Zero()};
  Matrix3d rotation_reference_{Matrix3d::Identity()};
  ControlDiagnostics diagnostics_{};
  bool configured_{false}, initialized_{false};
};
}
