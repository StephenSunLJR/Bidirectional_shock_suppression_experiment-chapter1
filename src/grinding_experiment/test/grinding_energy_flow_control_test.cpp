#include "grinding_energy_flow_control.h"

#include <cmath>
#include <limits>
#include <stdexcept>

#include <Eigen/Cholesky>
#include <gtest/gtest.h>

namespace grinding_experiment {
namespace {

constexpr double kStep = 0.001;

class LinearModel : public RobotModelProvider {
 public:
  Matrix7d mass{Matrix7d::Identity()};
  Matrix37d jacobian{(Matrix37d() << 1, 0, 0, 0, 0, 0, 0,
                                     0, 1, 0, 0, 0, 0, 0,
                                     0, 0, 1, 0, 0, 0, 0).finished()};
  Vector7d coriolis{Vector7d::Zero()};
  bool fail{false};
  bool throw_error{false};

  bool compute(const Vector7d& q, const Vector7d& dq,
               const ModelConfiguration&, RobotModelState* model) const override {
    if (throw_error) {
      throw std::runtime_error("model unavailable");
    }
    if (fail) {
      return false;
    }
    model->mass = mass;
    model->coriolis = coriolis;
    model->linear_jacobian = jacobian;
    model->end_effector_transform.setIdentity();
    model->end_effector_transform.translation() = jacobian * q;
    model->linear_velocity = jacobian * dq;
    return true;
  }
};

GrindingEnergyFlowParameters parameters() {
  GrindingEnergyFlowParameters p;
  p.task_stiffness = 100.0 * Matrix3d::Identity();
  p.task_damping = 10.0 * Matrix3d::Identity();
  p.tracking_velocity_gain.setIdentity();
  p.tracking_position_gain = 2.0 * Matrix7d::Identity();
  p.tracking_integral_gain.setZero();
  p.nullspace_stiffness.setZero();
  p.nullspace_damping.setZero();
  p.rho_min = 0.05;
  p.maximum_real_energy = 100.0;
  p.compensation_energy_budget = 0.0;
  p.spring_power_limit = 100.0;
  p.motion_power_limit = 100.0;
  p.beta_max = 10.0;
  p.tank_initial_energy = 0.5;
  p.tank_lower_bound = 0.1;
  p.tank_upper_bound = 1.0;
  p.damping_recovery_ratio = 0.0;
  return p;
}

void clearTracking(GrindingEnergyFlowParameters* p) {
  p->tracking_velocity_gain.setZero();
  p->tracking_position_gain.setZero();
  p->tracking_integral_gain.setZero();
}

void sameState(const ControlState& expected, const ControlState& actual) {
  EXPECT_TRUE(expected.nominal.joint_position.isApprox(actual.nominal.joint_position, 0.0));
  EXPECT_TRUE(expected.nominal.joint_velocity.isApprox(actual.nominal.joint_velocity, 0.0));
  EXPECT_TRUE(expected.nullspace_reference.isApprox(actual.nullspace_reference, 0.0));
  EXPECT_TRUE(expected.tracking_error_integral.isApprox(actual.tracking_error_integral, 0.0));
  EXPECT_DOUBLE_EQ(expected.alpha, actual.alpha);
  EXPECT_DOUBLE_EQ(expected.rho, actual.rho);
  EXPECT_DOUBLE_EQ(expected.gamma, actual.gamma);
  EXPECT_DOUBLE_EQ(expected.beta, actual.beta);
  EXPECT_DOUBLE_EQ(expected.tank_energy, actual.tank_energy);
}

class GrindingControlTest : public ::testing::Test {
 protected:
  LinearModel provider;
  GrindingEnergyFlowParameters p{parameters()};
  GrindingEnergyFlowControl controller;
  ControlTarget target;
  Vector7d initial_q{Vector7d::Zero()};
  Vector7d initial_dq{Vector7d::Zero()};

  ControlInput sample(const Vector7d& q = Vector7d::Zero(),
                      const Vector7d& dq = Vector7d::Zero(),
                      const Vector3d& force = Vector3d::Zero()) {
    ControlInput input;
    input.joint_position = q;
    input.joint_velocity = dq;
    input.external_force = force;
    EXPECT_TRUE(provider.compute(q, dq, input.model_configuration, &input.real_model));
    return input;
  }

  bool start() {
    const ControlInput input = sample(initial_q, initial_dq);
    return controller.configure(p, &provider) && controller.initialize(input, target);
  }

  ControlInput disturbance(double q, double dq, double force) {
    Vector7d position = Vector7d::Zero();
    Vector7d velocity = Vector7d::Zero();
    position[0] = q;
    velocity[0] = dq;
    return sample(position, velocity, Vector3d(force, 0, 0));
  }
};

class RotatingModel : public RobotModelProvider {
 public:
  bool compute(const Vector7d& q, const Vector7d& dq, const ModelConfiguration&,
               RobotModelState* model) const override {
    model->mass.setIdentity();
    model->coriolis.setZero();
    model->linear_jacobian.setZero();
    model->linear_jacobian.block<3, 3>(0, 0).setIdentity();
    model->angular_jacobian.setZero();
    model->angular_jacobian(2, 5) = 1.0;
    model->end_effector_transform.setIdentity();
    model->end_effector_transform.translation() = q.head<3>();
    model->end_effector_transform.linear() =
        Eigen::AngleAxisd(q[5], Vector3d::UnitZ()).toRotationMatrix();
    model->linear_velocity = model->linear_jacobian * dq;
    model->angular_velocity = model->angular_jacobian * dq;
    return true;
  }
};

class VaryingJacobianModel : public RobotModelProvider {
 public:
  bool compute(const Vector7d& q, const Vector7d& dq, const ModelConfiguration&,
               RobotModelState* model) const override {
    model->mass.setIdentity();
    model->coriolis.setZero();
    model->linear_jacobian.setZero();
    model->linear_jacobian(0, 0) = 1.0 + q[6];
    model->angular_jacobian.setZero();
    model->end_effector_transform.setIdentity();
    model->end_effector_transform.translation().x() = (1.0 + q[6]) * q[0];
    model->linear_velocity = model->linear_jacobian * dq;
    model->angular_velocity.setZero();
    return true;
  }
};

TEST(CartesianTrackingTest, PureRedundantJointDifferenceDoesNotProduceCompensation) {
  LinearModel model;
  auto p = parameters();
  p.cartesian_tracking_enabled = true;
  p.cartesian_tracking_position_gain = 10.0 * Matrix6d::Identity();
  p.cartesian_tracking_velocity_gain = Matrix6d::Identity();
  p.cartesian_tracking_integral_gain = Matrix6d::Identity();
  p.cartesian_tracking_integral_limit = Vector6d::Ones();
  GrindingEnergyFlowControl control;
  ControlInput input;
  ControlTarget target;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.configure(p, &model));
  ASSERT_TRUE(control.initialize(input, target));
  input.joint_position[6] = 0.5;
  input.joint_velocity[6] = 0.2;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(control.diagnostics().tracking_error[6], -0.5, 1e-12);
  EXPECT_NEAR(control.diagnostics().cartesian_compensation_wrench.norm(), 0.0, 1e-12);
  EXPECT_NEAR(control.diagnostics().compensation_torque.norm(), 0.0, 1e-12);
}

TEST(CartesianTrackingTest, UsesEachModelsJacobianForEqualOppositeTaskWrench) {
  VaryingJacobianModel model;
  auto p = parameters();
  p.cartesian_tracking_enabled = true;
  p.cartesian_tracking_position_gain.setIdentity();
  p.cartesian_tracking_velocity_gain.setIdentity();
  GrindingEnergyFlowControl control;
  ControlInput input;
  ControlTarget target;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.configure(p, &model));
  ASSERT_TRUE(control.initialize(input, target));
  input.joint_position[0] = 0.02;
  input.joint_position[6] = 0.5;
  input.joint_velocity[0] = -0.1;
  input.external_force.x() = 0.03;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.computeControl(input, target, kStep).valid);
  const auto& d = control.diagnostics();
  EXPECT_NEAR(d.cartesian_compensation_wrench[0], 0.12, 1e-12);
  EXPECT_NEAR(d.alpha, 0.25, 1e-12);
  EXPECT_NEAR(d.compensation_torque[0], 0.18, 1e-12);
  EXPECT_NEAR(d.bidirectional_torque[0], 0.03, 1e-12);
  EXPECT_NEAR(d.compensation_error_power_b, 0.018, 1e-12);
}

