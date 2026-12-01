#include <gtest/gtest.h>

#include "bidirectional_energy_flow_control.h"

namespace variable_stiffness_controllers {
namespace {

class ConstantModelProvider : public RobotModelProvider {
 public:
  bool compute(const Vector7d& q, const Vector7d& dq,
               const ModelConfiguration& /*configuration*/,
               RobotModelState* model) const override {
    model->mass.setIdentity();
    model->coriolis.setZero();
    model->jacobian.setZero();
    model->jacobian.leftCols<6>().setIdentity();
    model->end_effector_transform.setIdentity();
    model->end_effector_transform.translation() = q.head<3>();
    model->end_effector_velocity = model->jacobian * dq;
    return true;
  }
};

class CoupledModelProvider : public RobotModelProvider {
 public:
  bool compute(const Vector7d& q, const Vector7d& dq,
               const ModelConfiguration& /*configuration*/,
               RobotModelState* model) const override {
    model->mass.setZero();
    model->mass.diagonal() << 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0;
    model->coriolis.setZero();
    model->jacobian.setZero();
    model->jacobian.leftCols<6>().setIdentity();
    model->jacobian.col(6) << 0.2, -0.1, 0.15, 0.05, -0.2, 0.1;
    model->end_effector_transform.setIdentity();
    model->end_effector_transform.translation() = q.head<3>();
    model->end_effector_velocity = model->jacobian * dq;
    return true;
  }
};

class VaryingJacobianProvider : public ConstantModelProvider {
 public:
  bool compute(const Vector7d& q, const Vector7d& dq,
               const ModelConfiguration& config, RobotModelState* model) const override {
    if (!ConstantModelProvider::compute(q, dq, config, model)) return false;
    model->jacobian(0, 0) = 1.0 + q[6];
    model->end_effector_velocity = model->jacobian * dq;
    return true;
  }
};

class RotationModelProvider : public ConstantModelProvider {
 public:
  bool compute(const Vector7d& q, const Vector7d& dq,
               const ModelConfiguration& config, RobotModelState* model) const override {
    if (!ConstantModelProvider::compute(q, dq, config, model)) return false;
    model->end_effector_transform.linear() = Eigen::AngleAxisd(q[5], Eigen::Vector3d::UnitZ()).toRotationMatrix();
    return true;
  }
};

class SmallInertiaModelProvider : public ConstantModelProvider {
 public:
  bool compute(const Vector7d& q, const Vector7d& dq,
               const ModelConfiguration& config, RobotModelState* model) const override {
    if (!ConstantModelProvider::compute(q, dq, config, model)) return false;
    model->mass(0, 0) = 0.0005;
    return true;
  }
};

BidirectionalEnergyFlowParameters makeParameters() {
  BidirectionalEnergyFlowParameters parameters;
  parameters.inertia_scale = 1.0;
  parameters.task_stiffness.diagonal() << 100.0, 100.0, 100.0, 40.0, 40.0,
      40.0;
  parameters.task_damping.diagonal() << 10.0, 10.0, 10.0, 4.0, 4.0, 4.0;
  parameters.tracking_velocity_gain.setIdentity();
  parameters.tracking_position_gain.setIdentity();
  parameters.tracking_integral_gain.setZero();
  parameters.tank_initial_energy = 1.0;
  parameters.tank_lower_bound = 0.1;
  parameters.tank_upper_bound = 1.0;
  return parameters;
}

ControlInput makeInput(const RobotModelProvider& provider) {
  ControlInput input;
  EXPECT_TRUE(provider.compute(input.joint_position, input.joint_velocity,
                               input.model_configuration, &input.real_model));
  return input;
}

TEST(BidirectionalEnergyFlowControlTest, EquilibriumProducesZeroTorque) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  const ControlInput input = makeInput(provider);
  ControlTarget target;

