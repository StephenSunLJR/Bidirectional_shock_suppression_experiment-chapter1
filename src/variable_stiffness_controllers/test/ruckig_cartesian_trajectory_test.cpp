#include <gtest/gtest.h>

#include "ruckig_cartesian_trajectory.h"

namespace variable_stiffness_controllers {
namespace {

TEST(RuckigCartesianTrajectoryTest, ReachesFixedTargetWithinVelocityLimits) {
  const Eigen::Vector3d max_acceleration(0.08, 0.08, 0.08);
  const Eigen::Vector3d max_jerk(0.3, 0.3, 0.3);
  const Eigen::Vector3d max_velocity(0.03, 0.02, 0.01);
  const Eigen::Vector3d current(0.30, 0.00, 0.60);
  const Eigen::Vector3d target(0.35, -0.02, 0.61);
  RuckigCartesianTrajectory trajectory(0.001, max_acceleration, max_jerk);
  CartesianTrajectoryPoint initial;
  initial.position = current;

  ASSERT_TRUE(trajectory.start(initial, target, max_velocity));
  CartesianTrajectoryPoint point;
  bool finished = false;
  std::size_t iterations = 0;
  while (!finished && iterations++ < 20000) {
    ASSERT_TRUE(trajectory.update(&point, &finished));
    EXPECT_TRUE(point.position.allFinite());
    EXPECT_TRUE((point.velocity.cwiseAbs().array() <=
                 max_velocity.array() + 1.0e-9)
                    .all());
  }

  EXPECT_TRUE(finished);
  EXPECT_FALSE(trajectory.active());
  EXPECT_TRUE(point.position.isApprox(target, 1.0e-12));
  EXPECT_NEAR(point.velocity.norm(), 0.0, 1.0e-12);
}

TEST(RuckigCartesianTrajectoryTest, RejectsNonPositiveVelocityLimit) {
  RuckigCartesianTrajectory trajectory(
      0.001, Eigen::Vector3d::Constant(0.08),
      Eigen::Vector3d::Constant(0.3));
  CartesianTrajectoryPoint initial;
  EXPECT_FALSE(trajectory.start(initial,
                                Eigen::Vector3d::Ones(),
                                Eigen::Vector3d(0.03, 0.0, 0.03)));
}

TEST(RuckigCartesianTrajectoryTest, ReplanPreservesCommandedReferenceState) {
  constexpr double kPeriod = 0.001;
  const Eigen::Vector3d max_acceleration = Eigen::Vector3d::Constant(0.08);
  const Eigen::Vector3d max_jerk = Eigen::Vector3d::Constant(0.3);
  const Eigen::Vector3d max_velocity = Eigen::Vector3d::Constant(0.03);
  RuckigCartesianTrajectory trajectory(kPeriod, max_acceleration, max_jerk);

  CartesianTrajectoryPoint point;
  point.position << 0.30, 0.00, 0.60;
  ASSERT_TRUE(trajectory.start(
      point, Eigen::Vector3d(0.40, 0.02, 0.62), max_velocity));
  bool finished = false;
  for (std::size_t i = 0; i < 700; ++i) {
    ASSERT_TRUE(trajectory.update(&point, &finished));
    ASSERT_FALSE(finished);
  }

  const CartesianTrajectoryPoint before_replan = point;
  ASSERT_TRUE(trajectory.start(
      before_replan, Eigen::Vector3d(0.34, -0.03, 0.59), max_velocity));
  ASSERT_TRUE(trajectory.update(&point, &finished));

  // A new final goal may change jerk, but must not reset p/v/a to the actual
  // robot state or to zero. Ruckig's first new sample remains continuous.
  EXPECT_TRUE((point.acceleration - before_replan.acceleration)
                  .cwiseAbs()
                  .array()
                  .operator<=(max_jerk.array() * kPeriod + 1.0e-9)
                  .all());
  EXPECT_TRUE((point.velocity - before_replan.velocity)
                  .cwiseAbs()
                  .array()
                  .operator<=(max_acceleration.array() * kPeriod + 1.0e-9)
                  .all());
  EXPECT_TRUE((point.position - before_replan.position)
                  .cwiseAbs()
                  .array()
                  .operator<=(max_velocity.array() * kPeriod + 1.0e-9)
                  .all());
}

}  // namespace
}  // namespace variable_stiffness_controllers

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