TEST(CartesianTrackingTest, OrientationDifferenceProducesRestoringMoment) {
  RotatingModel model;
  auto p = parameters();
  p.cartesian_tracking_enabled = true;
  p.cartesian_tracking_position_gain(5, 5) = 2.0;
  GrindingEnergyFlowControl control;
  ControlInput input;
  ControlTarget target;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.configure(p, &model));
  ASSERT_TRUE(control.initialize(input, target));
  input.joint_position[5] = 0.2;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity, input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(control.diagnostics().cartesian_compensation_wrench[5], -2.0 * std::sin(0.2), 1e-12);
  EXPECT_LT(control.diagnostics().compensation_torque[5], 0.0);
}

TEST(CartesianTrackingTest, AlphaOneUsesImplicitCartesianVelocityFeedback) {
  LinearModel model;
  model.mass(0, 0) = 0.0005;
  auto p = parameters();
  p.task_stiffness.setZero();
  p.task_damping.setZero();
  p.cartesian_tracking_enabled = true;
  p.cartesian_tracking_velocity_gain(0, 0) = 2.0;
  p.tank_initial_energy = p.tank_lower_bound;
  GrindingEnergyFlowControl control;
  ControlInput initial;
  ControlTarget target;
  initial.joint_velocity[0] = 0.1;
  ASSERT_TRUE(model.compute(initial.joint_position, initial.joint_velocity, initial.model_configuration, &initial.real_model));
  ASSERT_TRUE(control.configure(p, &model));
  ASSERT_TRUE(control.initialize(initial, target));
  ControlInput current = initial;
  current.joint_velocity.setZero();
  current.joint_velocity[1] = 0.003;
  ASSERT_TRUE(model.compute(current.joint_position, current.joint_velocity, current.model_configuration, &current.real_model));
  ASSERT_TRUE(control.computeControl(current, target, kStep).valid);
  EXPECT_DOUBLE_EQ(control.diagnostics().alpha, 1.0);
  EXPECT_NEAR(control.diagnostics().nominal_dq_next[0], 0.02, 1e-12);
  EXPECT_NEAR(control.diagnostics().bidirectional_torque[0], 0.2, 1e-12);
  EXPECT_NEAR(control.diagnostics().nominal_bidirectional_torque_applied[0], 0.04, 1e-12);
}

TEST(OrientationControlTest, MonitorsOrientationWithoutAbsoluteAttitudePd) {
  RotatingModel model;
  auto p = parameters();
  clearTracking(&p);
  GrindingEnergyFlowControl control;
  ControlInput input;
  ControlTarget target;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity,
                            input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.configure(p, &model));
  ASSERT_TRUE(control.initialize(input, target));
  input.joint_position[5] = 0.2;
  input.joint_velocity[5] = 0.1;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity,
                            input.model_configuration, &input.real_model));
  auto out = control.computeControl(input, target, kStep);
  ASSERT_TRUE(out.valid);
  const auto& d = control.diagnostics();
  EXPECT_NEAR(d.orientation_error.z(), -std::sin(0.2), 1e-12);
  EXPECT_DOUBLE_EQ(d.orientation_torque[5], 0.0);
  EXPECT_DOUBLE_EQ(d.real_unscaled_potential, 0.0);
  EXPECT_DOUBLE_EQ(d.damping_power, 0.0);
}

TEST(OrientationControlTest, BothSidesRestoreActivationOrientationAndAccountEnergy) {
  RotatingModel model;
  auto p = parameters();
  clearTracking(&p);
  p.cartesian_tracking_enabled = true;
  p.nominal_orientation_stiffness = 4.0;
  p.nominal_orientation_damping = 0.5;
  p.real_orientation_stiffness = 4.0;
  p.real_orientation_damping = 0.5;
  GrindingEnergyFlowControl control;
  ControlInput input;
  ControlTarget target;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity,
                            input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.configure(p, &model));
  ASSERT_TRUE(control.initialize(input, target));
  input.external_moment.z() = 2.0;
  ASSERT_TRUE(control.computeControl(input, target, kStep).valid);
  input.external_moment.setZero();
  input.joint_position[5] = 0.2;
  input.joint_velocity[5] = 0.1;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity,
                            input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.computeControl(input, target, kStep).valid);
  const auto& d = control.diagnostics();
  EXPECT_LT(d.nominal_orientation_error.z(), 0.0);
  EXPECT_LT(d.nominal_control_torque[5], 0.0);
  EXPECT_LT(d.orientation_torque[5], 0.0);
  EXPECT_NEAR(d.real_unscaled_potential, 4.0 * (1.0 - std::cos(0.2)), 1e-12);
  EXPECT_GT(d.nominal_unscaled_potential, 0.0);
}

TEST(OrientationControlTest, ExternalMomentDrivesNominalAngularDynamics) {
  RotatingModel model;
  auto p = parameters();
  clearTracking(&p);
  p.cartesian_tracking_enabled = true;
  GrindingEnergyFlowControl control;
  ControlInput input;
  ControlTarget target;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity,
                            input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.configure(p, &model));
  ASSERT_TRUE(control.initialize(input, target));
  input.external_moment.z() = 2.0;
  ASSERT_TRUE(control.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(control.state().nominal.joint_velocity[5], 0.002, 1e-12);
  EXPECT_NEAR(control.diagnostics().external_joint_torque[5], 2.0, 1e-12);
}

TEST(OrientationControlTest, RotationDoesNotAddAbsoluteSpringPower) {
  RotatingModel model;
  auto p = parameters();
  clearTracking(&p);
  p.spring_power_limit = 0.01;
  p.tank_initial_energy = p.tank_lower_bound;
  GrindingEnergyFlowControl control;
  ControlInput input;
  ControlTarget target;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity,
                            input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.configure(p, &model));
  ASSERT_TRUE(control.initialize(input, target));
  input.joint_position[5] = 0.2;
  input.joint_velocity[5] = -0.5;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity,
                            input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(control.diagnostics().alpha, 1.0, 1e-12);
  EXPECT_DOUBLE_EQ(control.diagnostics().task_power_unscaled, 0.0);
  EXPECT_DOUBLE_EQ(control.diagnostics().gamma, 1.0);
}

