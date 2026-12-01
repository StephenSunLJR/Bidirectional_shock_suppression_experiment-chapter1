#include "grinding_circle_controller_main.h"

#include <algorithm>
#include <cmath>
#include <exception>
#include <utility>

#include <pluginlib/class_list_macros.h>
#include <ros/ros.h>

namespace grinding_experiment {
namespace {

template <int Size>
std::array<double, Size> toArray(const Eigen::Matrix<double, Size, 1>& value) {
  std::array<double, Size> result{};
  std::copy_n(value.data(), Size, result.begin());
  return result;
}

bool number(ros::NodeHandle& nh, const char* name, double* value) {
  if ((nh.hasParam(name) && !nh.getParam(name, *value)) || !std::isfinite(*value)) {
    ROS_ERROR_STREAM("Grinding controller: parameter '" << nh.resolveName(name)
                     << "' must be a finite number; required experiment limits have no default.");
    return false;
  }
  return true;
}

template <int Size>
bool vectorParameter(ros::NodeHandle& nh, const char* name,
                     Eigen::Matrix<double, Size, 1>* destination) {
  std::vector<double> values;
  if (!nh.getParam(name, values) || values.size() != Size ||
      !std::all_of(values.begin(), values.end(),
                   [](double value) { return std::isfinite(value) && value >= 0.0; })) {
    ROS_ERROR_STREAM("Grinding controller: '" << nh.resolveName(name)
                     << "' requires " << Size << " finite nonnegative values.");
    return false;
  }
  *destination = Eigen::Map<const Eigen::Matrix<double, Size, 1>>(values.data());
  return true;
}

template <int Size>
bool diagonalParameter(ros::NodeHandle& nh, const char* name,
                       Eigen::Matrix<double, Size, Size>* matrix) {
  Eigen::Matrix<double, Size, 1> values;
  if (!vectorParameter(nh, name, &values)) return false;
  *matrix = values.asDiagonal();
  return true;
}

GrindingTrackingGainsConfig configFromCommand(const CircleTrackingGainCommand& command) {
  GrindingTrackingGainsConfig config;
  config.velocity_gain_j1 = command.velocity[0];
  config.velocity_gain_j2 = command.velocity[1];
  config.velocity_gain_j3 = command.velocity[2];
  config.velocity_gain_j4 = command.velocity[3];
  config.velocity_gain_j5 = command.velocity[4];
  config.velocity_gain_j6 = command.velocity[5];
  config.velocity_gain_j7 = command.velocity[6];
  config.position_gain_j1 = command.position[0];
  config.position_gain_j2 = command.position[1];
  config.position_gain_j3 = command.position[2];
  config.position_gain_j4 = command.position[3];
  config.position_gain_j5 = command.position[4];
  config.position_gain_j6 = command.position[5];
  config.position_gain_j7 = command.position[6];
  config.integral_gain_j1 = command.integral[0];
  config.integral_gain_j2 = command.integral[1];
  config.integral_gain_j3 = command.integral[2];
  config.integral_gain_j4 = command.integral[3];
  config.integral_gain_j5 = command.integral[4];
  config.integral_gain_j6 = command.integral[5];
  config.integral_gain_j7 = command.integral[6];
  config.task_stiffness_x = command.task_stiffness[0];
  config.task_stiffness_y = command.task_stiffness[1];
  config.task_stiffness_z = command.task_stiffness[2];
  config.task_damping_x = command.task_damping[0];
  config.task_damping_y = command.task_damping[1];
  config.task_damping_z = command.task_damping[2];
  config.gain_ramp_duration = command.ramp_duration;
  config.reset_integral = false;
  return config;
}

CircleTrackingGainCommand commandFromConfig(const GrindingTrackingGainsConfig& config) {
  CircleTrackingGainCommand command;
  command.velocity << config.velocity_gain_j1, config.velocity_gain_j2, config.velocity_gain_j3, config.velocity_gain_j4, config.velocity_gain_j5, config.velocity_gain_j6, config.velocity_gain_j7;
  command.position << config.position_gain_j1, config.position_gain_j2, config.position_gain_j3, config.position_gain_j4, config.position_gain_j5, config.position_gain_j6, config.position_gain_j7;
  command.integral << config.integral_gain_j1, config.integral_gain_j2, config.integral_gain_j3, config.integral_gain_j4, config.integral_gain_j5, config.integral_gain_j6, config.integral_gain_j7;
  command.task_stiffness << config.task_stiffness_x, config.task_stiffness_y, config.task_stiffness_z;
  command.task_damping << config.task_damping_x, config.task_damping_y, config.task_damping_z;
  command.ramp_duration = config.gain_ramp_duration;
  command.reset_integral = config.reset_integral;
  return command;
}

}  // namespace

bool CircleFrankaModelProvider::compute(const Vector7d& q, const Vector7d& dq,
                                  const ModelConfiguration& c,
                                  RobotModelState* model) const {
  if (!handle_ || !model || !q.allFinite() || !dq.allFinite()) return false;
  try {
    const auto qa = toArray<7>(q);
    const auto mass = handle_->getMass(qa, c.total_inertia, c.total_mass, c.flange_to_com);
    const auto coriolis = handle_->getCoriolis(qa, toArray<7>(dq), c.total_inertia,
                                              c.total_mass, c.flange_to_com);
    const auto pose = handle_->getPose(franka::Frame::kEndEffector, qa,
        c.flange_to_end_effector, c.end_effector_to_stiffness);
    const auto jacobian = handle_->getZeroJacobian(franka::Frame::kEndEffector, qa,
        c.flange_to_end_effector, c.end_effector_to_stiffness);
    model->mass = Eigen::Map<const Matrix7d>(mass.data());
    model->coriolis = Eigen::Map<const Vector7d>(coriolis.data());
    model->linear_jacobian =
        Eigen::Map<const Eigen::Matrix<double, 6, 7>>(jacobian.data()).topRows<3>();
    model->angular_jacobian =
        Eigen::Map<const Eigen::Matrix<double, 6, 7>>(jacobian.data()).bottomRows<3>();
    model->end_effector_transform =
        Eigen::Affine3d(Eigen::Map<const Eigen::Matrix4d>(pose.data()));
    model->linear_velocity = model->linear_jacobian * dq;
    model->angular_velocity = model->angular_jacobian * dq;
  } catch (const std::exception&) {
    return false;
  }
  return model->mass.allFinite() && model->coriolis.allFinite() &&
         model->linear_jacobian.allFinite() && model->linear_velocity.allFinite() &&
         model->angular_jacobian.allFinite() && model->angular_velocity.allFinite() &&
         model->end_effector_transform.matrix().allFinite();
}

bool GrindingCircleControllerMain::loadParameters(ros::NodeHandle& nh) {
  auto& c = parameters_;
  auto& p = algorithm_parameters_;
  std::vector<std::string> names;
  if (!nh.getParam("arm_id", c.arm_id) || c.arm_id.empty() ||
      !nh.getParam("joint_names", names) || names.size() != kJointCount) {
    ROS_ERROR("Grinding controller: arm_id and seven ordered joint_names are required.");
    return false;
  }
  for (std::size_t i = 0; i < kJointCount; ++i) {
    if (names[i] != c.arm_id + "_joint" + std::to_string(i + 1)) {
      ROS_ERROR("Grinding controller: joint_names must follow Franka joint order 1..7.");
      return false;
    }
    c.joint_names[i] = names[i];
  }
  nh.param("external_wrench_source", c.external_wrench_source, c.external_wrench_source);
  nh.param("external_wrench_topic", c.external_wrench_topic, c.external_wrench_topic);
  nh.param("external_wrench_frame", c.external_wrench_frame, c.external_wrench_frame);
  nh.param("external_wrench_in_end_effector_frame", c.external_wrench_in_end_effector_frame,
           c.external_wrench_in_end_effector_frame);
  nh.param("require_external_wrench", c.require_external_wrench, c.require_external_wrench);
  nh.param("target_pose_topic", c.target_pose_topic, c.target_pose_topic);
  nh.param("target_motion_topic", c.target_motion_topic, c.target_motion_topic);
  nh.param("target_pose_frame", c.target_pose_frame, c.target_pose_frame);
  nh.param("trajectory_enabled", c.trajectory_enabled, c.trajectory_enabled);
  nh.param("cartesian_tracking_enabled", p.cartesian_tracking_enabled, false);
  const std::pair<const char*, double*> numbers[] = {
      {"rho_min", &p.rho_min}, {"maximum_real_energy", &p.maximum_real_energy},
      {"compensation_energy_budget", &p.compensation_energy_budget},
      {"spring_power_limit", &p.spring_power_limit}, {"motion_power_limit", &p.motion_power_limit},
      {"beta_max", &p.beta_max}, {"tank_initial_energy", &p.tank_initial_energy},
      {"nominal_orientation_stiffness", &p.nominal_orientation_stiffness},
      {"nominal_orientation_damping", &p.nominal_orientation_damping},
      {"real_orientation_stiffness", &p.real_orientation_stiffness},
      {"real_orientation_damping", &p.real_orientation_damping},
      {"tank_lower_bound", &p.tank_lower_bound}, {"tank_upper_bound", &p.tank_upper_bound},
      {"damping_recovery_ratio", &p.damping_recovery_ratio},
      {"alpha_power_a_min", &p.alpha_power_a_min},
      {"alpha_power_b_min", &p.alpha_power_b_min},
      {"nullspace_projection_damping", &p.nullspace_projection_damping},
      {"external_wrench_timeout", &c.external_wrench_timeout},
      {"external_wrench_sign", &c.external_wrench_sign},
      {"trajectory_control_period", &c.trajectory_control_period},
      {"tracking_gain_ramp_duration", &c.tracking_gain_ramp_duration},
      {"maximum_torque_step", &c.maximum_torque_step},
      {"safe_return_duration", &c.safe_return_duration},
      {"safe_return_position_tolerance", &c.safe_return_position_tolerance},
      {"safe_return_velocity_tolerance", &c.safe_return_velocity_tolerance},
      {"safe_return_settle_time", &c.safe_return_settle_time}};
  for (const auto& entry : numbers) if (!number(nh, entry.first, entry.second)) return false;
  if (p.cartesian_tracking_enabled &&
      (!diagonalParameter(nh, "cartesian_tracking_velocity_gain", &p.cartesian_tracking_velocity_gain) ||
       !diagonalParameter(nh, "cartesian_tracking_position_gain", &p.cartesian_tracking_position_gain) ||
       !diagonalParameter(nh, "cartesian_tracking_integral_gain", &p.cartesian_tracking_integral_gain) ||
       !vectorParameter(nh, "cartesian_tracking_integral_limit", &p.cartesian_tracking_integral_limit))) return false;
  if (!diagonalParameter(nh, "task_stiffness", &p.task_stiffness) ||
      !diagonalParameter(nh, "task_damping", &p.task_damping) ||
      !diagonalParameter(nh, "tracking_velocity_gain", &p.tracking_velocity_gain) ||
      !diagonalParameter(nh, "tracking_position_gain", &p.tracking_position_gain) ||
      !diagonalParameter(nh, "tracking_integral_gain", &p.tracking_integral_gain) ||
      !diagonalParameter(nh, "nullspace_stiffness", &p.nullspace_stiffness) ||
      !diagonalParameter(nh, "nullspace_damping", &p.nullspace_damping) ||
      !vectorParameter(nh, "tracking_integral_limit", &p.tracking_integral_limit) ||
      !vectorParameter(nh, "trajectory_max_velocity", &c.trajectory_max_velocity) ||
      !vectorParameter(nh, "trajectory_max_acceleration", &c.trajectory_max_acceleration) ||
      !vectorParameter(nh, "trajectory_max_jerk", &c.trajectory_max_jerk) ||
      !vectorParameter(nh, "absolute_torque_limit", &c.absolute_torque_limit) ||
      !vectorParameter(nh, "safe_return_position_gain", &c.safe_return_position_gain) ||
      !vectorParameter(nh, "safe_return_velocity_gain", &c.safe_return_velocity_gain)) return false;
  const bool valid = (c.external_wrench_source == "topic" ||
                      c.external_wrench_source == "franka_state") &&
      (c.external_wrench_source != "topic" ||
       (!c.external_wrench_topic.empty() && !c.external_wrench_frame.empty())) &&
      !c.target_pose_topic.empty() && !c.target_motion_topic.empty() &&
      !c.target_pose_frame.empty() &&
      c.external_wrench_timeout > 0 && c.external_wrench_sign != 0 &&
      c.trajectory_control_period > 0 && c.trajectory_control_period <= 0.1 &&
      c.tracking_gain_ramp_duration >= 0.01 && c.tracking_gain_ramp_duration <= 10 &&
      c.maximum_torque_step > 0 && c.safe_return_duration > 0 &&
      c.safe_return_position_tolerance > 0 && c.safe_return_velocity_tolerance > 0 &&
      c.safe_return_settle_time >= 0 && (c.absolute_torque_limit.array() > 0).all() &&
      (c.trajectory_max_velocity.array() > 0).all() &&
      (c.trajectory_max_acceleration.array() > 0).all() &&
      (c.trajectory_max_jerk.array() > 0).all() &&
      (p.tracking_velocity_gain.diagonal().array() <= 500).all() &&
      (p.tracking_position_gain.diagonal().array() <= 500).all() &&
      (p.tracking_integral_gain.diagonal().array() <= 200).all();
  if (!valid) ROS_ERROR("Grinding controller: invalid adapter limit, frame, or online-gain range.");
  return valid;
}

GrindingCircleControllerMain::~GrindingCircleControllerMain() {
  wrench_subscriber_.shutdown();
  target_subscriber_.shutdown();
  motion_target_subscriber_.shutdown();
  safe_stop_request_.shutdown();
  safe_stop_status_.shutdown();
  circle_start_service_.shutdown();
  circle_status_service_.shutdown();
  gain_server_.reset();
  diagnostics_.reset();
}

bool GrindingCircleControllerMain::init(hardware_interface::RobotHW* hw, ros::NodeHandle& nh) {
  if (!hw || !loadParameters(nh)) return false;
  double radius, speed, ramp; int turns;
  nh.param("circle_radius", radius, 0.1);
  nh.param("circle_speed", speed, 0.05);
  nh.param("circle_turns", turns, 15);
  nh.param("circle_ramp_duration", ramp, 2.0);
  if (!circle_.configure(radius, speed, turns, ramp)) {
    ROS_ERROR("Circle controller: invalid circle configuration."); return false;
  }
  // Check the reference against the original task-space planning limits.
  // These conservative scalar bounds apply separately to X and Y.
  const double omega = speed / radius;
  const double alpha_max = 1.875 * omega / ramp;
  const double jerk_angular_max = (10.0 / std::sqrt(3.0)) * omega / (ramp * ramp);
  const double acceleration_bound = radius * (omega * omega + alpha_max);
  const double jerk_bound = radius * (omega * omega * omega + 3.0 * omega * alpha_max + jerk_angular_max);
  for (int axis = 0; axis < 2; ++axis) {
    if (speed > parameters_.trajectory_max_velocity[axis] ||
        acceleration_bound > parameters_.trajectory_max_acceleration[axis] ||
        jerk_bound > parameters_.trajectory_max_jerk[axis]) {
      ROS_ERROR("Circle controller: requested reference exceeds planning limits."); return false;
    }
  }
  circle_speed_ = speed;

  auto* models = hw->get<franka_hw::FrankaModelInterface>();
  auto* states = hw->get<franka_hw::FrankaStateInterface>();
  auto* efforts = hw->get<hardware_interface::EffortJointInterface>();
  if (!models || !states || !efforts) {
    ROS_ERROR("Grinding controller: Franka model/state/effort interfaces are required.");
    return false;
  }
  try {
    model_handle_ = std::make_unique<franka_hw::FrankaModelHandle>(
        models->getHandle(parameters_.arm_id + "_model"));
    state_handle_ = std::make_unique<franka_hw::FrankaStateHandle>(
        states->getHandle(parameters_.arm_id + "_robot"));
    joints_.reserve(kJointCount);
    for (const auto& name : parameters_.joint_names) joints_.push_back(efforts->getHandle(name));
  } catch (const hardware_interface::HardwareInterfaceException& error) {
    ROS_ERROR_STREAM("Grinding controller: " << error.what());
    return false;
  }
  model_provider_ = std::make_unique<CircleFrankaModelProvider>(model_handle_.get());
  if (!algorithm_.configure(algorithm_parameters_, model_provider_.get())) {
    ROS_ERROR("Grinding controller: invalid algorithm gain, tank bound or experiment limit.");
    return false;
  }
  trajectory_ = std::make_unique<LinearCartesianTrajectory>(
      parameters_.trajectory_max_acceleration, parameters_.trajectory_max_jerk);
  setupTrackingGains(nh);
  diagnostics_ = std::make_unique<realtime_tools::RealtimePublisher<GrindingDiagnostics>>(
      nh, "diagnostics", 100);
  diagnostics_->msg_.header.frame_id = parameters_.target_pose_frame;
  wrench_buffer_.writeFromNonRT(CircleWrenchSample{});
  target_buffer_.writeFromNonRT(CircleTargetSample{});
  if (parameters_.external_wrench_source == "topic") {
    wrench_subscriber_ = nh.subscribe(parameters_.external_wrench_topic, 1,
        &GrindingCircleControllerMain::wrenchCallback, this, ros::TransportHints().tcpNoDelay());
  }
  safe_stop_request_ = nh.advertiseService("request_safe_stop", &GrindingCircleControllerMain::requestSafeStop, this);
  safe_stop_status_ = nh.advertiseService("safe_stop_status", &GrindingCircleControllerMain::safeStopStatus, this);
  circle_start_service_ = nh.advertiseService("start_circle", &GrindingCircleControllerMain::startCircle, this);
  circle_status_service_ = nh.advertiseService("circle_status", &GrindingCircleControllerMain::circleStatus, this);

  return true;
}

void GrindingCircleControllerMain::starting(const ros::Time&) {
  running_.store(false);
  circle_state_.store(0);
  safe_stop_requested_.store(false);
  safe_stop_completed_.store(false);
  safe_return_active_ = false;
  settled_duration_ = 0;
  ++run_id_;
  cycle_ = publish_drops_ = 0;
  calculated_torque_.setZero();
  const auto state = state_handle_->getRobotState();
  const Vector7d previous = Eigen::Map<const Vector7d>(state.tau_J_d.data());
  commanded_torque_ = previous.allFinite() ? previous : Vector7d::Zero();
  initial_position_ = Eigen::Map<const Vector7d>(state.q.data());
  ControlInput input;
  initialized_ = previous.allFinite() && buildInput(state, WrenchVector::Zero(), &input);
  if (initialized_) {
    goal_ = input.real_model.end_effector_transform.translation();
    active_trajectory_max_velocity_ = Vector3d(circle_speed_, circle_speed_, 0.0);
    trajectory_point_.position = goal_;
    trajectory_point_.velocity.setZero();
    trajectory_point_.acceleration.setZero();
    ControlTarget target;
    target.position = goal_;
    initialized_ = algorithm_.initialize(input, target);
    if (parameters_.trajectory_enabled) {
      initialized_ = initialized_ && trajectory_->start(
          trajectory_point_, goal_, parameters_.trajectory_max_velocity);
    }
  }
  // Ignore goals queued before activation without taking a non-RT buffer lock.
  active_target_sequence_ = target_sequence_.load(std::memory_order_acquire);
  algorithm_status_ = initialized_ ? AlgorithmStatus::kOk : AlgorithmStatus::kNotInitialized;
  running_.store(initialized_, std::memory_order_release);
  if (!initialized_) ROS_ERROR("Grinding controller: invalid activation state or trajectory initialization.");
}

bool GrindingCircleControllerMain::buildInput(const franka::RobotState& state,
    const WrenchVector& wrench, ControlInput* input) const {
  input->joint_position = Eigen::Map<const Vector7d>(state.q.data());
  input->joint_velocity = Eigen::Map<const Vector7d>(state.dq.data());
  auto& c = input->model_configuration;
  c.total_inertia = state.I_total;
  c.total_mass = state.m_total;
  c.flange_to_com = state.F_x_Ctotal;
  c.flange_to_end_effector = state.F_T_EE;
  c.end_effector_to_stiffness = state.EE_T_K;
  if (!model_provider_->compute(input->joint_position, input->joint_velocity, c, &input->real_model)) return false;
  if (parameters_.external_wrench_source == "topic" &&
      parameters_.external_wrench_in_end_effector_frame) {
    input->external_force = input->real_model.end_effector_transform.linear() * wrench.head<3>();
    input->external_moment = input->real_model.end_effector_transform.linear() * wrench.tail<3>();
  } else {
    input->external_force = wrench.head<3>();
    input->external_moment = wrench.tail<3>();
    if (parameters_.external_wrench_source == "franka_state") {
      // O_F_ext_hat_K is at K; shift moment to the EE origin used by the Jacobian.
      const Eigen::Map<const Eigen::Matrix4d> ee_to_k(c.end_effector_to_stiffness.data());
      const Vector3d ee_to_k_base = input->real_model.end_effector_transform.linear() *
                                    ee_to_k.block<3, 1>(0, 3);
      input->external_moment += ee_to_k_base.cross(input->external_force);
    }
  }
  return input->external_force.allFinite() && input->external_moment.allFinite();
}

bool GrindingCircleControllerMain::wrenchFresh(const CircleWrenchSample* sample, const ros::Time& time) const {
  if (!sample || !sample->valid) return false;
  const double age = time.toSec() - sample->stamp.toSec();
  return age >= 0 && age <= parameters_.external_wrench_timeout;
}

void GrindingCircleControllerMain::update(const ros::Time& time, const ros::Duration& period) {
  const auto state = state_handle_->getRobotState();
  const Vector7d previous = Eigen::Map<const Vector7d>(state.tau_J_d.data());
  CircleWrenchSample estimated_wrench;
  const CircleWrenchSample* wrench = wrench_buffer_.readFromRT();
  if (parameters_.external_wrench_source == "franka_state") {
    // FrankaHWSim derives O_F_ext_hat_K from tau_ext_hat_filtered and its
    // Jacobian. It is expressed in the base frame; the algorithm uses XYZ.
    estimated_wrench.stamp = time;
    for (std::size_t i = 0; i < 6; ++i) {
      estimated_wrench.wrench[i] =
          parameters_.external_wrench_sign * state.O_F_ext_hat_K[i];
    }
    estimated_wrench.valid = estimated_wrench.wrench.allFinite() &&
        std::all_of(state.tau_ext_hat_filtered.begin(), state.tau_ext_hat_filtered.end(),
                    [](double value) { return std::isfinite(value); });
    wrench = &estimated_wrench;
  }
  const double h = period.toSec();
  auto fail = [&](ControllerStatus status) {
    safe_stop_completed_.store(false, std::memory_order_release);
    const int circle_state = circle_state_.load();
    if (circle_state == 1 || circle_state == 2) {
      circle_state_.store(5);
      trajectory_point_.velocity.setZero();
      trajectory_point_.acceleration.setZero();
    }
    holdPrevious(previous);
    publishDiagnostics(time, h, state, wrench, status, false);
  };
  if (!std::isfinite(h) || h <= 0 || h > 0.1 || !previous.allFinite() || !initialized_) {
    fail(ControllerStatus::kInvalidStateOrModel);
    return;
  }
  if (safe_stop_requested_.load(std::memory_order_acquire)) {
    const int circle_state = circle_state_.load();
    if (circle_state == 1 || circle_state == 2) {
      circle_state_.store(5);
      trajectory_point_.velocity.setZero();
      trajectory_point_.acceleration.setZero();
    }
    updateSafeReturn(state, time, h, previous);
    publishDiagnostics(time, h, state, wrench, ControllerStatus::kSafeReturn, false);
    return;
  }
  if (!updateTrackingGains(h)) {
    fail(ControllerStatus::kInvalidParameters);
    return;
  }
  const bool fresh = wrenchFresh(wrench, time);
  if (parameters_.require_external_wrench && !fresh) {
    fail(ControllerStatus::kStaleOrInvalidWrench);
    return;
  }
  ControlInput input;
  if (!buildInput(state, fresh ? wrench->wrench : WrenchVector::Zero(), &input)) {
    fail(ControllerStatus::kInvalidStateOrModel);
    return;
  }
  // The initial Cartesian point is fixed at controller activation. External
  // target topics are deliberately ignored by this dedicated task plugin.
  if (circle_state_.load(std::memory_order_acquire) == 1) {
    const bool near_start =
        (input.real_model.end_effector_transform.translation() - goal_).norm() <= 0.003;
    const bool stationary = input.joint_velocity.cwiseAbs().maxCoeff() <= 0.03;
    if (!near_start || !stationary || !circle_.start(goal_)) {
      circle_state_.store(4, std::memory_order_release);
    } else {
      circle_state_.store(2, std::memory_order_release);
    }
  }
  if (circle_state_.load(std::memory_order_acquire) == 2) {
    if (!circle_.update(h, &trajectory_point_)) {
      fail(ControllerStatus::kInvalidTargetOrTrajectory);
      return;
    }
  }
  ControlTarget reference;
  reference.position = trajectory_point_.position;
  reference.velocity = trajectory_point_.velocity;
  reference.acceleration = trajectory_point_.acceleration;
  const auto output = algorithm_.computeControl(input, reference, h);
  algorithm_status_ = output.status;
  if (!output.valid) {
    fail(ControllerStatus::kInvalidControlOutput);
    return;
  }
  if (circle_state_.load(std::memory_order_acquire) == 2 && circle_.completed())
    circle_state_.store(3, std::memory_order_release);
  calculated_torque_ = output.total_joint_torque;
  const auto limited = limitTorque(calculated_torque_, previous);
  torque_limited_ = !limited.isApprox(calculated_torque_, 0.0);
  writeTorque(limited);
  publishDiagnostics(time, h, state, wrench, ControllerStatus::kOk, true);
}

Vector7d GrindingCircleControllerMain::limitTorque(const Vector7d& calculated, const Vector7d& previous) const {
  Vector7d torque;
  for (std::size_t i = 0; i < kJointCount; ++i) {
    const double limit = parameters_.absolute_torque_limit[i];
    const double desired = std::clamp(calculated[i], -limit, limit);
    const double rate_limited = previous[i] + std::clamp(
        desired - previous[i], -parameters_.maximum_torque_step, parameters_.maximum_torque_step);
    torque[i] = std::clamp(rate_limited, -limit, limit);
  }
  return torque;
}

void GrindingCircleControllerMain::writeTorque(const Vector7d& torque) {
  if (!torque.allFinite() || joints_.size() != kJointCount) return;
  commanded_torque_ = torque;
  for (std::size_t i = 0; i < kJointCount; ++i) joints_[i].setCommand(torque[i]);
}

void GrindingCircleControllerMain::holdPrevious(const Vector7d& previous) {
  const Vector7d candidate = previous.allFinite() ? previous : commanded_torque_;
  const Vector7d limited = limitTorque(candidate, candidate);
  torque_limited_ = !limited.isApprox(candidate, 0.0);
  writeTorque(limited);
}

void GrindingCircleControllerMain::stopping(const ros::Time&) {
  running_.store(false, std::memory_order_release);
  const int circle_state = circle_state_.load();
  if (circle_state == 1 || circle_state == 2) circle_state_.store(5);
  safe_stop_completed_.store(false, std::memory_order_release);
}

bool GrindingCircleControllerMain::startCircle(std_srvs::Trigger::Request&, std_srvs::Trigger::Response& response) {
  if (!running_.load(std::memory_order_acquire) || safe_stop_requested_.load()) {
    response.success = false; response.message = "Controller is not running or is stopping."; return true;
  }
  int expected = 0;
  response.success = circle_state_.compare_exchange_strong(expected, 1);
  response.message = response.success ? "Circle start requested; check circle_status for running/rejected." : "Circle already requested or completed; reactivate controller to reset.";
  return true;
}
bool GrindingCircleControllerMain::circleStatus(std_srvs::Trigger::Request&, std_srvs::Trigger::Response& response) {
  const int state = circle_state_.load(std::memory_order_acquire);
  response.success = state != 4 && state != 5;
  switch (state) {
    case 0: response.message = "idle"; break;
    case 1: response.message = "start requested"; break;
    case 2: response.message = "running"; break;
    case 3: response.message = "completed"; break;
    case 4: response.message = "rejected: real position >3 mm from activation origin or joint speed >0.03 rad/s"; break;
    default: response.message = "interrupted: fault or safe return requested"; break;
  }
  return true;
}

bool GrindingCircleControllerMain::requestSafeStop(std_srvs::Trigger::Request&,
    std_srvs::Trigger::Response& response) {
  response.success = running_.load(std::memory_order_acquire);
  if (response.success) safe_stop_requested_.store(true, std::memory_order_release);
  response.message = response.success ? "Safe return requested; keep controller running." : "Controller is not running.";
  return true;
}

bool GrindingCircleControllerMain::safeStopStatus(std_srvs::Trigger::Request&,
    std_srvs::Trigger::Response& response) {
  response.success = running_.load() && safe_stop_completed_.load(std::memory_order_acquire);
  response.message = response.success ? "Initial joint position reached and settled."
      : (safe_stop_requested_.load() ? "Safe return in progress." : "Safe return not requested or controller stopped.");
  return true;
}

void GrindingCircleControllerMain::updateSafeReturn(const franka::RobotState& state,
    const ros::Time& time, double h, const Vector7d& previous) {
  const Vector7d q = Eigen::Map<const Vector7d>(state.q.data());
  const Vector7d dq = Eigen::Map<const Vector7d>(state.dq.data());
  if (!safe_return_active_) {
    safe_return_active_ = true;
    safe_return_started_ = time;
    return_start_ = q;
    settled_duration_ = 0;
  }
  const double u = std::clamp((time - safe_return_started_).toSec() / parameters_.safe_return_duration, 0.0, 1.0);
  const double blend = 10 * u*u*u - 15 * u*u*u*u + 6 * u*u*u*u*u;
  const double rate = (30*u*u - 60*u*u*u + 30*u*u*u*u) / parameters_.safe_return_duration;
  Vector7d coriolis;
  try {
    const auto c = model_handle_->getCoriolis();
    coriolis = Eigen::Map<const Vector7d>(c.data());
  } catch (const std::exception&) {
    safe_stop_completed_.store(false, std::memory_order_release);
    holdPrevious(previous);
    return;
  }
  const Vector7d displacement = initial_position_ - return_start_;
  calculated_torque_ = coriolis + parameters_.safe_return_position_gain.cwiseProduct(
      return_start_ + blend * displacement - q) +
      parameters_.safe_return_velocity_gain.cwiseProduct(rate * displacement - dq);
  if (!calculated_torque_.allFinite()) {
    safe_stop_completed_.store(false);
    holdPrevious(previous);
    return;
  }
  const auto limited = limitTorque(calculated_torque_, previous);
  torque_limited_ = !limited.isApprox(calculated_torque_, 0.0);
  writeTorque(limited);
  const bool settled = u >= 1.0 &&
      (initial_position_ - q).cwiseAbs().maxCoeff() <= parameters_.safe_return_position_tolerance &&
      dq.cwiseAbs().maxCoeff() <= parameters_.safe_return_velocity_tolerance;
  settled_duration_ = settled ? settled_duration_ + h : 0.0;
  safe_stop_completed_.store(settled && settled_duration_ >= parameters_.safe_return_settle_time,
                             std::memory_order_release);
}

void GrindingCircleControllerMain::wrenchCallback(const geometry_msgs::WrenchStampedConstPtr& message) {
  CircleWrenchSample sample;
  sample.stamp = message->header.stamp.isZero() ? ros::Time::now() : message->header.stamp;
  if (message->header.frame_id == parameters_.external_wrench_frame) {
    sample.wrench << message->wrench.force.x, message->wrench.force.y, message->wrench.force.z,
        message->wrench.torque.x, message->wrench.torque.y, message->wrench.torque.z;
    sample.wrench *= parameters_.external_wrench_sign;
    sample.valid = sample.wrench.allFinite();
  } else {
    ROS_WARN_STREAM_THROTTLE(1.0, "Grinding controller: rejected wrench frame '" << message->header.frame_id << "'.");
  }
  wrench_buffer_.writeFromNonRT(sample);
}

void GrindingCircleControllerMain::targetCallback(const geometry_msgs::PoseStampedConstPtr& message) {
  if (message->header.frame_id != parameters_.target_pose_frame) {
    ROS_WARN_STREAM_THROTTLE(1.0, "Grinding controller: rejected target frame '" << message->header.frame_id << "'.");
    return;
  }
  CircleTargetSample sample;
  sample.position << message->pose.position.x, message->pose.position.y, message->pose.position.z;
  sample.valid = sample.position.allFinite();
  if (!sample.valid) return;
  // Orientation is intentionally ignored: this controller has an XYZ task.
  std::lock_guard<std::mutex> guard(target_command_mutex_);
  sample.sequence = target_sequence_.fetch_add(1, std::memory_order_acq_rel) + 1;
  target_buffer_.writeFromNonRT(sample);
}

void GrindingCircleControllerMain::motionTargetCallback(const GrindingTargetConstPtr& message) {
  if (message->header.frame_id != parameters_.target_pose_frame) {
    ROS_WARN_STREAM_THROTTLE(1.0, "Grinding controller: rejected motion target frame '"
        << message->header.frame_id << "'.");
    return;
  }
  CircleTargetSample sample;
  sample.position << message->position.x, message->position.y, message->position.z;
  if (!sample.position.allFinite() || !std::isfinite(message->max_speed) ||
      message->max_speed <= 0.0) {
    ROS_WARN_THROTTLE(1.0, "Grinding controller: rejected invalid motion target or speed.");
    return;
  }
  sample.max_velocity = parameters_.trajectory_max_velocity.cwiseMin(
      Vector3d::Constant(message->max_speed));
  sample.speed_override = true;
  sample.valid = true;
  std::lock_guard<std::mutex> guard(target_command_mutex_);
  sample.sequence = target_sequence_.fetch_add(1, std::memory_order_acq_rel) + 1;
  target_buffer_.writeFromNonRT(sample);
}

void GrindingCircleControllerMain::setupTrackingGains(ros::NodeHandle& nh) {
  if (algorithm_parameters_.cartesian_tracking_enabled) {
    ROS_WARN("Grinding controller: joint tracking gain GUI values are unused in Cartesian mode; Cartesian gains are loaded at startup.");
  }
  applied_gains_.velocity = algorithm_parameters_.tracking_velocity_gain.diagonal();
  applied_gains_.position = algorithm_parameters_.tracking_position_gain.diagonal();
  applied_gains_.integral = algorithm_parameters_.tracking_integral_gain.diagonal();
  applied_gains_.task_stiffness = algorithm_parameters_.task_stiffness.diagonal();
  applied_gains_.task_damping = algorithm_parameters_.task_damping.diagonal();
  applied_gains_.ramp_duration = parameters_.tracking_gain_ramp_duration;
  target_gains_ = ramp_start_ = applied_gains_;
  ramp_elapsed_ = applied_gains_.ramp_duration;
  gain_buffer_.writeFromNonRT(applied_gains_);
  gain_nh_ = ros::NodeHandle(nh, "tracking_gains");
  gain_server_ = std::make_unique<dynamic_reconfigure::Server<GrindingTrackingGainsConfig>>(gain_mutex_, gain_nh_);
  last_gain_config_ = configFromCommand(applied_gains_);
  gain_server_->updateConfig(last_gain_config_);
  gain_server_->setCallback([this](GrindingTrackingGainsConfig& config, std::uint32_t level) {
    trackingGainsCallback(config, level);
  });
}

void GrindingCircleControllerMain::trackingGainsCallback(
    GrindingTrackingGainsConfig& config, std::uint32_t) {
  auto command = commandFromConfig(config);
  if (!command.velocity.allFinite() || !command.position.allFinite() ||
      !command.integral.allFinite() || !command.task_stiffness.allFinite() ||
      !command.task_damping.allFinite() || !std::isfinite(command.ramp_duration) ||
      command.ramp_duration < 0.01 || command.ramp_duration > 10 ||
      (command.velocity.array() < 0).any() || (command.velocity.array() > 500).any() ||
      (command.position.array() < 0).any() || (command.position.array() > 500).any() ||
      (command.integral.array() < 0).any() || (command.integral.array() > 200).any() ||
      (command.task_stiffness.array() < 0).any() ||
      (command.task_stiffness.array() > 2000).any() ||
      (command.task_damping.array() < 0).any() ||
      (command.task_damping.array() > 500).any()) {
    config = last_gain_config_;
    ROS_WARN("Grinding controller: rejected nonfinite or out-of-range tracking gain command.");
    return;
  }
  if (algorithm_parameters_.cartesian_tracking_enabled) {
    const auto previous = commandFromConfig(last_gain_config_);
    if (!command.velocity.isApprox(previous.velocity, 0.0) ||
        !command.position.isApprox(previous.position, 0.0) ||
        !command.integral.isApprox(previous.integral, 0.0)) {
      ROS_WARN("Grinding controller: joint tracking gains are inactive in Cartesian mode; use the Cartesian startup parameters.");
      command.velocity = previous.velocity;
      command.position = previous.position;
      command.integral = previous.integral;
      config = configFromCommand(command);
    }
  }
  command.sequence = gain_sequence_.fetch_add(1, std::memory_order_acq_rel) + 1;
  gain_buffer_.writeFromNonRT(command);
  config.reset_integral = false;
  last_gain_config_ = config;
}

bool GrindingCircleControllerMain::updateTrackingGains(double h) {
  const auto* command = gain_buffer_.readFromRT();
  if (command && command->sequence != active_gain_sequence_) {
    ramp_start_ = applied_gains_;
    target_gains_ = *command;
    ramp_elapsed_ = 0;
    active_gain_sequence_ = command->sequence;
    if (command->reset_integral) algorithm_.resetTrackingIntegral();
  }
  ramp_elapsed_ = std::min(target_gains_.ramp_duration, ramp_elapsed_ + h);
  const double blend = ramp_elapsed_ / target_gains_.ramp_duration;
  applied_gains_.velocity = ramp_start_.velocity + blend * (target_gains_.velocity-ramp_start_.velocity);
  applied_gains_.position = ramp_start_.position + blend * (target_gains_.position-ramp_start_.position);
  applied_gains_.integral = ramp_start_.integral + blend * (target_gains_.integral-ramp_start_.integral);
  applied_gains_.task_stiffness = ramp_start_.task_stiffness +
      blend * (target_gains_.task_stiffness-ramp_start_.task_stiffness);
  applied_gains_.task_damping = ramp_start_.task_damping +
      blend * (target_gains_.task_damping-ramp_start_.task_damping);
  return algorithm_.setControlGains(applied_gains_.velocity, applied_gains_.position,
      applied_gains_.integral, applied_gains_.task_stiffness, applied_gains_.task_damping);
}

void GrindingCircleControllerMain::publishDiagnostics(const ros::Time& time, double h,
    const franka::RobotState& state, const CircleWrenchSample* wrench,
    ControllerStatus status, bool valid) {
  ++cycle_;
  if (!diagnostics_ || !diagnostics_->trylock()) {
    ++publish_drops_;
    return;
  }
  auto& msg = diagnostics_->msg_;
  const auto& d = algorithm_.diagnostics();
  msg.cartesian_tracking_enabled = d.cartesian_tracking_enabled;
  for (std::size_t i = 0; i < 6; ++i) {
    msg.cartesian_tracking_error[i] = d.cartesian_tracking_error[i];
    msg.cartesian_tracking_velocity_error[i] = d.cartesian_tracking_velocity_error[i];
    msg.cartesian_tracking_integral[i] = d.cartesian_tracking_integral[i];
    msg.cartesian_compensation_wrench[i] = d.cartesian_compensation_wrench[i];
    msg.cartesian_tracking_velocity_gain[i] = algorithm_parameters_.cartesian_tracking_velocity_gain(i, i);
    msg.cartesian_tracking_position_gain[i] = algorithm_parameters_.cartesian_tracking_position_gain(i, i);
    msg.cartesian_tracking_integral_gain[i] = algorithm_parameters_.cartesian_tracking_integral_gain(i, i);
  }
  for (std::size_t i = 0; i < 3; ++i) {
    msg.p[i] = d.p[i];
    msg.dp[i] = d.dp[i];
    msg.p_des[i] = d.p_des[i];
    msg.dp_des[i] = d.dp_des[i];
    msg.ddp_des[i] = d.ddp_des[i];
    msg.p_n[i] = d.p_n[i];
    msg.dp_n[i] = d.dp_n[i];
    msg.p_des_minus_p_n[i] = d.p_des_minus_p_n[i];
    msg.p_des_minus_p[i] = d.p_des_minus_p[i];
    msg.p_n_minus_p[i] = d.p_n_minus_p[i];
    msg.external_force[i] = d.external_force[i];
    msg.external_moment[i] = d.external_moment[i];
    msg.orientation_error[i] = d.orientation_error[i];
    msg.nominal_orientation_error[i] = d.nominal_orientation_error[i];
    msg.angular_velocity[i] = d.angular_velocity[i];
    msg.nominal_angular_velocity[i] = d.nominal_angular_velocity[i];
    msg.task_stiffness[i] = applied_gains_.task_stiffness[i];
    msg.task_damping[i] = applied_gains_.task_damping[i];
    msg.nullspace_task_leakage[i] = d.nullspace_task_leakage[i];
    msg.nominal_nullspace_task_leakage[i] = d.nominal_nullspace_task_leakage[i];
  }
  for (std::size_t i = 0; i < 7; ++i) {
    msg.q[i] = d.q[i];
    msg.dq[i] = d.dq[i];
    msg.nominal_q[i] = d.nominal_q[i];
    msg.nominal_dq[i] = d.nominal_dq[i];
    msg.nominal_q_next[i] = d.nominal_q_next[i];
    msg.nominal_dq_next[i] = d.nominal_dq_next[i];
    msg.nominal_ddq[i] = d.nominal_ddq[i];
    msg.tracking_error[i] = d.tracking_error[i];
    msg.tracking_velocity_error[i] = d.tracking_velocity_error[i];
    msg.tracking_error_integral[i] = d.tracking_error_integral[i];
    msg.tracking_velocity_gain[i] = d.tracking_velocity_gain[i];
    msg.tracking_position_gain[i] = d.tracking_position_gain[i];
    msg.tracking_integral_gain[i] = d.tracking_integral_gain[i];
    msg.external_joint_torque[i] = d.external_joint_torque[i];
    msg.nominal_control_torque[i] = d.nominal_control_torque[i];
    msg.compensation_torque[i] = d.compensation_torque[i];
    msg.auxiliary_torque[i] = d.auxiliary_torque[i];
    msg.orientation_torque[i] = d.orientation_torque[i];
    msg.bidirectional_torque[i] = d.bidirectional_torque[i];
    msg.nominal_bidirectional_torque_applied[i] = d.nominal_bidirectional_torque_applied[i];
    msg.nullspace_torque[i] = d.nullspace_torque[i];
    msg.nominal_nullspace_torque[i] = d.nominal_nullspace_torque[i];
  }
  msg.alpha = d.alpha;
  msg.alpha_previous = d.alpha_previous;
  msg.alpha_dot = d.alpha_dot;
  msg.rho = d.rho;
  msg.rho_previous = d.rho_previous;
  msg.rho_dot = d.rho_dot;
  msg.rho_energy_candidate = d.rho_energy_candidate;
  msg.gamma = d.gamma;
  msg.beta = d.beta;
  msg.beta_requested = d.beta_requested;
  msg.tank_charge_switch = d.tank_charge_switch;
  msg.stiffness_recovery_switch = d.stiffness_recovery_switch;
  msg.tank_at_lower_bound = d.tank_at_lower_bound;
  msg.rho_energy_candidate_valid = d.rho_energy_candidate_valid;
  msg.rho_within_bounds = d.rho_within_bounds;
  msg.real_energy_constraint_satisfied = d.real_energy_constraint_satisfied;
  msg.beta_saturated = d.beta_saturated;
  msg.motion_power_limit_satisfied = d.motion_power_limit_satisfied;
  msg.tank_below_lower_bound = d.tank_below_lower_bound;
  msg.tank_zero_clamped = d.tank_zero_clamped;
  msg.tank_upper_clamped = d.tank_upper_clamped;
  msg.external_error_power_a = d.external_error_power_a;
  msg.compensation_error_power_b = d.compensation_error_power_b;
  msg.task_power_preview = d.task_power_preview;
  msg.task_power_unscaled = d.task_power_unscaled;
  msg.spring_power = d.gamma * d.task_power_unscaled;
  msg.task_power = d.task_power;
  msg.damping_power = d.damping_power;
  msg.gamma_dissipation_power = d.gamma_dissipation_power;
  msg.bidirectional_power = d.bidirectional_power;
  msg.storage_difference_a = d.storage_difference_a;
  msg.alpha_accounting_coefficient = d.alpha_accounting_coefficient;
  msg.potential_coefficient_b = d.potential_coefficient_b;
  msg.alpha_change_energy = d.alpha_change_energy;
  msg.rho_change_energy = d.rho_change_energy;
  msg.alpha_change_power = d.alpha_change_power;
  msg.rho_change_power = d.rho_change_power;
  msg.bidirectional_draw_power = d.bidirectional_draw_power;
  msg.alpha_draw_power = d.alpha_draw_power;
  msg.rho_draw_power = d.rho_draw_power;
  msg.reference_input_power = d.reference_input_power;
  msg.nullspace_power = d.nullspace_power;
  msg.nominal_nullspace_power = d.nominal_nullspace_power;
  msg.weighted_nullspace_power = d.weighted_nullspace_power;
  msg.nominal_storage = d.nominal_storage;
  msg.real_storage = d.real_storage;
  msg.blended_storage = d.blended_storage;
  msg.real_kinetic_energy = d.real_kinetic_energy;
  msg.nominal_unscaled_potential = d.nominal_unscaled_potential;
  msg.real_unscaled_potential = d.real_unscaled_potential;
  msg.real_energy = d.real_energy;
  msg.real_energy_at_rho_one = d.real_energy_at_rho_one;
  msg.motion_power_at_beta_one = d.motion_power_at_beta_one;
  msg.motion_power = d.motion_power;
  msg.tank_energy_before = d.tank_energy_before;
  msg.tank_energy_unclamped = d.tank_energy_unclamped;
  msg.tank_energy = d.tank_energy;
  msg.tank_recovery_power = d.tank_recovery_power;
  msg.tank_charge_power = d.tank_charge_power;
  msg.tank_draw_power = d.tank_draw_power;
  msg.tank_net_power = d.tank_net_power;
  msg.tank_clamp_energy_correction = d.tank_clamp_energy_correction;
  msg.header.stamp = time;
  msg.run_id = run_id_;
  msg.cycle = cycle_;
  msg.publish_drops = publish_drops_;
  msg.status = static_cast<std::uint8_t>(status);
  msg.algorithm_status = static_cast<std::uint8_t>(algorithm_status_);
  msg.diagnostics_valid = valid;
  msg.period = h;
  msg.wrench_valid = wrench && wrench->valid;
  msg.wrench_age = msg.wrench_valid ? time.toSec() - wrench->stamp.toSec() : -1.0;
  msg.wrench_fresh = wrenchFresh(wrench, time);
  msg.trajectory_active = circle_state_.load(std::memory_order_acquire) == 2;
  msg.torque_limited = torque_limited_;
  for (std::size_t i = 0; i < 3; ++i) {
    msg.p_goal[i] = goal_[i];
    msg.trajectory_velocity_limit[i] = active_trajectory_max_velocity_[i];
  }
  for (std::size_t i = 0; i < 6; ++i) msg.wrench[i] = msg.wrench_valid ? wrench->wrench[i] : 0.0;
  for (std::size_t i = 0; i < kJointCount; ++i) {
    msg.q[i] = state.q[i]; msg.dq[i] = state.dq[i];
    msg.previous_torque[i] = state.tau_J_d[i];
    msg.measured_torque[i] = state.tau_J[i];
    msg.estimated_external_joint_torque[i] = state.tau_ext_hat_filtered[i];
    msg.calculated_torque[i] = calculated_torque_[i];
    msg.commanded_torque[i] = commanded_torque_[i];
    msg.tracking_velocity_gain[i] = applied_gains_.velocity[i];
    msg.tracking_position_gain[i] = applied_gains_.position[i];
    msg.tracking_integral_gain[i] = applied_gains_.integral[i];
  }
  diagnostics_->unlockAndPublish();
}

}  // namespace grinding_experiment

PLUGINLIB_EXPORT_CLASS(grinding_experiment::GrindingCircleControllerMain,
                       controller_interface::ControllerBase)
