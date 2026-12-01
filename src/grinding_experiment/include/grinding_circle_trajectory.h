#pragma once
#include <algorithm>
#include <cmath>
#include <Eigen/Core>
#include "linear_cartesian_trajectory.h"

namespace grinding_experiment {
// Circle starts at origin; its centre is origin - [radius,0,0].
// Quintic angular-speed ramps have zero acceleration/jerk at their endpoints.
class GrindingCircleTrajectory {
 public:
  bool configure(double radius, double speed, int turns, double ramp) {
    configured_ = active_ = completed_ = false;
    constexpr double pi = 3.14159265358979323846;
    if (!std::isfinite(radius) || !std::isfinite(speed) || !std::isfinite(ramp) ||
        radius <= 0 || speed <= 0 || turns <= 0 || ramp <= 0) return false;
    radius_ = radius; omega_ = speed / radius; ramp_ = ramp;
    angle_total_ = 2*pi*turns;
    plateau_ = angle_total_ / omega_ - ramp_; // both ramps contribute omega*ramp
    if (!std::isfinite(omega_) || !std::isfinite(plateau_) || plateau_ < 0) return false;
    total_ = 2*ramp_ + plateau_;
    configured_ = std::isfinite(total_);
    return configured_;
  }
  bool start(const Eigen::Vector3d& origin) {
    if (!configured_ || !origin.allFinite()) return false;
    origin_=origin; elapsed_=0; active_=true; completed_=false; return true;
  }
  bool update(double dt, CartesianTrajectoryPoint* point) {
    if (!active_ || !point || !std::isfinite(dt) || dt <= 0 || dt > .1) return false;
    const double t=std::min(elapsed_+dt,total_);
    double angle, rate, acceleration;
    if (t < ramp_) {
      const double u=t/ramp_;
      const double f=u*u*u*(10+u*(-15+6*u));
      const double I=u*u*u*u*(2.5+u*(-3+u));
      const double fp=30*u*u*(1-u)*(1-u);
      angle=omega_*ramp_*I; rate=omega_*f; acceleration=omega_*fp/ramp_;
    } else if(t < ramp_+plateau_) {
      angle=omega_*(.5*ramp_+t-ramp_); rate=omega_; acceleration=0;
    } else if(t < total_) {
      const double u=(t-ramp_-plateau_)/ramp_;
      const double f=u*u*u*(10+u*(-15+6*u));
      const double I=u*u*u*u*(2.5+u*(-3+u));
      const double fp=30*u*u*(1-u)*(1-u);
      angle=omega_*(.5*ramp_+plateau_+ramp_*(u-I)); rate=omega_*(1-f); acceleration=-omega_*fp/ramp_;
    } else { angle=angle_total_; rate=0; acceleration=0; }
    const double c=std::cos(angle), s=std::sin(angle);
    CartesianTrajectoryPoint candidate;
    candidate.position=origin_+Eigen::Vector3d(radius_*(c-1),radius_*s,0);
    candidate.velocity=Eigen::Vector3d(-radius_*s*rate,radius_*c*rate,0);
    candidate.acceleration=Eigen::Vector3d(-radius_*(c*rate*rate+s*acceleration),radius_*(-s*rate*rate+c*acceleration),0);
    if (!candidate.position.allFinite() || !candidate.velocity.allFinite() || !candidate.acceleration.allFinite()) return false;
    *point=candidate; elapsed_=t;
    if(t>=total_) {active_=false; completed_=true; point->position=origin_; point->velocity.setZero(); point->acceleration.setZero();}
    return true;
  }
  bool active() const {return active_;}
  bool completed() const {return completed_;}
  double totalDuration() const {return total_;}
  double elapsed() const {return elapsed_;}
 private:
  Eigen::Vector3d origin_{Eigen::Vector3d::Zero()};
  double radius_{0},omega_{0},ramp_{0},plateau_{0},total_{0},elapsed_{0},angle_total_{0};
  bool configured_{false},active_{false},completed_{false};
};
}