TEST(OrientationControlTest, NullspaceProjectionProtectsAngularTask) {
  RotatingModel model;
  auto p = parameters();
  clearTracking(&p);
  p.cartesian_tracking_enabled = true;
  p.nullspace_stiffness = 10.0 * Matrix7d::Identity();
  GrindingEnergyFlowControl control;
  ControlInput input;
  ControlTarget target;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity,
                            input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.configure(p, &model));
  ASSERT_TRUE(control.initialize(input, target));
  input.joint_position[5] = 0.2;
  ASSERT_TRUE(model.compute(input.joint_position, input.joint_velocity,
                            input.model_configuration, &input.real_model));
  ASSERT_TRUE(control.computeControl(input, target, kStep).valid);
  EXPECT_LT(std::abs(control.diagnostics().nullspace_torque[5]), 0.001);
  EXPECT_DOUBLE_EQ(control.diagnostics().orientation_torque[5], 0.0);
}

TEST_F(GrindingControlTest, RequiresInitializationAndCompleteExperimentSettings) {
  EXPECT_EQ(controller.computeControl(sample(), target, kStep).status,
            AlgorithmStatus::kNotInitialized);
  EXPECT_FALSE(controller.configure(GrindingEnergyFlowParameters{}, &provider));
  EXPECT_FALSE(controller.initialize(sample(), target));
  EXPECT_FALSE(controller.configure(p, nullptr));
  double GrindingEnergyFlowParameters::* required[] = {
      &GrindingEnergyFlowParameters::rho_min,
      &GrindingEnergyFlowParameters::maximum_real_energy,
      &GrindingEnergyFlowParameters::compensation_energy_budget,
      &GrindingEnergyFlowParameters::spring_power_limit,
      &GrindingEnergyFlowParameters::motion_power_limit,
      &GrindingEnergyFlowParameters::beta_max};
  for (auto field : required) {
    auto candidate = p;
    candidate.*field = kUnsetParameter;
    EXPECT_FALSE(controller.configure(candidate, &provider));
  }
}

TEST_F(GrindingControlTest, RejectsInvalidParametersRatherThanSilentlyRepairingThem) {
  auto bad = p;
  bad.tank_initial_energy = 0.0;
  EXPECT_FALSE(controller.configure(bad, &provider));
  bad = p;
  bad.tank_upper_bound = bad.tank_lower_bound;
  EXPECT_FALSE(controller.configure(bad, &provider));
  bad = p;
  bad.damping_recovery_ratio = 1.01;
  EXPECT_FALSE(controller.configure(bad, &provider));
  bad = p;
  bad.rho_min = 0.0;
  EXPECT_FALSE(controller.configure(bad, &provider));
  bad = p;
  bad.beta_max = 0.99;
  EXPECT_FALSE(controller.configure(bad, &provider));
  bad = p;
  bad.tracking_integral_limit[2] = -1.0;
  EXPECT_FALSE(controller.configure(bad, &provider));
  bad = p;
  bad.task_damping(0, 0) = -1.0;
  EXPECT_FALSE(controller.configure(bad, &provider));
  bad = p;
  bad.task_stiffness(0, 1) = 1.0;
  EXPECT_FALSE(controller.configure(bad, &provider));
  bad = p;
  bad.nullspace_projection_damping = std::numeric_limits<double>::infinity();
  EXPECT_FALSE(controller.configure(bad, &provider));
}

TEST_F(GrindingControlTest, EquilibriumHasZeroTorqueAndStableState) {
  ASSERT_TRUE(start());
  const auto before = controller.state();
  const auto output = controller.computeControl(sample(), target, kStep);
  ASSERT_TRUE(output.valid);
  EXPECT_EQ(output.status, AlgorithmStatus::kOk);
  EXPECT_DOUBLE_EQ(output.total_joint_torque.norm(), 0.0);
  EXPECT_DOUBLE_EQ(controller.diagnostics().alpha, 0.0);
  EXPECT_DOUBLE_EQ(controller.diagnostics().rho, 1.0);
  EXPECT_DOUBLE_EQ(controller.diagnostics().gamma, 1.0);
  EXPECT_DOUBLE_EQ(controller.diagnostics().beta, 1.0);
  sameState(before, controller.state());
}

TEST_F(GrindingControlTest, ThirdJointRemainsActiveForTranslation) {
  ASSERT_TRUE(start());
  target.position.z() = 0.01;
  const auto output = controller.computeControl(sample(), target, kStep);
  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(output.total_joint_torque[2], 1.0, 1.0e-12);
  EXPECT_GT(controller.state().nominal.joint_position[2], 0.0);
}

TEST_F(GrindingControlTest, ReferenceVelocityAndAccelerationDoNotAddFeedforward) {
  ASSERT_TRUE(start());
  target.velocity.setConstant(2.0);
  target.acceleration.setConstant(5.0);
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().auxiliary_torque.norm(), 0.0);
  EXPECT_DOUBLE_EQ(controller.diagnostics().nominal_control_torque.norm(), 0.0);
}

TEST_F(GrindingControlTest, NominalStepUsesMassAndCoriolisVectorWithoutAddingRealCompensation) {
  provider.mass(0, 0) = 2.0;
  provider.coriolis[0] = 0.5;
  ASSERT_TRUE(start());
  target.position.x() = 0.1;
  const auto output = controller.computeControl(sample(), target, kStep);
  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(controller.diagnostics().nominal_dq_next[0],
              kStep * (10.0 - 0.5) / (2.0 + kStep * 10.0), 1.0e-14);
  EXPECT_NEAR(output.total_joint_torque[0], 10.0, 1.0e-14);
}

TEST_F(GrindingControlTest, ReferencePowerIsObservedButExcludedFromTank) {
  ASSERT_TRUE(start());
  target.position.x() = 0.1;
  target.velocity.x() = 2.0;
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().reference_input_power, 20.0);
  EXPECT_DOUBLE_EQ(controller.diagnostics().tank_draw_power, 0.0);
  EXPECT_DOUBLE_EQ(controller.state().tank_energy, p.tank_initial_energy);
}

TEST_F(GrindingControlTest, IntermediateAlphaSplitsTheTwoFeedbackTorques) {
  ASSERT_TRUE(start());
  const auto output = controller.computeControl(disturbance(0.0, -0.1, 0.04), target, kStep);
  ASSERT_TRUE(output.valid);
  const auto& d = controller.diagnostics();
  EXPECT_NEAR(d.external_error_power_a, 0.004, 1.0e-14);
  EXPECT_NEAR(d.compensation_error_power_b, 0.01, 1.0e-14);
  EXPECT_NEAR(d.alpha, 0.4, 1.0e-12);
  EXPECT_NEAR(d.bidirectional_power, 0.0, 1.0e-14);
  EXPECT_NEAR(d.bidirectional_torque[0], 0.04, 1.0e-14);
  EXPECT_NEAR(output.total_joint_torque[0] - d.auxiliary_torque[0], 0.06, 1.0e-14);
  // External nominal torque 0.04 exactly balances reverse compensation 0.04.
  EXPECT_NEAR(d.nominal_dq_next[0], 0.0, 1.0e-14);
}

