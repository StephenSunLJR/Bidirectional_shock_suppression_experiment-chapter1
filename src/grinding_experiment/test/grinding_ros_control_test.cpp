#include "grinding_energy_flow_control_main.h"
#include "fake_franka_hardware.h"

#include <atomic>
#include <cmath>
#include <functional>
#include <limits>
#include <mutex>
#include <dynamic_reconfigure/Reconfigure.h>
#include <gtest/gtest.h>
#include <pluginlib/class_loader.hpp>
#include <ros/ros.h>

namespace grinding_experiment {
namespace {

bool waitFor(const std::function<bool()>& predicate, double seconds = 3.0) {
  const auto deadline = ros::WallTime::now() + ros::WallDuration(seconds);
  do {
    if (predicate()) return true;
    ros::WallDuration(0.005).sleep();
  } while (ros::WallTime::now() < deadline);
  return false;
}

class RosControlTest : public ::testing::Test {
 protected:
  static std::atomic<int> identifier;
  ros::NodeHandle nh;
  test::FakeFrankaHardware hardware;
  std::unique_ptr<GrindingEnergyFlowControlMain> controller;
  ros::Publisher wrench_pub, target_pub, motion_target_pub;
  ros::Subscriber diagnostics_sub;
  GrindingDiagnostics last;
  std::mutex mutex;
  bool received{false};
  std::uint64_t updates{0};

  RosControlTest() : nh("/grinding_adapter_" + std::to_string(++identifier)) {}

  void SetUp() override {
    XmlRpc::XmlRpcValue config;
    ASSERT_TRUE(ros::param::get("/grinding_energy_flow_control", config));
    nh.setParam("", config);
    nh.setParam("external_wrench_topic", nh.resolveName("wrench"));
    nh.setParam("require_external_wrench", false);
    controller = std::make_unique<GrindingEnergyFlowControlMain>();
    wrench_pub = nh.advertise<geometry_msgs::WrenchStamped>("wrench", 1, true);
    target_pub = nh.advertise<geometry_msgs::PoseStamped>("target_pose", 1, true);
    motion_target_pub = nh.advertise<GrindingTarget>("target_motion", 1, true);
    diagnostics_sub = nh.subscribe<GrindingDiagnostics>("diagnostics", 100,
        [this](const GrindingDiagnostics::ConstPtr& message) {
          std::lock_guard<std::mutex> guard(mutex);
          last = *message;
          received = true;
        });
  }

  void TearDown() override {
    controller.reset();
    diagnostics_sub.shutdown();
    // Let already-dispatched callbacks finish before destroying their mutex.
    ros::WallDuration(0.01).sleep();
    nh.deleteParam("");
  }

  bool start() {
    if (!controller->init(&hardware, nh)) return false;
    controller->starting(ros::Time(100));
    updates = 0;
    std::string wrench_source;
    nh.param<std::string>("external_wrench_source", wrench_source, "topic");
    return waitFor([&] {
      return target_pub.getNumSubscribers() && motion_target_pub.getNumSubscribers() &&
             (wrench_source == "franka_state" || wrench_pub.getNumSubscribers());
    });
  }

  GrindingDiagnostics diagnostic() {
    std::lock_guard<std::mutex> guard(mutex);
    return last;
  }

  bool tick(double time = 100.001, double h = 0.001) {
    ros::WallDuration(0.005).sleep();  // let the nonblocking publisher release its lock
    {
      std::lock_guard<std::mutex> guard(mutex);
      received = false;
    }
    const auto expected = ++updates;
    controller->update(ros::Time(time), ros::Duration(h));
    return waitFor([&] {
      std::lock_guard<std::mutex> guard(mutex);
      return received && last.cycle == expected && last.header.stamp == ros::Time(time);
    });
  }

  void wrench(double stamp, const std::string& frame = "panda_EE", double force = 1.0) {
    geometry_msgs::WrenchStamped message;
    message.header.stamp = ros::Time(stamp);
    message.header.frame_id = frame;
    message.wrench.force.x = force;
    message.wrench.torque.y = 20.0;
    wrench_pub.publish(message);
    ros::WallDuration(0.04).sleep();
  }

