#include "linear_cartesian_trajectory.h"
#include <Eigen/Geometry>
#include <gtest/gtest.h>

namespace grinding_experiment {
TEST(LinearTrajectory, StraightLineAndAxisLimitsWithSmoothEndpoints) {
  const Eigen::Vector3d a(0.1, 0.2, 0.3), j(0.5, 0.6, 0.7), v(0.03, 0.04, 0.05);
  LinearCartesianTrajectory trajectory(a, j);
  CartesianTrajectoryPoint point;
  point.position = Eigen::Vector3d(0.2, -0.1, 0.4);
  const Eigen::Vector3d origin = point.position, delta(0.08, -0.05, 0.03);
  ASSERT_TRUE(trajectory.start(point, origin + delta, v));
  bool finished = false;
  Eigen::Vector3d previous_acceleration = Eigen::Vector3d::Zero();
  int steps = 0;
  while (!finished && steps++ < 20000) {
    ASSERT_TRUE(trajectory.update(0.001, &point, &finished));
    EXPECT_LT((point.position - origin).cross(delta).norm(), 1e-12);
    for (int i = 0; i < 3; ++i) {
      EXPECT_LE(std::abs(point.velocity[i]), v[i] + 1e-10);
      EXPECT_LE(std::abs(point.acceleration[i]), a[i] + 1e-10);
      EXPECT_LE(std::abs(point.acceleration[i] - previous_acceleration[i]), j[i] * 0.001 + 1e-9);
    }
    previous_acceleration = point.acceleration;
  }
  EXPECT_TRUE(finished);
  EXPECT_TRUE(point.position.isApprox(origin + delta, 1e-12));
  EXPECT_DOUBLE_EQ(point.velocity.norm(), 0.0);
  EXPECT_DOUBLE_EQ(point.acceleration.norm(), 0.0);
}

TEST(LinearTrajectory, RejectsUnsafeReplanAndInvalidLimits) {
  LinearCartesianTrajectory trajectory(Eigen::Vector3d::Ones(), Eigen::Vector3d::Ones());
  CartesianTrajectoryPoint point;
  point.velocity.x() = 0.1;
  EXPECT_FALSE(trajectory.start(point, Eigen::Vector3d::Ones(), Eigen::Vector3d::Ones()));
  point.velocity.setZero();
  EXPECT_FALSE(trajectory.start(point, Eigen::Vector3d::Ones(), Eigen::Vector3d::Zero()));
  EXPECT_TRUE(trajectory.start(point, point.position, Eigen::Vector3d::Ones()));
  EXPECT_FALSE(trajectory.active());
}
}  // namespace grinding_experiment

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