TEST_F(GrindingControlTest, AlphaRequiresBothPowersStrictlyAboveThreshold) {
  // This input yields A=0.004 W and B=0.01 W before any tank switching.
  p.alpha_power_a_min = 0.1 * 0.04;
  p.alpha_power_b_min = 0.005;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -0.1, 0.04), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().alpha, 0.0);
  EXPECT_NEAR(controller.diagnostics().bidirectional_power, 0.004, 1e-14);

  p.alpha_power_a_min = 0.003;
  p.alpha_power_b_min = 0.1 * 0.1;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -0.1, 0.04), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().alpha, 0.0);

  p.alpha_power_b_min = 0.009;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -0.1, 0.04), target, kStep).valid);
  EXPECT_NEAR(controller.diagnostics().alpha, 0.4, 1e-12);
}

TEST_F(GrindingControlTest, AlphaPowerThresholdsDoNotOverrideTankProtection) {
  p.alpha_power_a_min = 1.0;
  p.alpha_power_b_min = 1.0;
  p.tank_initial_energy = p.tank_lower_bound;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  EXPECT_TRUE(controller.diagnostics().tank_at_lower_bound);
  EXPECT_DOUBLE_EQ(controller.diagnostics().alpha, 1.0);
}

TEST_F(GrindingControlTest, RejectsInvalidAlphaPowerThresholds) {
  p.alpha_power_a_min = -0.001;
  EXPECT_FALSE(controller.configure(p, &provider));
  p.alpha_power_a_min = 0.0;
  p.alpha_power_b_min = std::numeric_limits<double>::quiet_NaN();
  EXPECT_FALSE(controller.configure(p, &provider));
}

TEST_F(GrindingControlTest, AlphaReachesOneWhenExternalErrorPowerExceedsCompensation) {
  ASSERT_TRUE(start());
  const auto output = controller.computeControl(disturbance(0.0, -0.1, 0.2), target, kStep);
  ASSERT_TRUE(output.valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().alpha, 1.0);
  EXPECT_NEAR((output.total_joint_torque - controller.diagnostics().auxiliary_torque).norm(),
              0.0, 1.0e-14);
  EXPECT_NEAR(controller.diagnostics().bidirectional_torque[0], 0.1, 1.0e-14);
}

TEST_F(GrindingControlTest, AlphaJumpToOneImplicitlyDampsSmallInertiaWithoutSignAlternation) {
  provider.mass(6, 6) = 0.0005;
  p.task_stiffness.setZero();
  p.task_damping.setZero();
  clearTracking(&p);
  p.tracking_velocity_gain(6, 6) = 2.0;
  p.tank_initial_energy = p.tank_lower_bound;
  initial_dq[6] = 0.1;
  ASSERT_TRUE(start());
  EXPECT_DOUBLE_EQ(controller.state().alpha, 0.0);
  Vector7d real_dq = Vector7d::Zero();
  real_dq[5] = 0.003;  // Make alpha's initial storage change draw, not recharge.
  auto input = sample(Vector7d::Zero(), real_dq);
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  ASSERT_DOUBLE_EQ(controller.diagnostics().alpha, 1.0);
  EXPECT_NEAR(controller.diagnostics().nominal_dq_next[6], 0.02, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().bidirectional_torque[6], 0.2, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().nominal_bidirectional_torque_applied[6], 0.04, 1.0e-12);
  double previous = controller.state().nominal.joint_velocity[6];
  for (int i = 0; i < 100; ++i) {
    ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
    ASSERT_DOUBLE_EQ(controller.diagnostics().alpha, 1.0);
    const double current = controller.state().nominal.joint_velocity[6];
    EXPECT_GE(current, 0.0);
    EXPECT_LE(current, previous);
    previous = current;
  }
  EXPECT_LT(previous, 1.0e-12);
}

TEST_F(GrindingControlTest, ZeroAlphaLeavesNominalTrackingVelocityFeedbackDisabled) {
  provider.mass(6, 6) = 0.0005;
  p.task_stiffness.setZero();
  p.task_damping.setZero();
  clearTracking(&p);
  p.tracking_velocity_gain(6, 6) = 2.0;
  initial_dq[6] = 0.1;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().alpha, 0.0);
  EXPECT_NEAR(controller.state().nominal.joint_velocity[6], 0.1, 1.0e-12);
  EXPECT_DOUBLE_EQ(controller.diagnostics().nominal_bidirectional_torque_applied.norm(), 0.0);
}

TEST_F(GrindingControlTest, NegativeBidirectionalPowerRechargesTank) {
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -0.1, -0.04), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_DOUBLE_EQ(d.alpha, 0.0);
  EXPECT_LT(d.bidirectional_power, 0.0);
  EXPECT_DOUBLE_EQ(d.bidirectional_draw_power, 0.0);
  EXPECT_NEAR(d.tank_recovery_power, -d.bidirectional_power, 1.0e-14);
  EXPECT_NEAR(d.tank_charge_power, -d.bidirectional_power, 1.0e-14);
  EXPECT_NEAR(d.tank_energy, p.tank_initial_energy - d.bidirectional_power * kStep, 1.0e-14);
}

TEST_F(GrindingControlTest, NegativeBidirectionalRecoveryAtFullTankIsClamped) {
  p.tank_initial_energy = p.tank_upper_bound;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -0.1, -0.04), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_GT(d.tank_recovery_power, 0.0);
  EXPECT_FALSE(d.tank_charge_switch);
  EXPECT_TRUE(d.tank_upper_clamped);
  EXPECT_DOUBLE_EQ(d.tank_energy, p.tank_upper_bound);
  EXPECT_LT(d.tank_clamp_energy_correction, 0.0);
}

TEST_F(GrindingControlTest, NonpositiveCompensatorPowerLeavesPositiveResidualForTank) {
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(disturbance(0.1, -0.1, 1.0), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_LT(d.compensation_error_power_b, 0.0);
  EXPECT_DOUBLE_EQ(d.alpha, 0.0);
  EXPECT_NEAR(d.bidirectional_draw_power, 0.1, 1.0e-14);
  EXPECT_NEAR(d.tank_energy, p.tank_initial_energy - 0.1 * kStep, 1.0e-14);
}

TEST_F(GrindingControlTest, ZeroCompensatorPowerDoesNotDivideByZero) {
  clearTracking(&p);
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -0.1, 1.0), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().compensation_error_power_b, 0.0);
  EXPECT_DOUBLE_EQ(controller.diagnostics().alpha, 0.0);
  EXPECT_GT(controller.diagnostics().bidirectional_draw_power, 0.0);
}

TEST_F(GrindingControlTest, LowerBoundOverridesAlphaAndHoldsRhoAtZeroTaskPower) {
  p.tank_initial_energy = p.tank_lower_bound;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_TRUE(d.tank_at_lower_bound);
  EXPECT_DOUBLE_EQ(d.alpha, 1.0);
  EXPECT_FALSE(d.stiffness_recovery_switch);
  EXPECT_DOUBLE_EQ(d.task_power, 0.0);
  EXPECT_DOUBLE_EQ(d.rho, d.rho_previous);
  EXPECT_FALSE(d.rho_energy_candidate_valid);
}

