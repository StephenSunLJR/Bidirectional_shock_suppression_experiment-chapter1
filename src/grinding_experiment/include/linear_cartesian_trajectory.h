#pragma once

#include <algorithm>
#include <cmath>
#include <Eigen/Core>

namespace grinding_experiment {

struct CartesianTrajectoryPoint {
  Eigen::Vector3d position{Eigen::Vector3d::Zero()};
  Eigen::Vector3d velocity{Eigen::Vector3d::Zero()};
  Eigen::Vector3d acceleration{Eigen::Vector3d::Zero()};
};

// A straight spatial segment with a shared, rest-to-rest quintic time law.
class LinearCartesianTrajectory {
 public:
  LinearCartesianTrajectory(const Eigen::Vector3d& max_acceleration,
                            const Eigen::Vector3d& max_jerk)
      : max_acceleration_(max_acceleration), max_jerk_(max_jerk) {}

  bool start(const CartesianTrajectoryPoint& current, const Eigen::Vector3d& target,
             const Eigen::Vector3d& max_velocity) {
    if (!current.position.allFinite() || !current.velocity.allFinite() ||
        !current.acceleration.allFinite() || !target.allFinite() ||
        !max_velocity.allFinite() || !max_acceleration_.allFinite() || !max_jerk_.allFinite() ||
        (max_velocity.array() <= 0).any() || (max_acceleration_.array() <= 0).any() ||
        (max_jerk_.array() <= 0).any() || current.velocity.norm() > 1e-9 ||
        current.acceleration.norm() > 1e-9) return false;
    start_ = current.position;
    delta_ = target - start_;
    if (!delta_.allFinite()) return false;
    duration_ = 0.0;
    elapsed_ = 0.0;
    for (int i = 0; i < 3; ++i) {
      const double distance = std::abs(delta_[i]);
      duration_ = std::max({duration_, 1.875 * distance / max_velocity[i],
                            std::sqrt((10.0 / std::sqrt(3.0)) * distance / max_acceleration_[i]),
                            std::cbrt(60.0 * distance / max_jerk_[i])});
    }
    if (!std::isfinite(duration_)) return false;
    active_ = duration_ > 0.0;
    return true;
  }

  bool update(double period, CartesianTrajectoryPoint* point, bool* finished) {
    if (!point || !finished || !std::isfinite(period) || period <= 0 || !active_) return false;
    elapsed_ = std::min(elapsed_ + period, duration_);
    const double u = elapsed_ / duration_;
    if (elapsed_ >= duration_) {
      point->position = start_ + delta_;
      point->velocity.setZero();
      point->acceleration.setZero();
      active_ = false;
    } else {
      const double u2 = u * u, u3 = u2 * u, u4 = u3 * u, u5 = u4 * u;
      point->position = start_ + delta_ * (10*u3 - 15*u4 + 6*u5);
      point->velocity = delta_ * ((30*u2 - 60*u3 + 30*u4) / duration_);
      point->acceleration = delta_ * ((60*u - 180*u2 + 120*u3) / (duration_ * duration_));
    }
    *finished = !active_;
    return point->position.allFinite() && point->velocity.allFinite() && point->acceleration.allFinite();
  }

  bool active() const { return active_; }

 private:
  Eigen::Vector3d max_acceleration_, max_jerk_, start_{Eigen::Vector3d::Zero()}, delta_{Eigen::Vector3d::Zero()};
  double duration_{0.0}, elapsed_{0.0};
  bool active_{false};
};
}  // namespace grinding_experiment
