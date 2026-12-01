#include "cartesian_admittance_control.h"
#include <gtest/gtest.h>
#include <limits>
using namespace grinding_experiment;
namespace {
ControlInput input() {
  ControlInput in;
  in.real_model.linear_jacobian.block<3,3>(0,0).setIdentity();
  in.real_model.angular_jacobian.block<3,3>(0,3).setIdentity();
  return in;
}
AdmittanceParameters parameters() {
  AdmittanceParameters p;
  p.mass.setConstant(5); p.damping.setConstant(80); p.stiffness.setConstant(300);
  p.tracking_stiffness = 500*Matrix3d::Identity(); p.tracking_damping = 45*Matrix3d::Identity();
  p.nullspace.cartesian_tracking_enabled = true;
  return p;
}
TEST(Admittance, StaticForceConvergesToForceOverStiffness) {
  CartesianAdmittanceControl c; auto in=input(); auto p=parameters(); ControlTarget target;
  ASSERT_TRUE(c.configure(p)); ASSERT_TRUE(c.initialize(in)); in.external_force.x()=3;
  for (int i=0;i<10000;i++) ASSERT_TRUE(c.compute(in,target,.001).valid);
  EXPECT_NEAR(c.displacement().x(), .01, 1e-6); EXPECT_NEAR(c.velocity().x(), 0, 1e-6);
  EXPECT_NEAR(c.diagnostics().p_n.x(), .01, 1e-6);
  EXPECT_TRUE(std::isnan(c.diagnostics().tank_energy));
}
TEST(Admittance, LinearAdmittanceIsNotClippedAndFailedCycleDoesNotAdvance) {
  CartesianAdmittanceControl c; auto in=input(); auto p=parameters(); ControlTarget target;
  ASSERT_TRUE(c.configure(p)); ASSERT_TRUE(c.initialize(in)); in.external_force.x()=30;
  bool exceeded_speed=false;
  for (int i=0;i<10000;i++) { ASSERT_TRUE(c.compute(in,target,.001).valid); exceeded_speed |= c.velocity().x()>.05; }
  EXPECT_TRUE(exceeded_speed); EXPECT_NEAR(c.displacement().x(),.1,1e-6);
  auto before=c.displacement(); in.external_force.x()=std::numeric_limits<double>::quiet_NaN();
  EXPECT_FALSE(c.compute(in,target,.001).valid); EXPECT_EQ(c.displacement(),before);
}
TEST(Admittance, UsesSharedNullspaceTorqueAndTracksReference) {
  CartesianAdmittanceControl c; auto in=input(); auto p=parameters(); ControlTarget target;
  ASSERT_TRUE(c.configure(p)); ASSERT_TRUE(c.initialize(in));
  in.joint_position[6]=.1; target.position.x()=.01;
  auto out=c.compute(in,target,.001); ASSERT_TRUE(out.valid);
  Vector7d expected; Vector3d leakage;
  ASSERT_TRUE(computeAdmittanceNullspace(in.real_model,in.joint_position,in.joint_velocity,Vector7d::Zero(),p.nullspace,&expected,&leakage));
  EXPECT_NEAR((c.diagnostics().nullspace_torque-expected).norm(),0,1e-12);
  EXPECT_NEAR(out.total_joint_torque.x(),5,1e-12);
  EXPECT_LT(out.total_joint_torque[6],0);
}
TEST(Admittance, RejectsNonpositiveMassAndStiffness) {
  CartesianAdmittanceControl c; auto p=parameters(); p.mass[0]=0; EXPECT_FALSE(c.configure(p));
  p=parameters(); p.stiffness[1]=0; EXPECT_FALSE(c.configure(p));
}
TEST(Admittance, RestoresActivationOrientationAndDampsAngularVelocity) {
  CartesianAdmittanceControl controller;
  auto p = parameters();
  p.nullspace.nullspace_stiffness.setZero();
  p.nullspace.nullspace_damping.setZero();
  p.nullspace.real_orientation_stiffness = 5.0;
  p.nullspace.real_orientation_damping = 1.0;
  auto initial = input();
  ASSERT_TRUE(controller.configure(p));
  ASSERT_TRUE(controller.initialize(initial));
  auto disturbed = initial;
  disturbed.real_model.end_effector_transform.linear() =
      Eigen::AngleAxisd(0.1, Vector3d::UnitZ()).toRotationMatrix();
  disturbed.real_model.angular_velocity.z() = 0.2;
  const auto output = controller.compute(disturbed, ControlTarget{}, .001);
  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(controller.diagnostics().orientation_error.z(), -std::sin(0.1), 1e-12);
  EXPECT_NEAR(controller.diagnostics().orientation_torque[5], -5.0 * std::sin(0.1) - 0.2, 1e-12);
  EXPECT_NEAR(output.total_joint_torque[5], -5.0 * std::sin(0.1) - 0.2, 1e-12);
}
class ConstantModel : public RobotModelProvider {
 public:
  bool compute(const Vector7d&, const Vector7d& dq, const ModelConfiguration&, RobotModelState* out) const override {
    *out = input().real_model;
    out->linear_velocity = out->linear_jacobian * dq;
    out->angular_velocity = out->angular_jacobian * dq;
    return true;
  }
};
TEST(Admittance, NullspaceMatchesOriginalGrindingAlgorithm) {
  auto p = parameters().nullspace;
  p.rho_min=.05; p.maximum_real_energy=100; p.compensation_energy_budget=0;
  p.spring_power_limit=100; p.motion_power_limit=100; p.beta_max=10;
  p.tank_initial_energy=.5; p.tank_lower_bound=.1; p.tank_upper_bound=1; p.damping_recovery_ratio=0;
  ConstantModel model; GrindingEnergyFlowControl original; ControlTarget goal;
  auto initial=input();
  ASSERT_TRUE(original.configure(p,&model)); ASSERT_TRUE(original.initialize(initial,goal));
  auto in=initial; in.joint_position[6]=.1; in.joint_velocity[6]=.03;
  ASSERT_TRUE(original.computeControl(in,goal,.001).valid);
  Vector7d torque; Vector3d leakage;
  ASSERT_TRUE(computeAdmittanceNullspace(in.real_model,in.joint_position,in.joint_velocity,
                                        Vector7d::Zero(),p,&torque,&leakage));
  EXPECT_TRUE(torque.isApprox(original.diagnostics().nullspace_torque, 1e-12));
  EXPECT_TRUE(leakage.isApprox(original.diagnostics().nullspace_task_leakage, 1e-12));
}
}
int main(int argc, char** argv) { ::testing::InitGoogleTest(&argc, argv); return RUN_ALL_TESTS(); }