TEST_F(GrindingControlTest, NegativeSpringPowerAtLowerBoundAllowsRecoverySwitch) {
  p.tank_initial_energy = p.tank_lower_bound;
  initial_dq[0] = 0.1;
  target.position.x() = -0.1;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(initial_q, initial_dq), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_DOUBLE_EQ(d.alpha, 1.0);
  EXPECT_LT(d.task_power_preview, 0.0);
  EXPECT_TRUE(d.stiffness_recovery_switch);
  EXPECT_DOUBLE_EQ(d.rho, 1.0);
}

TEST_F(GrindingControlTest, LowerBoundGatesBookkeepingWithoutPretendingSpringTorqueIsZero) {
  p.tank_initial_energy = p.tank_lower_bound;
  initial_dq[0] = 0.1;
  target.position.x() = 0.1;
  ASSERT_TRUE(start());
  const auto output = controller.computeControl(sample(initial_q, initial_dq), target, kStep);
  ASSERT_TRUE(output.valid);
  const auto& d = controller.diagnostics();
  EXPECT_GT(d.task_power_preview, 0.0);
  EXPECT_FALSE(d.stiffness_recovery_switch);
  EXPECT_DOUBLE_EQ(d.task_power, 0.0);
  EXPECT_GT(d.gamma * d.task_power_unscaled, 0.0);
  EXPECT_GT(output.total_joint_torque[0], 0.0);
}

TEST_F(GrindingControlTest, CandidateRhoOneIsCheckedBeforeRestoringStiffness) {
  p.maximum_real_energy = 0.25;
  ASSERT_TRUE(start());
  target.position.x() = 0.1;
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_NEAR(d.real_energy_at_rho_one, 0.5, 1.0e-14);
  EXPECT_TRUE(d.rho_energy_candidate_valid);
  EXPECT_NEAR(d.rho, 0.5, 1.0e-14);
  EXPECT_NEAR(d.real_energy, p.maximum_real_energy, 1.0e-14);
  EXPECT_TRUE(d.real_energy_constraint_satisfied);
  EXPECT_TRUE(d.rho_within_bounds);
  EXPECT_LT(d.rho_change_power, 0.0);
  EXPECT_DOUBLE_EQ(d.rho_draw_power, 0.0);
  EXPECT_NEAR(d.tank_recovery_power, -d.rho_change_power, 1.0e-12);
  EXPECT_NEAR(d.tank_energy, p.tank_initial_energy - d.rho_change_energy, 1.0e-12);
}

TEST_F(GrindingControlTest, RhoCandidateBelowMinimumClampsAndReportsEnergyViolation) {
  p.maximum_real_energy = 0.01;
  p.rho_min = 0.2;
  ASSERT_TRUE(start());
  target.position.x() = 0.1;
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_TRUE(d.rho_energy_candidate_valid);
  EXPECT_NEAR(d.rho_energy_candidate, 0.02, 1.0e-14);
  EXPECT_NEAR(d.rho, p.rho_min, 1.0e-14);
  EXPECT_TRUE(d.rho_within_bounds);
  EXPECT_FALSE(d.real_energy_constraint_satisfied);
  EXPECT_NEAR(d.real_energy, 0.1, 1.0e-14);
}

TEST_F(GrindingControlTest, ReducedRhoDoesNotBypassCandidateEnergyCheckAndCanRecoverLater) {
  p.maximum_real_energy = 0.25;
  ASSERT_TRUE(start());
  target.position.x() = 0.1;
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  ASSERT_NEAR(controller.state().rho, 0.5, 1.0e-14);
  // Current energy at rho=0.5 is admissible, but rho=1 would exceed the cap.
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  EXPECT_NEAR(controller.state().rho, 0.5, 1.0e-14);
  EXPECT_GT(controller.diagnostics().real_energy_at_rho_one, p.maximum_real_energy);
  target.position.x() = 0.05;
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.state().rho, 1.0);
  EXPECT_FALSE(controller.diagnostics().rho_energy_candidate_valid);
  EXPECT_GT(controller.diagnostics().rho_draw_power, 0.0);
}

TEST_F(GrindingControlTest, NegativeRhoCandidateClampsAndReportsEnergyViolation) {
  p.maximum_real_energy = 0.1;
  p.compensation_energy_budget = 0.2;
  ASSERT_TRUE(start());
  target.position.x() = 0.1;
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_TRUE(d.rho_energy_candidate_valid);
  EXPECT_NEAR(d.rho_energy_candidate, -0.2, 1.0e-14);
  EXPECT_DOUBLE_EQ(d.rho, p.rho_min);
  EXPECT_TRUE(d.rho_within_bounds);
  EXPECT_FALSE(d.real_energy_constraint_satisfied);
  EXPECT_GT(d.real_energy, p.maximum_real_energy);
}

TEST_F(GrindingControlTest, KineticEnergyOverLimitCannotCreateNegativeStiffness) {
  p.maximum_real_energy = 0.1;
  p.compensation_energy_budget = 0.0;
  target.position.x() = 0.1;
  ASSERT_TRUE(start());
  Vector7d dq = Vector7d::Zero();
  dq[0] = 0.6;  // M=I: T_r = 0.18 J, already above E_max.
  ASSERT_TRUE(controller.computeControl(sample(Vector7d::Zero(), dq), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_NEAR(d.real_kinetic_energy, 0.18, 1.0e-14);
  EXPECT_NEAR(d.rho_energy_candidate, -0.16, 1.0e-14);
  EXPECT_DOUBLE_EQ(d.rho, p.rho_min);
  EXPECT_DOUBLE_EQ(controller.state().rho, p.rho_min);
  EXPECT_TRUE(d.rho_within_bounds);
  EXPECT_FALSE(d.real_energy_constraint_satisfied);
  EXPECT_NEAR(d.real_energy, 0.205, 1.0e-14);
}

TEST_F(GrindingControlTest, ZeroPotentialAvoidsUnusedDivisionButRejectsRequiredDivision) {
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  EXPECT_FALSE(controller.diagnostics().rho_energy_candidate_valid);
  p.maximum_real_energy = 0.1;
  p.compensation_energy_budget = 0.2;
  ASSERT_TRUE(start());
  const auto before = controller.state();
  const auto output = controller.computeControl(sample(), target, kStep);
  EXPECT_FALSE(output.valid);
  EXPECT_EQ(output.status, AlgorithmStatus::kInvalidRhoCalculation);
  sameState(before, controller.state());
}

TEST_F(GrindingControlTest, ParameterJumpsUseExactOrderedStorageChangesAndRecoverNegativeTerms) {
  p.maximum_real_energy = 1.0;
  ASSERT_TRUE(start());
  target.position.x() = 0.2;
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  ASSERT_NEAR(controller.state().rho, 0.5, 1.0e-14);
  ASSERT_TRUE(controller.computeControl(disturbance(0.05, -0.1, 10.0), target, kStep).valid);
  const auto& d = controller.diagnostics();
  ASSERT_DOUBLE_EQ(d.alpha, 1.0);
  ASSERT_GT(d.rho, d.rho_previous);
  ASSERT_LT(d.alpha_change_energy, 0.0);
  ASSERT_GT(d.rho_change_energy, 0.0);
  const double old_nominal = d.nominal_storage +
      (d.rho_previous - d.rho) * d.nominal_unscaled_potential;
  const double old_real = d.real_storage +
      (d.rho_previous - d.rho) * d.real_unscaled_potential;
  const double old_blended = (1.0 - d.alpha_previous) * old_nominal +
                             d.alpha_previous * old_real;
  EXPECT_NEAR(d.alpha_change_energy + d.rho_change_energy,
              d.blended_storage - old_blended, 1.0e-12);
  EXPECT_DOUBLE_EQ(d.alpha_draw_power, 0.0);
  EXPECT_NEAR(d.tank_draw_power, d.rho_change_energy / kStep, 1.0e-10);
  EXPECT_NEAR(d.tank_recovery_power, -d.alpha_change_energy / kStep, 1.0e-10);
  EXPECT_NEAR(d.tank_energy, d.tank_energy_before - d.alpha_change_energy - d.rho_change_energy, 1.0e-12);
}

TEST_F(GrindingControlTest, GammaLimitsSpringPowerWithoutRechargingTank) {
  initial_dq[0] = 1.0;
  target.position.x() = 0.1;
  p.spring_power_limit = 2.0;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(initial_q, initial_dq), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_NEAR(d.task_power_unscaled, 10.0, 1.0e-14);
  EXPECT_NEAR(d.gamma, 0.2, 1.0e-14);
  EXPECT_NEAR(d.gamma * d.task_power_unscaled, p.spring_power_limit, 1.0e-14);
  EXPECT_NEAR(d.gamma_dissipation_power, 8.0, 1.0e-14);
  EXPECT_DOUBLE_EQ(d.tank_energy, p.tank_initial_energy);
}

TEST_F(GrindingControlTest, NegativeSpringPowerKeepsGammaOne) {
  initial_dq[0] = 1.0;
  target.position.x() = -0.1;
  p.spring_power_limit = 0.0;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(initial_q, initial_dq), target, kStep).valid);
  EXPECT_LT(controller.diagnostics().task_power_unscaled, 0.0);
  EXPECT_DOUBLE_EQ(controller.diagnostics().gamma, 1.0);
  EXPECT_DOUBLE_EQ(controller.diagnostics().tank_energy, p.tank_initial_energy);
}

