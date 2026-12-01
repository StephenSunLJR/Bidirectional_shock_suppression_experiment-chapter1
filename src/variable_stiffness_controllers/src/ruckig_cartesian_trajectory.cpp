#include "ruckig_cartesian_trajectory.h"

#include <cmath>

namespace variable_stiffness_controllers {

RuckigCartesianTrajectory::RuckigCartesianTrajectory(
    double control_period, const Eigen::Vector3d& max_acceleration,
    const Eigen::Vector3d& max_jerk)
    : ruckig_(control_period),
      max_acceleration_(max_acceleration),
      max_jerk_(max_jerk) {}

bool RuckigCartesianTrajectory::start(
    const CartesianTrajectoryPoint& current_state,
    const Eigen::Vector3d& target_point,
    const Eigen::Vector3d& max_velocity, std::string* error) {
  const bool valid = current_state.position.allFinite() &&
                     current_state.velocity.allFinite() &&
                     current_state.acceleration.allFinite() &&
                     target_point.allFinite() &&
                     max_velocity.allFinite() &&
                     max_acceleration_.allFinite() && max_jerk_.allFinite() &&
                     (max_velocity.array() > 0.0).all() &&
                     (max_acceleration_.array() > 0.0).all() &&
                     (max_jerk_.array() > 0.0).all();
  if (!valid) {
    if (error != nullptr) {
      *error = "reference state and target must be finite, and all motion limits must be positive";
    }
    active_ = false;
    return false;
  }

  for (std::size_t i = 0; i < kDegreesOfFreedom; ++i) {
    input_.current_position[i] = current_state.position[static_cast<int>(i)];
    input_.current_velocity[i] = current_state.velocity[static_cast<int>(i)];
    input_.current_acceleration[i] =
        current_state.acceleration[static_cast<int>(i)];
    input_.target_position[i] = target_point[static_cast<int>(i)];
    input_.target_velocity[i] = 0.0;
    input_.target_acceleration[i] = 0.0;
    input_.max_velocity[i] = max_velocity[static_cast<int>(i)];
    input_.max_acceleration[i] = max_acceleration_[static_cast<int>(i)];
    input_.max_jerk[i] = max_jerk_[static_cast<int>(i)];
  }

  if (!ruckig_.validate_input(input_)) {
    if (error != nullptr) {
      *error = "Ruckig rejected the trajectory input";
    }
    active_ = false;
    return false;
  }
  ruckig_.reset();
  output_ = ruckig::OutputParameter<kDegreesOfFreedom>{};
  target_point_ = target_point;
  active_ = true;
  return true;
}

bool RuckigCartesianTrajectory::update(CartesianTrajectoryPoint* point,
                                       bool* finished) {
  if (point == nullptr || finished == nullptr || !active_) {
    return false;
  }
  const ruckig::Result result = ruckig_.update(input_, output_);
  if (result < 0) {
    active_ = false;
    return false;
  }
  for (std::size_t i = 0; i < kDegreesOfFreedom; ++i) {
    point->position[static_cast<int>(i)] = output_.new_position[i];
    point->velocity[static_cast<int>(i)] = output_.new_velocity[i];
    point->acceleration[static_cast<int>(i)] = output_.new_acceleration[i];
  }
  output_.pass_to_input(input_);
  *finished = result == ruckig::Result::Finished;
  if (*finished) {
    point->position = target_point_;
    point->velocity.setZero();
    point->acceleration.setZero();
    active_ = false;
  }
  return point->position.allFinite() && point->velocity.allFinite() &&
         point->acceleration.allFinite();
}

}  // namespace variable_stiffness_controllers
