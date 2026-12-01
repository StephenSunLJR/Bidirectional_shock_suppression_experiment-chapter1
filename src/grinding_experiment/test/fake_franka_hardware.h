#pragma once

#include <array>
#include <franka_hw/franka_model_interface.h>
#include <franka_hw/franka_state_interface.h>
#include <hardware_interface/joint_command_interface.h>
#include <hardware_interface/robot_hw.h>
#include <Eigen/Geometry>

namespace grinding_experiment::test {

// Deterministic linear model for interface tests; not Panda contact dynamics.
class FakeModel : public franka_hw::ModelBase {
 public:
  double yaw{0.0};
  bool orientation_joint{false};
  bool valid{true};
  std::array<double, 16> pose(franka::Frame, const std::array<double, 7>& q,
      const std::array<double, 16>&, const std::array<double, 16>&) const override {
    Eigen::Matrix4d transform = Eigen::Matrix4d::Identity();
    transform.topLeftCorner<3,3>() = Eigen::AngleAxisd(
        yaw + (orientation_joint ? q[5] : 0.0), Eigen::Vector3d::UnitZ()).toRotationMatrix();
    transform.topRightCorner<3,1>() = Eigen::Map<const Eigen::Matrix<double,7,1>>(q.data()).head<3>() + Eigen::Vector3d(0.4, 0, 0.4);
    std::array<double,16> result{};
    Eigen::Map<Eigen::Matrix4d>(result.data()) = transform;
    return result;
  }
  std::array<double,42> zeroJacobian(franka::Frame, const std::array<double,7>&,
      const std::array<double,16>&, const std::array<double,16>&) const override {
    std::array<double,42> result{};
    Eigen::Map<Eigen::Matrix<double,6,7>> jacobian(result.data());
    jacobian.setZero();
    jacobian.topLeftCorner<3,3>().setIdentity();
    if (orientation_joint) jacobian(5, 5) = 1.0;
    return result;
  }
  std::array<double,42> bodyJacobian(franka::Frame frame, const std::array<double,7>& q,
      const std::array<double,16>& a, const std::array<double,16>& b) const override {
    return zeroJacobian(frame, q, a, b);
  }
  std::array<double,49> mass(const std::array<double,7>&, const std::array<double,9>&,
      double, const std::array<double,3>&) const override {
    std::array<double,49> result{};
    Eigen::Map<Eigen::Matrix<double,7,7>>(result.data()).setIdentity();
    if (!valid) result[0] = -1;
    return result;
  }
  std::array<double,7> coriolis(const std::array<double,7>&, const std::array<double,7>&,
      const std::array<double,9>&, double, const std::array<double,3>&) const override { return {}; }
  std::array<double,7> gravity(const std::array<double,7>&, double,
      const std::array<double,3>&, const std::array<double,3>&) const override { return {}; }
};

class FakeFrankaHardware : public hardware_interface::RobotHW {
 public:
  FakeModel model;
  franka::RobotState state{};
  std::array<double,7> commands{};
  franka_hw::FrankaModelInterface models;
  franka_hw::FrankaStateInterface states;
  hardware_interface::EffortJointInterface efforts;

  explicit FakeFrankaHardware(const std::string& arm_id = "panda") {
    Eigen::Map<Eigen::Matrix4d>(state.F_T_EE.data()).setIdentity();
    Eigen::Map<Eigen::Matrix4d>(state.EE_T_K.data()).setIdentity();
    models.registerHandle(franka_hw::FrankaModelHandle(arm_id + "_model", model, state));
    states.registerHandle(franka_hw::FrankaStateHandle(arm_id + "_robot", state));
    for (std::size_t i = 0; i < 7; ++i) {
      hardware_interface::JointStateHandle joint(arm_id + "_joint" + std::to_string(i+1),
          &state.q[i], &state.dq[i], &state.tau_J[i]);
      efforts.registerHandle(hardware_interface::JointHandle(joint, &commands[i]));
    }
    registerInterface(&models);
    registerInterface(&states);
    registerInterface(&efforts);
    refreshPose();
  }
  void refreshPose() {
    state.O_T_EE = model.pose(franka::Frame::kEndEffector, state.q, state.F_T_EE, state.EE_T_K);
  }
  void step(double h, const Eigen::Vector3d& external_force = Eigen::Vector3d::Zero()) {
    for (std::size_t i = 0; i < 7; ++i) {
      const double external = i < 3 ? external_force[i] : 0;
      state.tau_J_d[i] = state.tau_J[i] = commands[i];
      state.tau_ext_hat_filtered[i] = external;
      state.dq[i] += h * (commands[i] + external);
      state.q[i] += h * state.dq[i];
    }
    refreshPose();
  }
};

}  // namespace grinding_experiment::test