TEST_F(GrindingControlTest, GammaAndBetaUseAppliedRhoAndAppliedSpringPower) {
  initial_dq[0] = 1.0;
  target.position.x() = 0.2;
  p.maximum_real_energy = 1.5;
  p.task_damping.setIdentity();
  p.spring_power_limit = 4.0;
  p.motion_power_limit = 2.0;
  ASSERT_TRUE(start());
  const auto output = controller.computeControl(sample(initial_q, initial_dq), target, kStep);
  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(controller.diagnostics().rho, 0.5, 1.0e-14);
  EXPECT_NEAR(controller.diagnostics().gamma, 0.4, 1.0e-14);
  EXPECT_NEAR(controller.diagnostics().beta, 2.0, 1.0e-14);
  EXPECT_NEAR(output.total_joint_torque[0], 2.0, 1.0e-14);
}

TEST_F(GrindingControlTest, BetaSatisfiesPowerLimitWhenAvailableAndReleasesNextCycle) {
  initial_dq[0] = 1.0;
  target.position.x() = 0.1;
  p.task_damping.setIdentity();
  p.motion_power_limit = 2.0;
  ASSERT_TRUE(start());
  const auto input = sample(initial_q, initial_dq);
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(controller.diagnostics().beta_requested, 8.0, 1.0e-14);
  EXPECT_NEAR(controller.diagnostics().beta, 8.0, 1.0e-14);
  EXPECT_NEAR(controller.diagnostics().motion_power, 2.0, 1.0e-14);
  EXPECT_FALSE(controller.diagnostics().beta_saturated);
  EXPECT_TRUE(controller.diagnostics().motion_power_limit_satisfied);
  target.position.setZero();
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().beta, 1.0);
}

TEST_F(GrindingControlTest, BetaSaturationPreservesRequestedLawAndReportsUnmetPowerLimit) {
  initial_dq[0] = 1.0;
  target.position.x() = 0.1;
  p.task_damping.setIdentity();
  p.motion_power_limit = 2.0;
  p.beta_max = 3.0;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(initial_q, initial_dq), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().beta, 3.0);
  EXPECT_TRUE(controller.diagnostics().beta_saturated);
  EXPECT_NEAR(controller.diagnostics().motion_power, 7.0, 1.0e-14);
  EXPECT_FALSE(controller.diagnostics().motion_power_limit_satisfied);
}

TEST_F(GrindingControlTest, ZeroTaskDampingFallsBackToBetaCapWithoutNonfiniteOutput) {
  initial_dq[0] = 1.0;
  target.position.x() = 0.1;
  p.task_damping.setZero();
  p.motion_power_limit = 2.0;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(initial_q, initial_dq), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().beta, p.beta_max);
  EXPECT_TRUE(controller.diagnostics().beta_saturated);
  EXPECT_FALSE(controller.diagnostics().motion_power_limit_satisfied);
}

TEST_F(GrindingControlTest, NullMotionCompensatorPowerCannotBeRemovedByTaskDamping) {
  p.motion_power_limit = 0.1;
  ASSERT_TRUE(start());
  Vector7d q = Vector7d::Zero();
  Vector7d dq = Vector7d::Zero();
  q[6] = -1.0;
  dq[6] = 1.0;
  const auto output = controller.computeControl(sample(q, dq), target, kStep);
  ASSERT_TRUE(output.valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().dp.norm(), 0.0);
  EXPECT_NEAR(controller.diagnostics().motion_power, 1.0, 1.0e-14);
  EXPECT_DOUBLE_EQ(controller.diagnostics().beta, p.beta_max);
  EXPECT_FALSE(controller.diagnostics().motion_power_limit_satisfied);
  EXPECT_NEAR(output.total_joint_torque[6], 1.0, 1.0e-14);
}

TEST_F(GrindingControlTest, OneStepBelowLowerBoundIsKeptAndUsedNextCycle) {
  p.task_stiffness.setZero();
  p.task_damping.setZero();
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -std::sqrt(0.9), 2.0), target, kStep).valid);
  EXPECT_NEAR(controller.state().tank_energy, 0.05, 1.0e-12);
  EXPECT_TRUE(controller.diagnostics().tank_below_lower_bound);
  EXPECT_FALSE(controller.diagnostics().tank_zero_clamped);
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -0.1, -10.0), target, kStep).valid);
  EXPECT_TRUE(controller.diagnostics().tank_at_lower_bound);
  EXPECT_DOUBLE_EQ(controller.diagnostics().alpha, 1.0);
}

TEST_F(GrindingControlTest, NegativeTankEnergyIsZeroedAndCanRechargeWithoutDividingByState) {
  p.task_stiffness.setZero();
  p.damping_recovery_ratio = 1.0;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -2.0, 3.0), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_LT(d.tank_energy_unclamped, 0.0);
  EXPECT_TRUE(d.tank_zero_clamped);
  EXPECT_DOUBLE_EQ(d.tank_energy, 0.0);
  EXPECT_NEAR(d.tank_clamp_energy_correction, -d.tank_energy_unclamped, 1.0e-14);
  ASSERT_TRUE(controller.computeControl(disturbance(0.0, -0.1, 0.0), target, kStep).valid);
  EXPECT_DOUBLE_EQ(controller.diagnostics().alpha, 1.0);
  EXPECT_GT(controller.state().tank_energy, 0.0);
  EXPECT_NEAR(controller.diagnostics().tank_charge_power, 0.1, 1.0e-14);
}

