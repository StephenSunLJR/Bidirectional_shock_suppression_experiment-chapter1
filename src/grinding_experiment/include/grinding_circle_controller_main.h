#pragma once

#include <atomic>
#include <memory>
#include <mutex>
#include <vector>
#include <boost/thread/recursive_mutex.hpp>
#include <controller_interface/multi_interface_controller.h>
#include <dynamic_reconfigure/server.h>
#include <franka_hw/franka_model_interface.h>
#include <franka_hw/franka_state_interface.h>
#include <geometry_msgs/PoseStamped.h>
#include <geometry_msgs/WrenchStamped.h>
#include <hardware_interface/joint_command_interface.h>
#include <realtime_tools/realtime_buffer.h>
#include <realtime_tools/realtime_publisher.h>
#include <ros/node_handle.h>
#include <std_srvs/Trigger.h>
#include <grinding_experiment/GrindingDiagnostics.h>
#include <grinding_experiment/GrindingTarget.h>
#include <grinding_experiment/GrindingTrackingGainsConfig.h>

#include "grinding_energy_flow_control.h"
#include "linear_cartesian_trajectory.h"
#include "grinding_circle_trajectory.h"

namespace grinding_experiment {

using WrenchVector = Eigen::Matrix<double, 6, 1>;

class CircleFrankaModelProvider : public RobotModelProvider {
 public:
  explicit CircleFrankaModelProvider(franka_hw::FrankaModelHandle* handle) : handle_(handle) {}
  bool compute(const Vector7d& q, const Vector7d& dq,
               const ModelConfiguration& configuration,
               RobotModelState* model) const override;
 private:
  franka_hw::FrankaModelHandle* handle_;
};

struct CircleWrenchSample {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  WrenchVector wrench{WrenchVector::Zero()};
  ros::Time stamp;
  bool valid{false};
};

struct CircleTargetSample {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Vector3d position{Vector3d::Zero()};
  Vector3d max_velocity{Vector3d::Zero()};
  std::uint64_t sequence{0};
  bool speed_override{false};
  bool valid{false};
};

struct CircleTrackingGainCommand {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Vector7d velocity{Vector7d::Zero()};
  Vector7d position{Vector7d::Zero()};
  Vector7d integral{Vector7d::Zero()};
  Vector3d task_stiffness{Vector3d::Zero()};
  Vector3d task_damping{Vector3d::Zero()};
  double ramp_duration{1.0};
  std::uint64_t sequence{0};
  bool reset_integral{false};
};

class GrindingCircleControllerMain
    : public controller_interface::MultiInterfaceController<
          franka_hw::FrankaModelInterface, franka_hw::FrankaStateInterface,
          hardware_interface::EffortJointInterface> {
 public:
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  ~GrindingCircleControllerMain() override;
  bool init(hardware_interface::RobotHW* hw, ros::NodeHandle& nh) override;
  void starting(const ros::Time& time) override;
  void update(const ros::Time& time, const ros::Duration& period) override;
  void stopping(const ros::Time& time) override;

 private:
  bool loadParameters(ros::NodeHandle& nh);
  bool startCircle(std_srvs::Trigger::Request&, std_srvs::Trigger::Response&);
  bool circleStatus(std_srvs::Trigger::Request&, std_srvs::Trigger::Response&);
  bool buildInput(const franka::RobotState& state, const WrenchVector& wrench,
                  ControlInput* input) const;
  void setupTrackingGains(ros::NodeHandle& nh);
  void trackingGainsCallback(GrindingTrackingGainsConfig& config, std::uint32_t level);
  bool updateTrackingGains(double period);
  void wrenchCallback(const geometry_msgs::WrenchStampedConstPtr& message);
  void targetCallback(const geometry_msgs::PoseStampedConstPtr& message);
  void motionTargetCallback(const GrindingTargetConstPtr& message);
  bool requestSafeStop(std_srvs::Trigger::Request&, std_srvs::Trigger::Response& response);
  bool safeStopStatus(std_srvs::Trigger::Request&, std_srvs::Trigger::Response& response);
  void updateSafeReturn(const franka::RobotState& state, const ros::Time& time,
                        double period, const Vector7d& previous);
  Vector7d limitTorque(const Vector7d& calculated, const Vector7d& previous) const;
  void writeTorque(const Vector7d& torque);
  void holdPrevious(const Vector7d& previous);
  bool wrenchFresh(const CircleWrenchSample* sample, const ros::Time& time) const;
  void publishDiagnostics(const ros::Time& time, double period,
                          const franka::RobotState& state, const CircleWrenchSample* wrench,
                          ControllerStatus status, bool valid);

  GrindingCircleTrajectory circle_;
  double circle_speed_{0.0};
  // 0 idle, 1 requested, 2 running, 3 completed, 4 rejected, 5 interrupted.
  std::atomic<int> circle_state_{0};
  ros::ServiceServer circle_start_service_, circle_status_service_;
  ControllerParameters parameters_;
  GrindingEnergyFlowParameters algorithm_parameters_;
  GrindingEnergyFlowControl algorithm_;
  std::unique_ptr<franka_hw::FrankaModelHandle> model_handle_;
  std::unique_ptr<franka_hw::FrankaStateHandle> state_handle_;
  std::vector<hardware_interface::JointHandle> joints_;
  std::unique_ptr<CircleFrankaModelProvider> model_provider_;
  std::unique_ptr<LinearCartesianTrajectory> trajectory_;
  CartesianTrajectoryPoint trajectory_point_;
  Vector3d goal_{Vector3d::Zero()};
  Vector3d active_trajectory_max_velocity_{Vector3d::Zero()};
  bool initialized_{false};
  AlgorithmStatus algorithm_status_{AlgorithmStatus::kNotInitialized};
  Vector7d calculated_torque_{Vector7d::Zero()};
  Vector7d commanded_torque_{Vector7d::Zero()};
  bool torque_limited_{false};
  std::uint32_t run_id_{0};
  std::uint64_t cycle_{0}, publish_drops_{0};

  realtime_tools::RealtimeBuffer<CircleWrenchSample> wrench_buffer_;
  realtime_tools::RealtimeBuffer<CircleTargetSample> target_buffer_;
  std::mutex target_command_mutex_;  // Serializes the two non-RT target callbacks.
  realtime_tools::RealtimeBuffer<CircleTrackingGainCommand> gain_buffer_;
  std::atomic<std::uint64_t> target_sequence_{0}, gain_sequence_{0};
  std::uint64_t active_target_sequence_{0}, active_gain_sequence_{0};
  ros::Subscriber wrench_subscriber_, target_subscriber_, motion_target_subscriber_;
  ros::ServiceServer safe_stop_request_, safe_stop_status_;
  std::unique_ptr<realtime_tools::RealtimePublisher<GrindingDiagnostics>> diagnostics_;
  ros::NodeHandle gain_nh_;
  boost::recursive_mutex gain_mutex_;  // non-RT dynamic-reconfigure callbacks only
  std::unique_ptr<dynamic_reconfigure::Server<GrindingTrackingGainsConfig>> gain_server_;
  GrindingTrackingGainsConfig last_gain_config_;
  CircleTrackingGainCommand applied_gains_, ramp_start_, target_gains_;
  double ramp_elapsed_{0.0};

  std::atomic<bool> running_{false}, safe_stop_requested_{false}, safe_stop_completed_{false};
  bool safe_return_active_{false};
  ros::Time safe_return_started_;
  double settled_duration_{0.0};
  Vector7d initial_position_{Vector7d::Zero()}, return_start_{Vector7d::Zero()};
};

}  // namespace grinding_experiment