  ASSERT_TRUE(controller.configure(makeParameters(), &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  const ControlOutput output = controller.computeControl(input, target, 0.001);

  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(output.total_joint_torque.norm(), 0.0, 1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest, PositionTargetProducesFiniteTorque) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  const ControlInput input = makeInput(provider);
  ControlTarget initial_target;

  ASSERT_TRUE(controller.configure(makeParameters(), &provider));
  ASSERT_TRUE(controller.initialize(input, initial_target));
  ControlTarget displaced_target = initial_target;
  displaced_target.position.x() = 0.01;
  const ControlOutput output =
      controller.computeControl(input, displaced_target, 0.001);

  ASSERT_TRUE(output.valid);
  EXPECT_TRUE(output.total_joint_torque.allFinite());
  EXPECT_GT(output.total_joint_torque[0], 0.0);
}

TEST(BidirectionalEnergyFlowControlTest, TrackingGainsCanBeUpdatedOnline) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  const ControlInput initial_input = makeInput(provider);
  ControlTarget target;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.tracking_velocity_gain.setZero();
  parameters.tracking_position_gain.setZero();
  parameters.tracking_integral_gain.setZero();

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(initial_input, target));
  ASSERT_TRUE(controller.setTrackingGains(Vector6d::Zero(),
                                          Vector6d::Constant(2.0),
                                          Vector6d::Zero()));
  ControlInput displaced_input = initial_input;
  displaced_input.joint_position[0] = 0.1;
  ASSERT_TRUE(provider.compute(displaced_input.joint_position,
                               displaced_input.joint_velocity,
                               displaced_input.model_configuration,
                               &displaced_input.real_model));
  ASSERT_TRUE(controller.computeControl(displaced_input, target, 0.001).valid);
  EXPECT_NEAR(controller.diagnostics().compensation_torque[0], -0.2,
              1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest, TrackingIntegralCanBeResetOnline) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  const ControlInput initial_input = makeInput(provider);
  ControlTarget target;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.tracking_velocity_gain.setZero();
  parameters.tracking_position_gain.setZero();
  parameters.tracking_integral_gain.setIdentity();

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(initial_input, target));
  ControlInput displaced_input = initial_input;
  displaced_input.joint_position[0] = 0.1;
  ASSERT_TRUE(provider.compute(displaced_input.joint_position,
                               displaced_input.joint_velocity,
                               displaced_input.model_configuration,
                               &displaced_input.real_model));
  ASSERT_TRUE(controller.computeControl(displaced_input, target, 0.001).valid);
  EXPECT_NEAR(controller.diagnostics().compensation_torque[0], -0.0001,
              1.0e-12);
  ASSERT_TRUE(controller.computeControl(displaced_input, target, 0.001).valid);
  EXPECT_NEAR(controller.diagnostics().compensation_torque[0], -0.0002,
              1.0e-12);
  controller.resetTrackingIntegral();
  ASSERT_TRUE(controller.computeControl(displaced_input, target, 0.001).valid);
  EXPECT_NEAR(controller.diagnostics().compensation_torque[0], -0.0001,
              1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest, RedundantJointDifferenceDoesNotCauseCartesianTrackingWrench) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  ControlInput input = makeInput(provider);
  ControlTarget target;
  ASSERT_TRUE(controller.configure(makeParameters(), &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  input.joint_position[6] = 0.2;
  ASSERT_TRUE(provider.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(controller.computeControl(input, target, 0.001).valid);
  EXPECT_NEAR(controller.diagnostics().cartesian_compensation_wrench.norm(), 0.0, 1e-12);
  EXPECT_NEAR(controller.diagnostics().compensation_torque.norm(), 0.0, 1e-12);
}

TEST(BidirectionalEnergyFlowControlTest, UsesDifferentRealAndNominalJacobiansAndCartesianPowers) {
  VaryingJacobianProvider provider;
  BidirectionalEnergyFlowControl controller;
  ControlInput input = makeInput(provider);
  ControlTarget target;
  auto p = makeParameters();
  p.tracking_velocity_gain.setZero();
  p.inertia_scale = 2.0;
  p.force_alpha_enabled = true;
  p.forced_alpha = 0.5;
  ASSERT_TRUE(controller.configure(p, &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  input.joint_position[0] = 0.1;
  input.joint_position[6] = 1.0;
  input.joint_velocity[0] = 0.05;
  input.external_wrench[0] = -1.0;
  ASSERT_TRUE(provider.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(controller.computeControl(input, target, 0.001).valid);
  const auto& d = controller.diagnostics();
  EXPECT_NEAR(d.cartesian_compensation_wrench[0], -0.1, 1e-12);
  EXPECT_NEAR(d.compensation_torque[0], -0.2, 1e-12);
  EXPECT_NEAR(d.bidirectional_torque[0], -0.1, 1e-12);
  EXPECT_NEAR(d.external_error_power, 0.1, 1e-12);
  EXPECT_NEAR(d.compensation_error_power, 0.02, 1e-12);
}

TEST(BidirectionalEnergyFlowControlTest, CartesianOrientationErrorProducesRestoringWrench) {
  RotationModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  ControlInput input = makeInput(provider);
  ControlTarget target;
  auto p = makeParameters();
  p.task_stiffness.setZero();
  p.task_damping.setZero();
  ASSERT_TRUE(controller.configure(p, &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  input.joint_position[5] = 0.2;
  ASSERT_TRUE(provider.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(controller.computeControl(input, target, 0.001).valid);
  EXPECT_NEAR(controller.diagnostics().cartesian_tracking_error[5], -std::sin(0.2), 1e-12);
  EXPECT_NEAR(controller.diagnostics().compensation_torque[5], -std::sin(0.2), 1e-12);
}

TEST(BidirectionalEnergyFlowControlTest, AlphaOneImplicitTrackingDoesNotReverseVelocityWithSmallInertia) {
  SmallInertiaModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  ControlInput input;
  input.joint_velocity[0] = 1.0;
  ASSERT_TRUE(provider.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ControlTarget target;
  auto p = makeParameters();
  p.task_stiffness.setZero(); p.task_damping.setZero();
  p.tracking_velocity_gain.setZero(); p.tracking_velocity_gain(0, 0) = 2.0;
  p.tracking_position_gain.setZero(); p.tracking_integral_gain.setZero();
  p.force_alpha_enabled = true; p.forced_alpha = 1.0;
  ASSERT_TRUE(controller.configure(p, &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  input.joint_velocity.setZero();
  ASSERT_TRUE(provider.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(controller.computeControl(input, target, 0.001).valid);
  EXPECT_NEAR(controller.diagnostics().nominal_joint_velocity[0], 0.2, 1e-12);
  EXPECT_NEAR(controller.diagnostics().bidirectional_torque[0], 2.0, 1e-12);
  EXPECT_NEAR(controller.diagnostics().nominal_bidirectional_torque_applied[0], 0.4, 1e-12);
}

TEST(BidirectionalEnergyFlowControlTest,
     ExternalPowerDeadbandRejectsSmallPositivePower) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  const ControlInput initial_input = makeInput(provider);
  ControlTarget target;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.filter_external_power = true;
  parameters.external_power_deadband = 0.005;
  parameters.filter_alpha = false;

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(initial_input, target));

  ControlInput disturbed_input = initial_input;
  disturbed_input.joint_velocity[0] = -0.1;
  disturbed_input.external_wrench[0] = 0.04;
  ASSERT_TRUE(provider.compute(disturbed_input.joint_position,
                               disturbed_input.joint_velocity,
                               disturbed_input.model_configuration,
                               &disturbed_input.real_model));
  const ControlOutput output =
      controller.computeControl(disturbed_input, target, 0.001);

  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(controller.diagnostics().external_error_power, 0.004, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().alpha_raw, 0.0, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().alpha, 0.0, 1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest,
     ExternalPowerFilterCanBeDisabledIndependently) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  const ControlInput initial_input = makeInput(provider);
  ControlTarget target;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.filter_external_power = false;
  parameters.external_power_deadband = 0.005;
  parameters.filter_alpha = false;

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(initial_input, target));

  ControlInput disturbed_input = initial_input;
  disturbed_input.joint_velocity[0] = -0.1;
  disturbed_input.external_wrench[0] = 0.04;
  ASSERT_TRUE(provider.compute(disturbed_input.joint_position,
                               disturbed_input.joint_velocity,
                               disturbed_input.model_configuration,
                               &disturbed_input.real_model));
  const ControlOutput output =
      controller.computeControl(disturbed_input, target, 0.001);

  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(controller.diagnostics().external_error_power, 0.004, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().compensation_error_power, 0.01,
              1.0e-12);
  EXPECT_NEAR(controller.diagnostics().alpha_raw, 0.4, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().alpha, 0.4, 1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest,
     TankLowerBoundBypassesAlphaLowPassFilter) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  const ControlInput input = makeInput(provider);
  ControlTarget target;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.tank_initial_energy = parameters.tank_lower_bound;
  parameters.filter_alpha = true;
  parameters.alpha_filter_cutoff = 1.0;

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  const ControlOutput output = controller.computeControl(input, target, 0.001);

  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(controller.diagnostics().alpha_raw, 1.0, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().alpha, 1.0, 1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest,
     ForcedAlphaOverridesPowerFilterAndTankLowerBound) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  const ControlInput input = makeInput(provider);
  ControlTarget target;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.tank_initial_energy = parameters.tank_lower_bound;
  parameters.filter_external_power = true;
  parameters.external_power_deadband = 1.0;
  parameters.filter_alpha = true;
  parameters.force_alpha_enabled = true;
  parameters.forced_alpha = 0.35;

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  const ControlOutput output = controller.computeControl(input, target, 0.001);

  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(controller.diagnostics().alpha_raw, 0.35, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().alpha, 0.35, 1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest, RejectsForcedAlphaOutsideUnitRange) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.force_alpha_enabled = true;
  parameters.forced_alpha = 1.01;

  EXPECT_FALSE(controller.configure(parameters, &provider));
}

TEST(BidirectionalEnergyFlowControlTest,
     DesiredVelocityIsNotUsedAsDampingReference) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  const ControlInput input = makeInput(provider);
  ControlTarget target;
  target.velocity.setOnes();

  ASSERT_TRUE(controller.configure(makeParameters(), &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  const ControlOutput output = controller.computeControl(input, target, 0.001);

  ASSERT_TRUE(output.valid);
  // Equations (5) and (14) use -D*p_dot_n and -D*p_dot respectively.
  // A desired velocity alone must therefore not generate damping torque.
  EXPECT_NEAR(output.total_joint_torque.norm(), 0.0, 1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest,
     HighTaskDampingUsesStableImplicitVelocityUpdate) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  ControlInput input;
  input.joint_velocity[0] = 1.0;
  ASSERT_TRUE(provider.compute(input.joint_position, input.joint_velocity,
                               input.model_configuration, &input.real_model));

  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.task_stiffness.setZero();
  parameters.task_damping.setZero();
  parameters.task_damping(0, 0) = 5000.0;
  parameters.tracking_velocity_gain.setZero();
  parameters.tracking_position_gain.setZero();
  ControlTarget target;

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  const ControlOutput output = controller.computeControl(input, target, 0.001);

  ASSERT_TRUE(output.valid);
  // M = I, J = I and h*D = 5, hence dq_next = dq/(1 + h*D).
  EXPECT_NEAR(controller.diagnostics().nominal_joint_velocity[0], 1.0 / 6.0,
              1.0e-12);
  EXPECT_TRUE(controller.diagnostics().nominal_joint_velocity.allFinite());
}

TEST(BidirectionalEnergyFlowControlTest,
     NullspacePostureTorqueRestoresRedundantJoint) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  ControlInput initial_input = makeInput(provider);
  ControlTarget target;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.tracking_velocity_gain.setZero();
  parameters.tracking_position_gain.setZero();
  parameters.nullspace_stiffness(6, 6) = 20.0;

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(initial_input, target));

  ControlInput displaced_input = initial_input;
  displaced_input.joint_position[6] = 0.1;
  ASSERT_TRUE(provider.compute(displaced_input.joint_position,
                               displaced_input.joint_velocity,
                               displaced_input.model_configuration,
                               &displaced_input.real_model));
  const ControlOutput output =
      controller.computeControl(displaced_input, target, 0.001);

  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(output.total_joint_torque.head<6>().norm(), 0.0, 1.0e-12);
  EXPECT_NEAR(output.total_joint_torque[6], -2.0, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().nullspace_torque[6], -2.0, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().nullspace_task_leakage.norm(), 0.0,
              1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest,
     NominalNullspaceDampingUsesImplicitVelocityUpdate) {
  ConstantModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  ControlInput input;
  input.joint_velocity[6] = 1.0;
  ASSERT_TRUE(provider.compute(input.joint_position, input.joint_velocity,
                               input.model_configuration, &input.real_model));
  ControlTarget target;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.task_stiffness.setZero();
  parameters.task_damping.setZero();
  parameters.tracking_velocity_gain.setZero();
  parameters.tracking_position_gain.setZero();
  parameters.nullspace_damping(6, 6) = 1000.0;

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(input, target));
  const ControlOutput output = controller.computeControl(input, target, 0.001);

  ASSERT_TRUE(output.valid);
  // In the seventh joint J=0, M=1 and h*D_ns=1. The nominal damping is
  // solved implicitly, hence dq_next=dq/(1+h*D_ns)=0.5.
  EXPECT_NEAR(controller.diagnostics().nominal_joint_velocity[6], 0.5,
              1.0e-12);
  EXPECT_NEAR(
      controller.diagnostics().nominal_nullspace_task_leakage.norm(), 0.0,
      1.0e-12);
}

TEST(BidirectionalEnergyFlowControlTest,
     DynamicallyConsistentPostureTorqueDoesNotAcceleratePrimaryTask) {
  CoupledModelProvider provider;
  BidirectionalEnergyFlowControl controller;
  ControlInput initial_input = makeInput(provider);
  ControlTarget target;
  BidirectionalEnergyFlowParameters parameters = makeParameters();
  parameters.task_stiffness.setZero();
  parameters.task_damping.setZero();
  parameters.tracking_velocity_gain.setZero();
  parameters.tracking_position_gain.setZero();
  parameters.nullspace_stiffness.setIdentity();
  parameters.nullspace_stiffness *= 20.0;
  parameters.nullspace_projection_damping = 1.0e-8;

  ASSERT_TRUE(controller.configure(parameters, &provider));
  ASSERT_TRUE(controller.initialize(initial_input, target));

  ControlInput displaced_input = initial_input;
  displaced_input.joint_position[6] = 0.1;
  ASSERT_TRUE(provider.compute(displaced_input.joint_position,
                               displaced_input.joint_velocity,
                               displaced_input.model_configuration,
                               &displaced_input.real_model));
  const ControlOutput output =
      controller.computeControl(displaced_input, target, 0.001);

  ASSERT_TRUE(output.valid);
  EXPECT_GT(controller.diagnostics().nullspace_torque.norm(), 0.1);
  EXPECT_LT(controller.diagnostics().nullspace_task_leakage.norm(), 1.0e-10);
}

}  // namespace
}  // namespace variable_stiffness_controllers

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