TEST_F(GrindingControlTest, DampingRecoveryUsesSigmaAndClampsUpperOvershoot) {
  p.task_stiffness.setZero();
  p.task_damping = 1000.0 * Matrix3d::Identity();
  p.damping_recovery_ratio = 0.5;
  initial_dq[0] = 10.0;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(initial_q, initial_dq), target, kStep).valid);
  const auto& d = controller.diagnostics();
  EXPECT_NEAR(d.tank_charge_power, 50000.0, 1.0e-10);
  EXPECT_TRUE(d.tank_upper_clamped);
  EXPECT_DOUBLE_EQ(d.tank_energy, p.tank_upper_bound);
  EXPECT_LT(d.tank_clamp_energy_correction, 0.0);
}

TEST_F(GrindingControlTest, FullTankDisablesDampingRecharge) {
  p.tank_initial_energy = p.tank_upper_bound;
  p.damping_recovery_ratio = 1.0;
  p.task_stiffness.setZero();
  initial_dq[0] = 1.0;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(initial_q, initial_dq), target, kStep).valid);
  EXPECT_GT(controller.diagnostics().damping_power, 0.0);
  EXPECT_FALSE(controller.diagnostics().tank_charge_switch);
  EXPECT_DOUBLE_EQ(controller.diagnostics().tank_charge_power, 0.0);
  EXPECT_DOUBLE_EQ(controller.state().tank_energy, p.tank_upper_bound);
}

TEST_F(GrindingControlTest, TrackingGainsUpdateAndIntegralCanBeClampedAndReset) {
  clearTracking(&p);
  p.tracking_integral_limit.setConstant(0.00015);
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.setTrackingGains(Vector7d::Zero(), Vector7d::Zero(), Vector7d::Ones()));
  const auto input = disturbance(0.1, 0.0, 0.0);
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(controller.diagnostics().compensation_torque[0], -0.0001, 1.0e-14);
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(controller.diagnostics().compensation_torque[0], -0.00015, 1.0e-14);
  controller.resetTrackingIntegral();
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(controller.diagnostics().compensation_torque[0], -0.0001, 1.0e-14);
  EXPECT_FALSE(controller.setTrackingGains(Vector7d::Constant(-1.0), Vector7d::Zero(), Vector7d::Zero()));
  EXPECT_FALSE(controller.setTrackingGains(Vector7d::Zero(), Vector7d::Constant(kUnsetParameter), Vector7d::Zero()));
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(controller.diagnostics().compensation_torque[0], -0.00015, 1.0e-14);
  EXPECT_TRUE(controller.diagnostics().tracking_integral_gain.isApprox(Vector7d::Ones()));
}

TEST_F(GrindingControlTest, OnlineTaskGainsChangePotentialAndRejectInvalidUpdate) {
  p.task_stiffness.setIdentity();
  p.task_damping.setIdentity();
  target.position.x() = 0.1;
  ASSERT_TRUE(start());
  const auto input = sample(initial_q, initial_dq);
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  const double original_potential = controller.diagnostics().real_unscaled_potential;
  ASSERT_TRUE(controller.setControlGains(Vector7d::Zero(), Vector7d::Zero(),
      Vector7d::Zero(), Vector3d::Constant(2.0), Vector3d::Constant(3.0)));
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(controller.diagnostics().real_unscaled_potential,
              2.0 * original_potential, 1.0e-12);
  EXPECT_FALSE(controller.setControlGains(Vector7d::Ones(), Vector7d::Ones(),
      Vector7d::Ones(), Vector3d::Constant(-1.0), Vector3d::Ones()));
  ASSERT_TRUE(controller.computeControl(input, target, kStep).valid);
  EXPECT_NEAR(controller.diagnostics().real_unscaled_potential,
              2.0 * original_potential, 1.0e-12);
}

TEST_F(GrindingControlTest, ImplicitTaskDampingRemainsStableAboveExplicitEulerLimit) {
  p.task_stiffness.setZero();
  p.task_damping = 5000.0 * Matrix3d::Identity();
  clearTracking(&p);
  initial_dq[0] = 1.0;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(initial_q, initial_dq), target, kStep).valid);
  EXPECT_NEAR(controller.diagnostics().nominal_dq_next[0], 1.0 / 6.0, 1.0e-14);
  EXPECT_NEAR(controller.diagnostics().nominal_q_next[0], kStep / 6.0, 1.0e-14);
}

TEST_F(GrindingControlTest, ThreeDimensionalNullspaceRestoresAllFourRedundantJoints) {
  p.task_stiffness.setZero();
  p.task_damping.setZero();
  clearTracking(&p);
  p.nullspace_stiffness = 20.0 * Matrix7d::Identity();
  ASSERT_TRUE(start());
  Vector7d q = Vector7d::Zero();
  q.tail<4>().setConstant(0.1);
  const auto output = controller.computeControl(sample(q), target, kStep);
  ASSERT_TRUE(output.valid);
  EXPECT_NEAR(output.total_joint_torque.head<3>().norm(), 0.0, 1.0e-14);
  for (int joint = 3; joint < 7; ++joint) {
    EXPECT_NEAR(output.total_joint_torque[joint], -2.0, 1.0e-14);
  }
  EXPECT_NEAR(controller.diagnostics().nullspace_task_leakage.norm(), 0.0, 1.0e-14);
}

TEST_F(GrindingControlTest, CoupledMassAndJacobianUseDynamicallyConsistentProjection) {
  provider.mass.diagonal() << 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0;
  provider.mass(0, 3) = provider.mass(3, 0) = 0.2;
  provider.jacobian.rightCols<4>() << 0.2, -0.1, 0.1, 0.3,
                                     -0.1, 0.2, 0.1, -0.2,
                                     0.1, 0.1, -0.2, 0.2;
  p.task_stiffness.setZero();
  p.task_damping.setZero();
  clearTracking(&p);
  p.nullspace_stiffness = 20.0 * Matrix7d::Identity();
  p.nullspace_projection_damping = 1.0e-8;
  ASSERT_TRUE(start());
  Vector7d q = Vector7d::Zero();
  q[6] = 0.1;
  const auto output = controller.computeControl(sample(q), target, kStep);
  ASSERT_TRUE(output.valid);
  EXPECT_GT(output.total_joint_torque.norm(), 0.1);
  const Vector3d acceleration = provider.jacobian * provider.mass.llt().solve(output.total_joint_torque);
  EXPECT_LT(acceleration.norm(), 1.0e-12);
  EXPECT_TRUE(acceleration.isApprox(controller.diagnostics().nullspace_task_leakage, 1.0e-12));
}

