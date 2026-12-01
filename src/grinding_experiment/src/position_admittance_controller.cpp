#include "position_admittance.h"
#include "linear_cartesian_trajectory.h"
#include <array>
#include <atomic>
#include <memory>
#include <limits>
#include <mutex>
#include <vector>
#include <Eigen/Geometry>
#include <controller_interface/multi_interface_controller.h>
#include <franka_hw/franka_cartesian_command_interface.h>
#include <franka_hw/franka_state_interface.h>
#include <geometry_msgs/PoseStamped.h>
#include <geometry_msgs/WrenchStamped.h>
#include <grinding_experiment/GrindingDiagnostics.h>
#include <grinding_experiment/GrindingTarget.h>
#include <pluginlib/class_list_macros.h>
#include <realtime_tools/realtime_buffer.h>
#include <realtime_tools/realtime_publisher.h>
#include <ros/ros.h>
namespace grinding_experiment {
namespace {
using Vec3=Eigen::Vector3d; using Vec6=Eigen::Matrix<double,6,1>;
struct ForceSample { Vec6 value{Vec6::Zero()}; ros::Time stamp; bool valid{false}; };
struct GoalSample { Vec3 position{Vec3::Zero()}; double speed{0}; uint64_t sequence{0}; bool valid{false}, speed_override{false}; };
bool read3(ros::NodeHandle& nh, const char* key, Vec3* out) {
  std::vector<double> v; if(!nh.getParam(key,v)||v.size()!=3) return false;
  for(int i=0;i<3;i++) { if(!std::isfinite(v[i])||v[i]<=0) return false; (*out)[i]=v[i]; } return true;
}
}
class PositionAdmittanceController : public controller_interface::MultiInterfaceController<
    franka_hw::FrankaPoseCartesianInterface, franka_hw::FrankaStateInterface> {
 public:
  bool init(hardware_interface::RobotHW* hw, ros::NodeHandle& nh) override {
    PositionAdmittanceParameters p; Vec3 acc, jerk;
    std::string arm;
    if (!nh.getParam("arm_id",arm) || !read3(nh,"admittance_mass",&p.mass) ||
        !read3(nh,"admittance_damping",&p.damping) || !read3(nh,"admittance_stiffness",&p.stiffness) ||
        !read3(nh,"trajectory_max_velocity",&max_velocity_) || !read3(nh,"trajectory_max_acceleration",&acc) ||
        !read3(nh,"trajectory_max_jerk",&jerk) || !admittance_.configure(p)) {
      ROS_ERROR("Position admittance: invalid configuration"); return false;
    }
    nh.param("external_wrench_topic",wrench_topic_,std::string("/ft_sensor/wrench"));
    nh.param("external_wrench_frame",wrench_frame_,std::string("panda_EE"));
    nh.param("external_wrench_in_end_effector_frame",wrench_in_ee_,true);
    nh.param("external_wrench_timeout",timeout_,.02); nh.param("external_wrench_sign",sign_,1.0);
    nh.param("require_external_wrench",require_wrench_,true);
    nh.param("target_pose_frame",target_frame_,std::string("panda_link0"));
    nh.param("trajectory_enabled",trajectory_enabled_,true);
    std::string pose_topic, motion_topic;
    nh.param("target_pose_topic",pose_topic,std::string("target_pose"));
    nh.param("target_motion_topic",motion_topic,std::string("target_motion"));
    if(!std::isfinite(timeout_) || timeout_<=0 || !std::isfinite(sign_) || sign_==0 ||
       wrench_topic_.empty() || wrench_frame_.empty() || target_frame_.empty()) return false;
    auto* poses=hw->get<franka_hw::FrankaPoseCartesianInterface>();
    auto* states=hw->get<franka_hw::FrankaStateInterface>();
    if(!poses||!states) { ROS_ERROR("Position admittance: pose/state interfaces required"); return false; }
    try {
      pose_=std::make_unique<franka_hw::FrankaCartesianPoseHandle>(poses->getHandle(arm+"_robot"));
      state_=std::make_unique<franka_hw::FrankaStateHandle>(states->getHandle(arm+"_robot"));
    } catch(const std::exception& e) { ROS_ERROR_STREAM(e.what()); return false; }
    trajectory_=std::make_unique<LinearCartesianTrajectory>(acc,jerk);
    forces_.writeFromNonRT(ForceSample{}); goals_.writeFromNonRT(GoalSample{});
    wrench_sub_=nh.subscribe(wrench_topic_,1,&PositionAdmittanceController::wrench,this,ros::TransportHints().tcpNoDelay());
    goal_sub_=nh.subscribe(pose_topic,1,&PositionAdmittanceController::goal,this,ros::TransportHints().tcpNoDelay());
    motion_sub_=nh.subscribe(motion_topic,1,&PositionAdmittanceController::motion,this,ros::TransportHints().tcpNoDelay());
    diag_=std::make_unique<realtime_tools::RealtimePublisher<GrindingDiagnostics>>(nh,"diagnostics",100);
    diag_->msg_.header.frame_id=target_frame_;
    ROS_WARN("Position-only admittance: Franka internal control, no original nullspace torque; Ctrl+C stops without safe return.");
    return true;
  }
  void starting(const ros::Time&) override {
    const auto s=state_->getRobotState();
    command_=s.O_T_EE_d; const Eigen::Map<const Eigen::Matrix4d> desired(command_.data());
    const Eigen::Map<const Eigen::Matrix4d> actual(s.O_T_EE.data());
    initialized_=desired.allFinite() && actual.allFinite() &&
      (desired.topRightCorner<3,1>()-actual.topRightCorner<3,1>()).norm()<.005 &&
      (desired.topLeftCorner<3,3>()-actual.topLeftCorner<3,3>()).norm()<.05;
    point_=CartesianTrajectoryPoint{}; point_.position=desired.topRightCorner<3,1>();
    goal_=point_.position; active_velocity_=max_velocity_; admittance_.reset();
    if(initialized_ && trajectory_enabled_) initialized_=trajectory_->start(point_,goal_,max_velocity_);
    active_sequence_=sequence_.load(); cycle_=drops_=0; ++run_id_;
    if(!initialized_) ROS_ERROR("Position admittance: invalid pose or initial commanded and measured poses differ; activation disabled.");
  }
  void update(const ros::Time& time,const ros::Duration& period) override {
    const auto s=state_->getRobotState(); const double h=period.toSec();
    const auto* f=forces_.readFromRT();
    bool fresh=f && f->valid && (time-f->stamp).toSec()>=0 && (time-f->stamp).toSec()<=timeout_;
    auto fail=[&](uint8_t status){ pose_->setCommand(command_); publish(time,h,s,f,fresh,status,false,Vec3::Zero()); };
    if(!initialized_ || !std::isfinite(h) || h<=0 || h>.1) {fail(2); return;}
    if(require_wrench_&&!fresh) {fail(1);return;}
    const Eigen::Map<const Eigen::Matrix4d> real(s.O_T_EE.data());
    if(!real.allFinite()) {fail(2);return;}
    Vec3 force=Vec3::Zero();
    if(fresh) force=wrench_in_ee_ ? (real.topLeftCorner<3,3>()*f->value.head<3>()).eval() : f->value.head<3>().eval();
    const auto* target=goals_.readFromRT();
    if(target && target->valid && target->sequence>active_sequence_ && (!trajectory_enabled_ || !trajectory_->active())) {
      const Vec3 speed=target->speed_override ? max_velocity_.cwiseMin(Vec3::Constant(target->speed)) : max_velocity_;
      if(trajectory_enabled_ && !trajectory_->start(point_,target->position,speed)) {fail(3); return;}
      goal_=target->position; active_velocity_=speed; active_sequence_=target->sequence;
    }
    if(trajectory_enabled_ && trajectory_->active()) { bool finished=false; if(!trajectory_->update(h,&point_,&finished)) {fail(3);return;} }
    else {point_.position=goal_;point_.velocity.setZero();point_.acceleration.setZero();}
    Vec3 next,offset_velocity;
    if(!admittance_.update(force,point_.position,h,&next,&offset_velocity)) {fail(4);return;}
    Eigen::Map<Eigen::Matrix4d> pose(command_.data()); pose.topRightCorner<3,1>()=next;
    pose_->setCommand(command_); publish(time,h,s,f,fresh,0,true,force);
  }
  void stopping(const ros::Time&) override { initialized_=false; }
 private:
  void wrench(const geometry_msgs::WrenchStampedConstPtr& m) {
    ForceSample f; f.stamp=m->header.stamp.isZero()?ros::Time::now():m->header.stamp;
    if(m->header.frame_id==wrench_frame_) { f.value<<m->wrench.force.x,m->wrench.force.y,m->wrench.force.z,m->wrench.torque.x,m->wrench.torque.y,m->wrench.torque.z; f.value*=sign_; f.valid=f.value.allFinite(); }
    forces_.writeFromNonRT(f);
  }
  void queue(const Vec3& p,double speed,bool use_speed) {
    if(!p.allFinite() || (use_speed && (!std::isfinite(speed)||speed<=0))) return;
    std::lock_guard<std::mutex> lock(goal_mutex_); GoalSample g; g.position=p;g.speed=speed;g.speed_override=use_speed;g.valid=true;g.sequence=++sequence_;goals_.writeFromNonRT(g);
  }
  void goal(const geometry_msgs::PoseStampedConstPtr& m) {if(m->header.frame_id==target_frame_) queue(Vec3(m->pose.position.x,m->pose.position.y,m->pose.position.z),0,false);}
  void motion(const GrindingTargetConstPtr& m) {if(m->header.frame_id==target_frame_) queue(Vec3(m->position.x,m->position.y,m->position.z),m->max_speed,true);}
  void publish(const ros::Time& time,double h,const franka::RobotState& s,const ForceSample* f,bool fresh,uint8_t status,bool valid,const Vec3& force) {
    ++cycle_; if(!diag_->trylock()) {++drops_;return;}
    auto& d=diag_->msg_; d.header.stamp=time;d.run_id=run_id_;d.cycle=cycle_;d.publish_drops=drops_;d.status=status;d.algorithm_status=valid?0:3;d.diagnostics_valid=valid;d.period=h;
    d.wrench_valid=f&&f->valid;d.wrench_fresh=fresh;d.wrench_age=d.wrench_valid?(time-f->stamp).toSec():-1;
    d.trajectory_active=trajectory_->active();
    const Eigen::Map<const Eigen::Matrix4d> real(s.O_T_EE.data());
    const Eigen::Map<const Eigen::Matrix4d> cmd(command_.data());
    for(int i=0;i<3;i++) {d.p[i]=real(i,3); d.p_des[i]=point_.position[i]; d.p_n[i]=cmd(i,3);d.p_goal[i]=goal_[i];d.dp[i]=std::numeric_limits<double>::quiet_NaN();d.dp_n[i]=d.dp[i];d.dp_des[i]=point_.velocity[i];d.ddp_des[i]=point_.acceleration[i];d.trajectory_velocity_limit[i]=active_velocity_[i];d.external_force[i]=force[i];d.p_des_minus_p[i]=d.p_des[i]-d.p[i];d.p_n_minus_p[i]=d.p_n[i]-d.p[i];d.p_des_minus_p_n[i]=d.p_des[i]-d.p_n[i];}
    for(int i=0;i<6;i++) d.wrench[i]=d.wrench_valid?f->value[i]:0;
    for(int i=0;i<7;i++) {d.q[i]=s.q[i];d.dq[i]=s.dq[i];d.measured_torque[i]=s.tau_J[i];d.commanded_torque[i]=std::numeric_limits<double>::quiet_NaN();d.calculated_torque[i]=d.commanded_torque[i];}
    const double n=std::numeric_limits<double>::quiet_NaN(); d.alpha=d.rho=d.beta=d.gamma=d.tank_energy=d.real_energy=d.real_energy_at_rho_one=n;
    d.spring_power=d.motion_power=d.tank_net_power=n; diag_->unlockAndPublish();
  }
  PositionAdmittance admittance_; std::unique_ptr<LinearCartesianTrajectory> trajectory_; CartesianTrajectoryPoint point_{};
  std::unique_ptr<franka_hw::FrankaCartesianPoseHandle> pose_; std::unique_ptr<franka_hw::FrankaStateHandle> state_;
  std::unique_ptr<realtime_tools::RealtimePublisher<GrindingDiagnostics>> diag_;
  realtime_tools::RealtimeBuffer<ForceSample> forces_; realtime_tools::RealtimeBuffer<GoalSample> goals_;
  ros::Subscriber wrench_sub_,goal_sub_,motion_sub_; std::mutex goal_mutex_;std::atomic<uint64_t> sequence_{0};uint64_t active_sequence_{0},cycle_{0},drops_{0};uint32_t run_id_{0};
  std::array<double,16> command_{};Vec3 goal_{Vec3::Zero()},max_velocity_{Vec3::Zero()},active_velocity_{Vec3::Zero()};
  std::string wrench_topic_,wrench_frame_,target_frame_;double timeout_{.02},sign_{1};bool wrench_in_ee_{true},require_wrench_{true},trajectory_enabled_{true},initialized_{false};
};
}
PLUGINLIB_EXPORT_CLASS(grinding_experiment::PositionAdmittanceController,controller_interface::ControllerBase)
