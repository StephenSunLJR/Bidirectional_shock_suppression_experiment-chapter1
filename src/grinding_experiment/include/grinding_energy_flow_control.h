#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

#include <Eigen/Core>
#include <Eigen/Geometry>

namespace grinding_experiment {

inline constexpr std::size_t kJointCount = 7;
inline constexpr std::size_t kTaskDimension = 3;
inline constexpr double kUnsetParameter = std::numeric_limits<double>::quiet_NaN();

using Vector3d = Eigen::Vector3d;
using Vector6d = Eigen::Matrix<double, 6, 1>;
using Vector7d = Eigen::Matrix<double, 7, 1>;
using Matrix3d = Eigen::Matrix3d;
using Matrix6d = Eigen::Matrix<double, 6, 6>;
using Matrix7d = Eigen::Matrix<double, 7, 7>;
using Matrix37d = Eigen::Matrix<double, 3, 7>;
using Matrix67d = Eigen::Matrix<double, 6, 7>;

enum class AlgorithmStatus : std::uint8_t {
  kOk = 0,
  kNotInitialized = 1,
  kInvalidParameters = 2,
  kInvalidInput = 3,
  kInvalidModel = 4,
  kInvalidRhoCalculation = 5,
  kInvalidOutput = 6,
};

enum class ControllerStatus : std::uint8_t {
  kOk = 0,
  kStaleOrInvalidWrench = 1,
  kInvalidStateOrModel = 2,
  kInvalidTargetOrTrajectory = 3,
  kInvalidControlOutput = 4,
  kSafeReturn = 5,
  kInvalidParameters = 6,
};

// All task vectors use base axes and the model end-effector origin.
// This is the current Ruckig reference, not the final UI goal.
struct ControlTarget {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Vector3d position{Vector3d::Zero()};            // m
  Vector3d velocity{Vector3d::Zero()};            // m/s; reference diagnostic
  Vector3d acceleration{Vector3d::Zero()};        // m/s^2; no feedforward term
};

struct ModelConfiguration {
  std::array<double, 9> total_inertia{};
  double total_mass{0.0};
  std::array<double, 3> flange_to_com{};
  // Column-major homogeneous transforms, matching Franka's model interface.
  std::array<double, 16> flange_to_end_effector{
      1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
  std::array<double, 16> end_effector_to_stiffness{
      1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
};

struct RobotModelState {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Matrix7d mass{Matrix7d::Identity()};
  Vector7d coriolis{Vector7d::Zero()};             // C(q,dq)*dq, Nm
  Matrix37d linear_jacobian{Matrix37d::Zero()};
  Matrix37d angular_jacobian{Matrix37d::Zero()};
  Eigen::Affine3d end_effector_transform{Eigen::Affine3d::Identity()};
  Vector3d linear_velocity{Vector3d::Zero()};     // J_p*dq, m/s
  Vector3d angular_velocity{Vector3d::Zero()};     // base axes, rad/s
};

class RobotModelProvider {
 public:
  virtual ~RobotModelProvider() = default;
  virtual bool compute(const Vector7d& joint_position,
                       const Vector7d& joint_velocity,
                       const ModelConfiguration& configuration,
                       RobotModelState* model) const = 0;
};

struct ControlInput {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Vector7d joint_position{Vector7d::Zero()};
  Vector7d joint_velocity{Vector7d::Zero()};
  Vector3d external_force{Vector3d::Zero()};      // environment-on-robot, base, N
  Vector3d external_moment{Vector3d::Zero()};     // EE origin, base, Nm
  RobotModelState real_model{};
  ModelConfiguration model_configuration{};
};

// Diagonal matrices are loaded from the corresponding YAML vectors.
// These reference gains come from the current bidirectional configuration.
struct GrindingEnergyFlowParameters {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Matrix3d task_stiffness{600.0 * Matrix3d::Identity()};
  Matrix3d task_damping{60.0 * Matrix3d::Identity()};
  double nominal_orientation_stiffness{0.0};
  double nominal_orientation_damping{0.0};
  double real_orientation_stiffness{0.0};
  double real_orientation_damping{0.0};
  bool cartesian_tracking_enabled{false};
  Matrix6d cartesian_tracking_velocity_gain{Matrix6d::Zero()};
  Matrix6d cartesian_tracking_position_gain{Matrix6d::Zero()};
  Matrix6d cartesian_tracking_integral_gain{Matrix6d::Zero()};
  Vector6d cartesian_tracking_integral_limit{Vector6d::Zero()};
  Matrix7d tracking_velocity_gain{
      (Vector7d() << 60, 60, 60, 30, 30, 30, 0).finished().asDiagonal()};
  Matrix7d tracking_position_gain{
      (Vector7d() << 15, 15, 15, 15, 15, 15, 10).finished().asDiagonal()};
  Matrix7d tracking_integral_gain{
      (Vector7d() << 5, 5, 5, 5, 5, 5, 0).finished().asDiagonal()};
  Vector7d tracking_integral_limit{Vector7d::Constant(1.5)};
  Matrix7d nullspace_stiffness{10.0 * Matrix7d::Identity()};
  Matrix7d nullspace_damping{6.3249 * Matrix7d::Identity()};
  double nullspace_projection_damping{0.01};

  double tank_initial_energy{1.0};               // J
  double tank_lower_bound{0.1};                  // positive switching threshold, J
  double tank_upper_bound{1.0};                  // J
  double damping_recovery_ratio{1.0};            // sigma in [0,1]
  double alpha_power_a_min{0.0};                 // W, alpha decision threshold
  double alpha_power_b_min{0.0};                 // W, alpha decision threshold
  // Required experiment settings: no numerical values have been selected yet.
  double rho_min{kUnsetParameter};
  double maximum_real_energy{kUnsetParameter};   // E_max, J
  double compensation_energy_budget{kUnsetParameter};  // E_comp_bar, J
  double spring_power_limit{kUnsetParameter};    // fixed gamma power ceiling, W
  double motion_power_limit{kUnsetParameter};    // P_bar for beta, W
  double beta_max{kUnsetParameter};              // >= 1, saturation with release
};

// Non-ROS representation of the future adapter's YAML settings.
struct ControllerParameters {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  std::string arm_id{"panda"};
  std::array<std::string, kJointCount> joint_names{
      "panda_joint1", "panda_joint2", "panda_joint3", "panda_joint4",
      "panda_joint5", "panda_joint6", "panda_joint7"};
  std::string external_wrench_source{"topic"};  // topic or franka_state
  std::string external_wrench_topic{"/ft_sensor/wrench"};
  std::string external_wrench_frame{"panda_EE"};
  bool external_wrench_in_end_effector_frame{true};
  double external_wrench_timeout{0.02};
  double external_wrench_sign{1.0};
  bool require_external_wrench{true};
  std::string target_pose_topic{"target_pose"};
  std::string target_motion_topic{"target_motion"};
  std::string target_pose_frame{"panda_link0"};
  bool trajectory_enabled{true};
  double trajectory_control_period{0.001};
  Vector3d trajectory_max_velocity{Vector3d::Constant(0.1)};
  Vector3d trajectory_max_acceleration{Vector3d::Constant(0.3)};
  Vector3d trajectory_max_jerk{Vector3d::Constant(1.0)};
  double tracking_gain_ramp_duration{1.0};
  double maximum_torque_step{1.0};               // Nm per update, not Nm/s
  Vector7d absolute_torque_limit{
      (Vector7d() << 30, 30, 30, 30, 8, 8, 8).finished()};
  double safe_return_duration{5.0};
  Vector7d safe_return_position_gain{
      (Vector7d() << 40, 40, 40, 35, 20, 15, 10).finished()};
  Vector7d safe_return_velocity_gain{
      (Vector7d() << 8, 8, 8, 7, 5, 4, 3).finished()};
  double safe_return_position_tolerance{0.02};
  double safe_return_velocity_tolerance{0.05};
  double safe_return_settle_time{0.5};
};

struct NominalRobotState {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Vector7d joint_position{Vector7d::Zero()};
  Vector7d joint_velocity{Vector7d::Zero()};
};

// Persistent values at the start of the next cycle, committed only on success.
struct ControlState {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  NominalRobotState nominal{};
  Vector7d nullspace_reference{Vector7d::Zero()};
  Matrix3d orientation_reference{Matrix3d::Identity()};
  Vector7d tracking_error_integral{Vector7d::Zero()};
  Vector6d cartesian_tracking_integral{Vector6d::Zero()};
  double alpha{0.0};
  double rho{1.0};
  double gamma{1.0};
  double beta{1.0};
  double tank_energy{0.0};                       // initialized from parameters
};

struct ControlOutput {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Vector7d total_joint_torque{Vector7d::Zero()};  // before hardware limiting
  AlgorithmStatus status{AlgorithmStatus::kNotInitialized};
  bool valid{false};
};

// Mirrors the algorithm section of GrindingDiagnostics.msg. Values use one
// pre-integration snapshot; only explicitly named *_next values are advanced.
struct ControlDiagnostics {
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Vector3d p{Vector3d::Zero()};
  Vector3d dp{Vector3d::Zero()};
  Vector3d p_des{Vector3d::Zero()};
  Vector3d dp_des{Vector3d::Zero()};
  Vector3d ddp_des{Vector3d::Zero()};
  Vector3d p_n{Vector3d::Zero()};
  Vector3d dp_n{Vector3d::Zero()};
  Vector3d p_des_minus_p_n{Vector3d::Zero()};
  Vector3d p_des_minus_p{Vector3d::Zero()};
  Vector3d p_n_minus_p{Vector3d::Zero()};
  Vector3d external_force{Vector3d::Zero()};
  Vector3d external_moment{Vector3d::Zero()};
  Vector3d orientation_error{Vector3d::Zero()};
  Vector3d nominal_orientation_error{Vector3d::Zero()};
  Vector3d angular_velocity{Vector3d::Zero()};
  Vector3d nominal_angular_velocity{Vector3d::Zero()};
  Vector7d orientation_torque{Vector7d::Zero()};
  Vector7d q{Vector7d::Zero()};
  Vector7d dq{Vector7d::Zero()};
  Vector7d nominal_q{Vector7d::Zero()};
  Vector7d nominal_dq{Vector7d::Zero()};
  Vector7d nominal_q_next{Vector7d::Zero()};
  Vector7d nominal_dq_next{Vector7d::Zero()};
  Vector7d nominal_ddq{Vector7d::Zero()};
  Vector7d tracking_error{Vector7d::Zero()};
  Vector7d tracking_velocity_error{Vector7d::Zero()};
  Vector7d tracking_error_integral{Vector7d::Zero()};
  Vector7d tracking_velocity_gain{Vector7d::Zero()};
  Vector7d tracking_position_gain{Vector7d::Zero()};
  Vector7d tracking_integral_gain{Vector7d::Zero()};
  Vector7d external_joint_torque{Vector7d::Zero()};
  Vector7d nominal_control_torque{Vector7d::Zero()};
  Vector7d compensation_torque{Vector7d::Zero()};
  Vector7d auxiliary_torque{Vector7d::Zero()};
  Vector7d bidirectional_torque{Vector7d::Zero()};  // nominal feedback at k; mapping differs in Cartesian mode
  Vector7d nominal_bidirectional_torque_applied{Vector7d::Zero()}; // velocity at k+1
  Vector6d cartesian_tracking_error{Vector6d::Zero()};
  Vector6d cartesian_tracking_velocity_error{Vector6d::Zero()};
  Vector6d cartesian_tracking_integral{Vector6d::Zero()};
  Vector6d cartesian_compensation_wrench{Vector6d::Zero()};
  bool cartesian_tracking_enabled{false};
  Vector7d nullspace_torque{Vector7d::Zero()};
  Vector7d nominal_nullspace_torque{Vector7d::Zero()};
  Vector3d nullspace_task_leakage{Vector3d::Zero()};
  Vector3d nominal_nullspace_task_leakage{Vector3d::Zero()};

  double alpha{0.0};
  double alpha_previous{0.0};
  double alpha_dot{0.0};
  double rho{1.0};
  double rho_previous{1.0};
  double rho_dot{0.0};
  double rho_energy_candidate{0.0};
  double gamma{1.0};
  double beta{1.0};
  double beta_requested{1.0};
  bool tank_charge_switch{true};                // S_T
  bool stiffness_recovery_switch{true};         // K_T
  bool tank_at_lower_bound{false};              // evaluated before energy update
  bool rho_energy_candidate_valid{false};       // candidate is evaluated lazily
  bool rho_within_bounds{false};
  bool real_energy_constraint_satisfied{false};
  bool beta_saturated{false};
  bool motion_power_limit_satisfied{false};
  bool tank_below_lower_bound{false};           // after energy update
  bool tank_zero_clamped{false};
  bool tank_upper_clamped{false};

  double external_error_power_a{0.0};
  double compensation_error_power_b{0.0};
  double task_power_preview{0.0};               // rho_previous, before K_T
  double task_power_unscaled{0.0};              // P_task,0 with applied rho
  double task_power{0.0};                       // switched bookkeeping P_task
  double damping_power{0.0};                    // P_D with applied beta
  double gamma_dissipation_power{0.0};          // P_G
  double bidirectional_power{0.0};              // signed P_B
  double storage_difference_a{0.0};             // S_r-S_n with applied rho
  double alpha_accounting_coefficient{0.0};     // S_r-S_n with rho_previous
  double potential_coefficient_b{0.0};          // weighted unscaled potentials
  double alpha_change_energy{0.0};              // J, before positive-part operation
  double rho_change_energy{0.0};                // J, before positive-part operation
  double alpha_change_power{0.0};               // signed alpha_change_energy / h
  double rho_change_power{0.0};                 // signed rho_change_energy / h
  double bidirectional_draw_power{0.0};         // [P_B]+
  double alpha_draw_power{0.0};                 // [alpha_change_power]+
  double rho_draw_power{0.0};                   // [rho_change_power]+
  double reference_input_power{0.0};            // monitored, excluded from tank
  double nullspace_power{0.0};                  // monitored, excluded from tank
  double nominal_nullspace_power{0.0};
  double weighted_nullspace_power{0.0};
  double nominal_storage{0.0};                  // PDF storage; no posture energy
  double real_storage{0.0};
  double blended_storage{0.0};
  double real_kinetic_energy{0.0};
  double nominal_unscaled_potential{0.0};
  double real_unscaled_potential{0.0};
  double real_energy{0.0};                      // T_r + rho U_r,0 + E_comp_bar
  double real_energy_at_rho_one{0.0};
  double motion_power_at_beta_one{0.0};
  double motion_power{0.0};                     // calculated, before torque limiting
  double tank_energy_before{0.0};
  double tank_energy_unclamped{0.0};
  double tank_energy{0.0};                      // committed end-of-cycle value
  double tank_recovery_power{0.0};              // negative parts of PB and parameter powers
  double tank_charge_power{0.0};                // S_T*sigma*P_D plus recovered power
  double tank_draw_power{0.0};
  double tank_net_power{0.0};
  double tank_clamp_energy_correction{0.0};     // clipping correction, not recharge
};

// ROS-independent implementation. Failed cycles leave state and the last valid
// diagnostics unchanged; callers must use ControlOutput::valid/status.
// configure() rejects unset/non-finite required experiment parameters.
class GrindingEnergyFlowControl {
 public:
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  bool configure(const GrindingEnergyFlowParameters& parameters,
                 const RobotModelProvider* model_provider);
  bool initialize(const ControlInput& initial_input,
                  const ControlTarget& initial_target);
  ControlOutput computeControl(const ControlInput& input,
                               const ControlTarget& target, double period);
  bool setTrackingGains(const Vector7d& velocity_gain,
                        const Vector7d& position_gain,
                        const Vector7d& integral_gain);
  bool setControlGains(const Vector7d& velocity_gain,
                       const Vector7d& position_gain,
                       const Vector7d& integral_gain,
                       const Vector3d& task_stiffness,
                       const Vector3d& task_damping);
  void resetTrackingIntegral();
  const ControlDiagnostics& diagnostics() const { return diagnostics_; }
  const ControlState& state() const { return state_; }

 private:
  GrindingEnergyFlowParameters parameters_{};
  const RobotModelProvider* model_provider_{nullptr};
  ControlState state_{};
  ControlDiagnostics diagnostics_{};
  bool configured_{false};
  bool initialized_{false};
};

}  // namespace grinding_experiment