TEST_F(GrindingControlTest, NominalNullspaceDampingIsImplicitAndDoesNotChargeTank) {
  p.task_stiffness.setZero();
  p.task_damping.setZero();
  clearTracking(&p);
  p.nullspace_damping(6, 6) = 1000.0;
  p.damping_recovery_ratio = 1.0;
  initial_dq[6] = 1.0;
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(initial_q, initial_dq), target, kStep).valid);
  EXPECT_NEAR(controller.state().nominal.joint_velocity[6], 0.5, 1.0e-14);
  EXPECT_NEAR(controller.diagnostics().nullspace_power, -1000.0, 1.0e-12);
  EXPECT_NEAR(controller.diagnostics().nominal_nullspace_power, -1000.0, 1.0e-12);
  EXPECT_DOUBLE_EQ(controller.diagnostics().tank_charge_power, 0.0);
  EXPECT_DOUBLE_EQ(controller.state().tank_energy, p.tank_initial_energy);
}

TEST_F(GrindingControlTest, RankDeficientTaskStillProducesFiniteNullspaceControl) {
  provider.jacobian.row(2).setZero();
  p.nullspace_stiffness = 20.0 * Matrix7d::Identity();
  p.nullspace_damping = 6.0 * Matrix7d::Identity();
  ASSERT_TRUE(start());
  const auto output = controller.computeControl(sample(Vector7d::Constant(0.01)), target, kStep);
  ASSERT_TRUE(output.valid);
  EXPECT_TRUE(output.total_joint_torque.allFinite());
  EXPECT_TRUE(controller.state().nominal.joint_velocity.allFinite());
}

TEST_F(GrindingControlTest, DiagnosticsKeepPreIntegrationStateSeparateFromNextState) {
  ASSERT_TRUE(start());
  target.position.x() = 0.01;
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  const auto first = controller.diagnostics();
  EXPECT_DOUBLE_EQ(first.nominal_q[0], 0.0);
  EXPECT_DOUBLE_EQ(first.p_n[0], 0.0);
  EXPECT_GT(first.nominal_q_next[0], 0.0);
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  const auto& next = controller.diagnostics();
  EXPECT_DOUBLE_EQ(next.nominal_q[0], first.nominal_q_next[0]);
  EXPECT_DOUBLE_EQ(next.nominal_dq[0], first.nominal_dq_next[0]);
  EXPECT_DOUBLE_EQ(next.p_n[0], next.nominal_q[0]);
  EXPECT_DOUBLE_EQ(next.dp_n[0], next.nominal_dq[0]);
}

TEST_F(GrindingControlTest, InvalidInputsAndPeriodsDoNotCommitState) {
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  const auto before = controller.state();
  const auto input = sample();
  for (double h : {0.0, -kStep, 0.101, kUnsetParameter,
                   std::numeric_limits<double>::infinity()}) {
    const auto output = controller.computeControl(input, target, h);
    EXPECT_FALSE(output.valid);
    EXPECT_EQ(output.status, AlgorithmStatus::kInvalidInput);
    sameState(before, controller.state());
  }
  auto bad_input = input;
  bad_input.external_force[1] = kUnsetParameter;
  EXPECT_EQ(controller.computeControl(bad_input, target, kStep).status, AlgorithmStatus::kInvalidInput);
  auto bad_target = target;
  bad_target.acceleration[0] = kUnsetParameter;
  EXPECT_EQ(controller.computeControl(input, bad_target, kStep).status, AlgorithmStatus::kInvalidInput);
  sameState(before, controller.state());
}

TEST_F(GrindingControlTest, InvalidRealMassIsRejectedAndLastValidDiagnosticsRemain) {
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  const auto before = controller.state();
  const auto previous = controller.diagnostics();
  auto bad = sample();
  bad.real_model.mass(0, 0) = -1.0;
  EXPECT_EQ(controller.computeControl(bad, target, kStep).status, AlgorithmStatus::kInvalidModel);
  bad = sample();
  bad.real_model.mass(0, 0) = 0.0;
  EXPECT_EQ(controller.computeControl(bad, target, kStep).status, AlgorithmStatus::kInvalidModel);
  bad = sample();
  bad.real_model.mass(0, 1) = 0.1;
  EXPECT_EQ(controller.computeControl(bad, target, kStep).status, AlgorithmStatus::kInvalidModel);
  sameState(before, controller.state());
  EXPECT_DOUBLE_EQ(controller.diagnostics().tank_energy, previous.tank_energy);
  EXPECT_TRUE(controller.diagnostics().nominal_q_next.isApprox(previous.nominal_q_next, 0.0));
}

TEST_F(GrindingControlTest, NominalProviderFailuresAndExceptionsDoNotCommitState) {
  ASSERT_TRUE(start());
  const auto before = controller.state();
  const auto input = sample();
  provider.fail = true;
  EXPECT_EQ(controller.computeControl(input, target, kStep).status, AlgorithmStatus::kInvalidModel);
  provider.fail = false;
  provider.throw_error = true;
  EXPECT_EQ(controller.computeControl(input, target, kStep).status, AlgorithmStatus::kInvalidModel);
  provider.throw_error = false;
  provider.mass(0, 0) = -1.0;
  EXPECT_EQ(controller.computeControl(input, target, kStep).status, AlgorithmStatus::kInvalidModel);
  sameState(before, controller.state());
}

TEST_F(GrindingControlTest, LateNumericalFailureRollsBackIntegralTankAndNominalStateTogether) {
  clearTracking(&p);
  p.nullspace_stiffness(6, 6) = std::numeric_limits<double>::max();
  ASSERT_TRUE(start());
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  const auto before = controller.state();
  Vector7d q = Vector7d::Zero();
  q[6] = 2.0;
  EXPECT_FALSE(controller.computeControl(sample(q), target, kStep).valid);
  sameState(before, controller.state());
  EXPECT_DOUBLE_EQ(controller.diagnostics().tracking_error_integral.norm(), 0.0);
  ASSERT_TRUE(controller.computeControl(sample(), target, kStep).valid);
  sameState(before, controller.state());
}

TEST_F(GrindingControlTest, FailedReinitializationDisablesSteppingUntilSuccessfulRestart) {
  ASSERT_TRUE(start());
  auto bad = sample();
  bad.real_model.mass.setZero();
  EXPECT_FALSE(controller.initialize(bad, target));
  EXPECT_EQ(controller.computeControl(sample(), target, kStep).status, AlgorithmStatus::kNotInitialized);
  ASSERT_TRUE(controller.initialize(sample(), target));
  EXPECT_TRUE(controller.computeControl(sample(), target, kStep).valid);
}

TEST_F(GrindingControlTest, ClosedLoopLinearPlantConvergesOverThousandsOfCycles) {
  ASSERT_TRUE(start());
  target.position = Vector3d(0.03, -0.02, 0.01);
  Vector7d q = Vector7d::Zero();
  Vector7d dq = Vector7d::Zero();
  for (int step = 0; step < 5000; ++step) {
    const auto output = controller.computeControl(sample(q, dq), target, kStep);
    ASSERT_TRUE(output.valid) << "step " << step;
    dq += kStep * output.total_joint_torque;
    q += kStep * dq;
    ASSERT_TRUE(q.allFinite() && dq.allFinite());
  }
  EXPECT_LT((q.head<3>() - target.position).norm(), 1.0e-5);
  EXPECT_LT((controller.state().nominal.joint_position.head<3>() - target.position).norm(), 1.0e-5);
  EXPECT_LT(dq.norm(), 1.0e-4);
  EXPECT_DOUBLE_EQ(q.tail<4>().norm(), 0.0);
}

}  // namespace
}  // namespace grinding_experiment

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