  void goal(double x) {
    geometry_msgs::PoseStamped message;
    message.header.frame_id = "panda_link0";
    message.pose.position.x = x;
    message.pose.position.z = 0.4;
    // Target quaternion is ignored; there is no absolute attitude target.
    target_pub.publish(message);
    ros::WallDuration(0.04).sleep();
  }

  bool trigger(const char* service, bool* success) {
    auto client = nh.serviceClient<std_srvs::Trigger>(service);
    if (!client.waitForExistence(ros::Duration(2))) return false;
    std_srvs::Trigger call;
    if (!client.call(call)) return false;
    *success = call.response.success;
    return true;
  }
};

std::atomic<int> RosControlTest::identifier{0};

TEST_F(RosControlTest, PluginIsDiscoverableByControllerInterface) {
  pluginlib::ClassLoader<controller_interface::ControllerBase> loader(
      "controller_interface", "controller_interface::ControllerBase");
  auto plugin = loader.createUniqueInstance("grinding_experiment/GrindingEnergyFlowControl");
  ASSERT_NE(plugin.get(), nullptr);
  EXPECT_NE(dynamic_cast<GrindingEnergyFlowControlMain*>(plugin.get()), nullptr);
}

TEST_F(RosControlTest, RejectsUnspecifiedExperimentLimitsAndWrongJointOrder) {
  nh.deleteParam("rho_min");
  EXPECT_FALSE(controller->init(&hardware, nh));
  nh.setParam("rho_min", 0.05);
  nh.setParam("joint_names", std::vector<std::string>{
      "panda_joint2", "panda_joint1", "panda_joint3", "panda_joint4",
      "panda_joint5", "panda_joint6", "panda_joint7"});
  EXPECT_FALSE(controller->init(&hardware, nh));
}

TEST_F(RosControlTest, RequiresFrankaInterfaces) {
  hardware_interface::RobotHW empty;
  EXPECT_FALSE(controller->init(&empty, nh));
}

TEST_F(RosControlTest, StartupHoldsCurrentPoseAndClaimsAllSevenEfforts) {
  ASSERT_TRUE(start());
  ASSERT_TRUE(tick());
  const auto d = diagnostic();
  EXPECT_EQ(d.status, GrindingDiagnostics::STATUS_OK);
  EXPECT_TRUE(d.diagnostics_valid);
  EXPECT_EQ(hardware.efforts.getClaims().size(), 7u);
  EXPECT_EQ(d.header.frame_id, "panda_link0");
  EXPECT_NEAR(d.p_des[0], 0.4, 1.0e-14);
  for (double torque : hardware.commands) EXPECT_NEAR(torque, 0.0, 1.0e-12);
  const auto run = d.run_id;
  controller->stopping(ros::Time(101));
  controller->starting(ros::Time(102));
  updates = 0;
  ASSERT_TRUE(tick(102.001));
  EXPECT_EQ(diagnostic().run_id, run + 1);
}

TEST_F(RosControlTest, WrenchUsesCurrentEERotation) {
  hardware.model.yaw = 1.5707963267948966;
  nh.setParam("require_external_wrench", true);
  ASSERT_TRUE(start());
  wrench(100.0);
  ASSERT_TRUE(tick());
  const auto d = diagnostic();
  ASSERT_TRUE(d.diagnostics_valid);
  EXPECT_NEAR(d.external_force[0], 0.0, 1.0e-12);
  EXPECT_NEAR(d.external_force[1], 1.0, 1.0e-12);
  EXPECT_NEAR(d.external_force[2], 0.0, 1.0e-12);
  EXPECT_NEAR(d.external_joint_torque[1], 1.0, 1.0e-12);
  EXPECT_DOUBLE_EQ(d.wrench[4], 20.0);
  EXPECT_NEAR(d.external_moment[0], -20.0, 1.0e-12);
  EXPECT_NEAR(d.external_moment[1], 0.0, 1.0e-12);
  EXPECT_GT(d.nominal_dq_next[1], 0.0);
}

TEST_F(RosControlTest, CapturesOrientationForDiagnosticsWithoutAbsolutePd) {
  hardware.model.orientation_joint = true;
  nh.setParam("nominal_orientation_stiffness", 0.0);
  nh.setParam("nominal_orientation_damping", 0.0);
  nh.setParam("real_orientation_stiffness", 0.0);
  nh.setParam("real_orientation_damping", 0.0);
  ASSERT_TRUE(start());
  hardware.state.q[5] = 0.2;
  ASSERT_TRUE(tick());
  const auto d = diagnostic();
  ASSERT_TRUE(d.diagnostics_valid);
  EXPECT_NEAR(d.orientation_error[2], -std::sin(0.2), 1.0e-12);
  EXPECT_DOUBLE_EQ(d.orientation_torque[5], 0.0);
}

TEST_F(RosControlTest, RealOrientationHoldUsesConfiguredGain) {
  hardware.model.orientation_joint = true;
  nh.setParam("nominal_orientation_stiffness", 2.0);
  nh.setParam("nominal_orientation_damping", 0.4);
  nh.setParam("real_orientation_stiffness", 2.0);
  nh.setParam("real_orientation_damping", 0.4);
  ASSERT_TRUE(start());
  hardware.state.q[5] = 0.2;
  ASSERT_TRUE(tick());
  const auto d = diagnostic();
  ASSERT_TRUE(d.diagnostics_valid);
  EXPECT_LT(d.orientation_torque[5], 0.0);
  EXPECT_GT(d.real_unscaled_potential, 0.0);
}

TEST_F(RosControlTest, CartesianTrackingIgnoresPureRedundantJointDifference) {
  nh.setParam("cartesian_tracking_enabled", true);
  nh.setParam("cartesian_tracking_velocity_gain", std::vector<double>(6, 1.0));
  nh.setParam("cartesian_tracking_position_gain", std::vector<double>(6, 1.0));
  nh.setParam("cartesian_tracking_integral_gain", std::vector<double>(6, 0.0));
  nh.setParam("cartesian_tracking_integral_limit", std::vector<double>(6, 1.0));
  ASSERT_TRUE(start());
  hardware.state.q[6] = 0.2;
  ASSERT_TRUE(tick());
  const auto d = diagnostic();
  ASSERT_TRUE(d.diagnostics_valid);
  EXPECT_TRUE(d.cartesian_tracking_enabled);
  EXPECT_NEAR(d.tracking_error[6], -0.2, 1e-12);
  for (double component : d.cartesian_compensation_wrench) EXPECT_NEAR(component, 0.0, 1e-12);
  for (double torque : d.compensation_torque) EXPECT_NEAR(torque, 0.0, 1e-12);
}

TEST_F(RosControlTest, FrankaStateWrenchUsesBaseFrameEstimateWithoutTopic) {
  hardware.model.yaw = 1.5707963267948966;
  hardware.state.O_F_ext_hat_K = {1.5, -2.0, 0.5, 0.1, 3.0, -0.2};
  nh.setParam("external_wrench_source", "franka_state");
  nh.setParam("require_external_wrench", true);
  ASSERT_TRUE(start());
  ASSERT_TRUE(tick());
  const auto d = diagnostic();
  ASSERT_TRUE(d.diagnostics_valid);
  EXPECT_TRUE(d.wrench_valid);
  EXPECT_TRUE(d.wrench_fresh);
  EXPECT_DOUBLE_EQ(d.wrench[0], 1.5);
  EXPECT_DOUBLE_EQ(d.wrench[4], 3.0);
  EXPECT_DOUBLE_EQ(d.external_force[0], 1.5);
  EXPECT_DOUBLE_EQ(d.external_force[1], -2.0);
  EXPECT_DOUBLE_EQ(d.external_force[2], 0.5);
  hardware.state.O_F_ext_hat_K[0] = std::numeric_limits<double>::quiet_NaN();
  ASSERT_TRUE(tick(100.002));
  EXPECT_EQ(diagnostic().status, GrindingDiagnostics::STATUS_STALE_OR_INVALID_WRENCH);
  EXPECT_FALSE(diagnostic().wrench_valid);
}

TEST_F(RosControlTest, FrankaStateMomentIsShiftedFromKToEE) {
  nh.setParam("external_wrench_source", "franka_state");
  Eigen::Map<Eigen::Matrix4d> ee_to_k(hardware.state.EE_T_K.data());
  ee_to_k(0, 3) = 0.1;
  hardware.state.O_F_ext_hat_K = {0.0, 2.0, 0.0, 0.0, 0.0, 0.3};
  ASSERT_TRUE(start());
  ASSERT_TRUE(tick());
  EXPECT_NEAR(diagnostic().external_moment[2], 0.5, 1.0e-12);
}

TEST_F(RosControlTest, StaleFutureAndWrongFrameWrenchesHoldPreviousDesiredTorque) {
  nh.setParam("require_external_wrench", true);
  ASSERT_TRUE(start());
  hardware.state.tau_J_d.fill(0.05);
  wrench(100.0);
  ASSERT_TRUE(tick(100.1));
  EXPECT_EQ(diagnostic().status, GrindingDiagnostics::STATUS_STALE_OR_INVALID_WRENCH);
  EXPECT_FALSE(diagnostic().diagnostics_valid);
  for (double torque : hardware.commands) EXPECT_DOUBLE_EQ(torque, 0.05);
  wrench(101.0);
  ASSERT_TRUE(tick());
  EXPECT_FALSE(diagnostic().wrench_fresh);
  wrench(100.0, "wrong_frame");
  ASSERT_TRUE(tick());
  EXPECT_FALSE(diagnostic().wrench_valid);
  wrench(100.0);
  ASSERT_TRUE(tick());
  EXPECT_TRUE(diagnostic().diagnostics_valid);
}

TEST_F(RosControlTest, NewTargetWaitsForCurrentStraightSegment) {
  ASSERT_TRUE(start());
  ASSERT_TRUE(tick());
  goal(0.42);
  ASSERT_TRUE(tick(100.002));
  auto d = diagnostic();
  EXPECT_DOUBLE_EQ(d.p_goal[0], 0.42);
  EXPECT_GE(d.p_des[0], 0.4);
  EXPECT_LT(d.p_des[0], d.p_goal[0]);
  EXPECT_TRUE(d.trajectory_active);
  for (int i = 0; i < 50; ++i) {
    ++updates;
    controller->update(ros::Time(100.003 + i * 0.001), ros::Duration(0.001));
  }
  ASSERT_TRUE(tick(100.053));
  const auto before = diagnostic();
  goal(0.39);
  ASSERT_TRUE(tick(100.054));
  d = diagnostic();
  EXPECT_DOUBLE_EQ(d.p_goal[0], 0.42);
  EXPECT_LE(std::abs(d.dp_des[0] - before.dp_des[0]), 0.1 * 0.001 + 1.0e-8);
  EXPECT_LE(std::abs(d.ddp_des[0] - before.ddp_des[0]), 0.5 * 0.001 + 1.0e-8);
}

TEST_F(RosControlTest, MotionTargetSpeedAndQueuedCommands) {
  std::vector<double> configured_velocity;
  ASSERT_TRUE(nh.getParam("trajectory_max_velocity", configured_velocity));
  ASSERT_EQ(configured_velocity.size(), 3u);
  ASSERT_TRUE(start());
  ASSERT_TRUE(tick());
  GrindingTarget command;
  command.header.frame_id = "panda_link0";
  command.position.x = 0.42;
  command.position.z = 0.4;
  command.max_speed = 0.005;
  motion_target_pub.publish(command);
  ros::WallDuration(0.04).sleep();
  ASSERT_TRUE(tick(100.002));
  auto d = diagnostic();
  EXPECT_DOUBLE_EQ(d.p_goal[0], 0.42);
  for (double limit : d.trajectory_velocity_limit) EXPECT_DOUBLE_EQ(limit, 0.005);
  EXPECT_LE(std::abs(d.dp_des[0]), 0.005 + 1e-8);

  for (int i = 0; i < 50; ++i) {
    ++updates;
    controller->update(ros::Time(100.003 + i * 0.001), ros::Duration(0.001));
  }
  ASSERT_TRUE(tick(100.053));
  const auto before = diagnostic();
  command.max_speed = 0.01;
  motion_target_pub.publish(command);
  ros::WallDuration(0.04).sleep();
  ASSERT_TRUE(tick(100.054));
  d = diagnostic();
  for (double limit : d.trajectory_velocity_limit) EXPECT_DOUBLE_EQ(limit, 0.005);
  EXPECT_LE(std::abs(d.dp_des[0] - before.dp_des[0]), 0.08 * 0.001 + 1e-8);

  command.position.x = 0.45;
  command.max_speed = -1.0;
  motion_target_pub.publish(command);
  ros::WallDuration(0.04).sleep();
  ASSERT_TRUE(tick(100.055));
  EXPECT_DOUBLE_EQ(diagnostic().p_goal[0], 0.42);

  command.max_speed = 1.0;
  motion_target_pub.publish(command);
  ros::WallDuration(0.04).sleep();
  ASSERT_TRUE(tick(100.056));
  for (std::size_t i = 0; i < configured_velocity.size(); ++i) {
    EXPECT_DOUBLE_EQ(diagnostic().trajectory_velocity_limit[i], 0.005);
  }

  goal(0.39);
  ASSERT_TRUE(tick(100.057));
  d = diagnostic();
  EXPECT_DOUBLE_EQ(d.p_goal[0], 0.42);
  for (std::size_t i = 0; i < configured_velocity.size(); ++i) {
    EXPECT_DOUBLE_EQ(d.trajectory_velocity_limit[i], 0.005);
  }
  // A queued target is accepted after the original segment comes to rest.
  for (int i = 0; i < 8000; ++i) {
    ++updates;
    controller->update(ros::Time(100.058 + i * 0.001), ros::Duration(0.001));
  }
  ASSERT_TRUE(tick(108.058));
  d = diagnostic();
  EXPECT_DOUBLE_EQ(d.p_goal[0], 0.39);
  for (std::size_t i = 0; i < configured_velocity.size(); ++i) {
    EXPECT_DOUBLE_EQ(d.trajectory_velocity_limit[i], configured_velocity[i]);
  }
}

TEST_F(RosControlTest, EffortOutputHasAbsoluteAndPerCycleLimits) {
  nh.setParam("trajectory_enabled", false);
  nh.setParam("maximum_torque_step", 0.1);
  nh.setParam("absolute_torque_limit", std::vector<double>(7, 0.2));
  ASSERT_TRUE(start());
  goal(0.5);
  ASSERT_TRUE(tick());
  EXPECT_NEAR(hardware.commands[0], 0.1, 1.0e-12);
  EXPECT_TRUE(diagnostic().torque_limited);
  hardware.state.tau_J_d = hardware.commands;
  ASSERT_TRUE(tick(100.002));
  EXPECT_NEAR(hardware.commands[0], 0.2, 1.0e-12);
  for (double torque : hardware.commands) EXPECT_LE(std::abs(torque), 0.2);
}

TEST_F(RosControlTest, TrackingGainsRampAndResetIsOneShot) {
  ASSERT_TRUE(start());
  ASSERT_TRUE(tick());
  auto client = nh.serviceClient<dynamic_reconfigure::Reconfigure>("tracking_gains/set_parameters");
  ASSERT_TRUE(client.waitForExistence(ros::Duration(2)));
  dynamic_reconfigure::Reconfigure call;
  dynamic_reconfigure::DoubleParameter gain, duration;
  gain.name = "position_gain_j1"; gain.value = 40;
  duration.name = "gain_ramp_duration"; duration.value = 0.02;
  call.request.config.doubles = {gain, duration};
  dynamic_reconfigure::BoolParameter reset;
  reset.name = "reset_integral"; reset.value = true;
  call.request.config.bools = {reset};
  ASSERT_TRUE(client.call(call));
  for (const auto& field : call.response.config.bools) {
    if (field.name == "reset_integral") {
      EXPECT_FALSE(field.value);
    }
  }
  ASSERT_TRUE(tick(100.002));
  EXPECT_GT(diagnostic().tracking_position_gain[0], 2.0);
  EXPECT_LT(diagnostic().tracking_position_gain[0], 40.0);
  for (int i = 0; i < 25; ++i) {
    ++updates;
    controller->update(ros::Time(100.003 + i*0.001), ros::Duration(0.001));
  }
  ASSERT_TRUE(tick(100.03));
  EXPECT_NEAR(diagnostic().tracking_position_gain[0], 40.0, 1.0e-12);
}

TEST_F(RosControlTest, TaskStiffnessAndDampingRampWithoutChangingTrackingGains) {
  ASSERT_TRUE(start());
  ASSERT_TRUE(tick());
  const auto baseline = diagnostic();
  auto client = nh.serviceClient<dynamic_reconfigure::Reconfigure>("tracking_gains/set_parameters");
  ASSERT_TRUE(client.waitForExistence(ros::Duration(2)));
  dynamic_reconfigure::Reconfigure call;
  dynamic_reconfigure::DoubleParameter stiffness, damping, duration;
  stiffness.name = "task_stiffness_x"; stiffness.value = 200.0;
  damping.name = "task_damping_x"; damping.value = 20.0;
  duration.name = "gain_ramp_duration"; duration.value = 0.02;
  call.request.config.doubles = {stiffness, damping, duration};
  ASSERT_TRUE(client.call(call));
  ASSERT_TRUE(tick(100.002));
  auto d = diagnostic();
  EXPECT_GT(d.task_stiffness[0], baseline.task_stiffness[0]);
  EXPECT_LT(d.task_stiffness[0], 200.0);
  EXPECT_GT(d.task_damping[0], baseline.task_damping[0]);
  EXPECT_LT(d.task_damping[0], 20.0);
  EXPECT_DOUBLE_EQ(d.task_stiffness[1], baseline.task_stiffness[1]);
  EXPECT_DOUBLE_EQ(d.task_damping[1], baseline.task_damping[1]);
  EXPECT_DOUBLE_EQ(d.tracking_position_gain[0], baseline.tracking_position_gain[0]);
  for (int i = 0; i < 25; ++i) {
    ++updates;
    controller->update(ros::Time(100.003 + i*0.001), ros::Duration(0.001));
  }
  ASSERT_TRUE(tick(100.03));
  d = diagnostic();
  EXPECT_DOUBLE_EQ(d.task_stiffness[0], 200.0);
  EXPECT_DOUBLE_EQ(d.task_damping[0], 20.0);
}

TEST_F(RosControlTest, SafeReturnRequiresDurationPositionAndVelocityBeforeCompletion) {
  nh.setParam("safe_return_duration", 0.1);
  nh.setParam("safe_return_settle_time", 0.002);
  ASSERT_TRUE(start());
  hardware.state.q[0] = 0.03;
  bool success = false;
  ASSERT_TRUE(trigger("request_safe_stop", &success));
  ASSERT_TRUE(success);
  ASSERT_TRUE(tick(100.01));
  EXPECT_EQ(diagnostic().status, GrindingDiagnostics::STATUS_SAFE_RETURN);
  ASSERT_TRUE(trigger("safe_stop_status", &success));
  EXPECT_FALSE(success);
  ASSERT_TRUE(tick(100.12));
  ASSERT_TRUE(trigger("safe_stop_status", &success));
  EXPECT_FALSE(success);  // trajectory time passed, but position not reached
  hardware.state.q[0] = 0;
  hardware.state.dq[0] = 0.2;
  ASSERT_TRUE(tick(100.121));
  ASSERT_TRUE(trigger("safe_stop_status", &success));
  EXPECT_FALSE(success);
  hardware.state.dq[0] = 0;
  ASSERT_TRUE(tick(100.122));
  ASSERT_TRUE(tick(100.123));
  ASSERT_TRUE(trigger("safe_stop_status", &success));
  EXPECT_TRUE(success);
  controller->stopping(ros::Time(101));
  ASSERT_TRUE(trigger("request_safe_stop", &success));
  EXPECT_FALSE(success);
}

TEST_F(RosControlTest, ZeroSettleTimeDoesNotFinishBeforeReturnTrajectory) {
  nh.setParam("safe_return_duration", 0.1);
  nh.setParam("safe_return_settle_time", 0.0);
  ASSERT_TRUE(start());
  bool success = false;
  ASSERT_TRUE(trigger("request_safe_stop", &success));
  ASSERT_TRUE(success);
  ASSERT_TRUE(tick(100.01));
  ASSERT_TRUE(trigger("safe_stop_status", &success));
  EXPECT_FALSE(success);
  ASSERT_TRUE(tick(100.12));
  ASSERT_TRUE(trigger("safe_stop_status", &success));
  EXPECT_TRUE(success);
}

}  // namespace
}  // namespace grinding_experiment

int main(int argc, char** argv) {
  ros::init(argc, argv, "grinding_ros_control_test");
  testing::InitGoogleTest(&argc, argv);
  ros::AsyncSpinner spinner(2);
  spinner.start();
  const int result = RUN_ALL_TESTS();
  spinner.stop();
  return result;
}
