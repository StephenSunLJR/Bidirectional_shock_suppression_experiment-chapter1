#pragma once
#include <cmath>
#include <Eigen/Core>
namespace grinding_experiment {
struct PositionAdmittanceParameters {
  Eigen::Vector3d mass{Eigen::Vector3d::Ones()}, damping{Eigen::Vector3d::Ones()}, stiffness{Eigen::Vector3d::Ones()};
};
class PositionAdmittance {
 public:
  bool configure(const PositionAdmittanceParameters& p) {
    configured_=false;
    if (!p.mass.allFinite() || !p.damping.allFinite() || !p.stiffness.allFinite() ||
        (p.mass.array()<=0).any() || (p.damping.array()<=0).any() || (p.stiffness.array()<=0).any()) return false;
    p_=p; reset(); configured_=true; return true;
  }
  void reset() { x_.setZero(); v_.setZero(); }
  bool update(const Eigen::Vector3d& force, const Eigen::Vector3d& desired, double dt,
              Eigen::Vector3d* position, Eigen::Vector3d* velocity) {
    if (!configured_ || !position || !velocity || !force.allFinite() || !desired.allFinite() ||
        !std::isfinite(dt) || dt<=0 || dt>.1) return false;
    Eigen::Vector3d v=(p_.mass.array()*v_.array()+dt*(force.array()-p_.stiffness.array()*x_.array())) /
                     (p_.mass.array()+dt*p_.damping.array()+dt*dt*p_.stiffness.array());
    const Eigen::Vector3d x=x_+dt*v;
    const Eigen::Vector3d cmd=desired+x;
    if (!cmd.allFinite() || !v.allFinite()) return false;
    x_=x; v_=v; *position=cmd; *velocity=v; return true;
  }
 private:
  PositionAdmittanceParameters p_{}; Eigen::Vector3d x_{Eigen::Vector3d::Zero()}, v_{Eigen::Vector3d::Zero()}; bool configured_{false};
};
}
