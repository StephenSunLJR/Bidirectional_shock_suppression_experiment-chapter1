#pragma once

#include <string>

#include <Eigen/Core>
#include <ruckig/ruckig.hpp>

namespace variable_stiffness_controllers {

struct CartesianTrajectoryPoint {
  Eigen::Vector3d position{Eigen::Vector3d::Zero()};
  Eigen::Vector3d velocity{Eigen::Vector3d::Zero()};
  Eigen::Vector3d acceleration{Eigen::Vector3d::Zero()};
};

// Online 3-DoF position trajectory. The required planning inputs are the
// current reference state, fixed target point, and per-axis velocity limits.
// Acceleration and jerk limits are controller configuration parameters.
class RuckigCartesianTrajectory {
 public:
  RuckigCartesianTrajectory(double control_period,
                            const Eigen::Vector3d& max_acceleration,
                            const Eigen::Vector3d& max_jerk);

  bool start(const CartesianTrajectoryPoint& current_state,
             const Eigen::Vector3d& target_point,
             const Eigen::Vector3d& max_velocity,
             std::string* error = nullptr);
  bool update(CartesianTrajectoryPoint* point, bool* finished);
  bool active() const { return active_; }

 private:
  static constexpr std::size_t kDegreesOfFreedom = 3;
  ruckig::Ruckig<kDegreesOfFreedom, ruckig::StandardVector, false> ruckig_;
  ruckig::InputParameter<kDegreesOfFreedom> input_;
  ruckig::OutputParameter<kDegreesOfFreedom> output_;
  Eigen::Vector3d max_acceleration_{Eigen::Vector3d::Zero()};
  Eigen::Vector3d max_jerk_{Eigen::Vector3d::Zero()};
  Eigen::Vector3d target_point_{Eigen::Vector3d::Zero()};
  bool active_{false};
};

}  // namespace variable_stiffness_controllers
