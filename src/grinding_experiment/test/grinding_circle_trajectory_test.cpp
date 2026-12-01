#include "grinding_circle_trajectory.h"
#include <gtest/gtest.h>
#include <cmath>
using namespace grinding_experiment;
TEST(CircleTrajectory, RequestedPathSpeedAndReturn) {
 GrindingCircleTrajectory c; ASSERT_TRUE(c.configure(.1,.05,15,2));
 Eigen::Vector3d origin(.4,-.1,.5); ASSERT_TRUE(c.start(origin));
 CartesianTrajectoryPoint p; const double expected=30*std::acos(-1.)/.5+2;
 EXPECT_NEAR(c.totalDuration(),expected,1e-12);
 int count=0; while(c.active() && count++<200000) {
   ASSERT_TRUE(c.update(.001,&p));
   EXPECT_NEAR(std::hypot(p.position.x()-(origin.x()-.1),p.position.y()-origin.y()),.1,1e-10);
   EXPECT_DOUBLE_EQ(p.position.z(),origin.z());
   if(c.elapsed()>2.01 && c.elapsed()<c.totalDuration()-2.01) EXPECT_NEAR(p.velocity.norm(),.05,1e-12);
   EXPECT_LE(p.velocity.norm(),.05+1e-12);
 }
 EXPECT_TRUE(c.completed()); EXPECT_TRUE(p.position.isApprox(origin,1e-12)); EXPECT_DOUBLE_EQ(p.velocity.norm(),0); EXPECT_DOUBLE_EQ(p.acceleration.norm(),0);
}
TEST(CircleTrajectory, RejectsInvalidAndTooShortRamp) {
 GrindingCircleTrajectory c; EXPECT_FALSE(c.configure(0,.05,15,2)); EXPECT_FALSE(c.configure(.1,0,15,2));
 EXPECT_FALSE(c.configure(.1,.05,0,2)); EXPECT_FALSE(c.configure(.1,.05,1,100));
 ASSERT_TRUE(c.configure(.1,.05,15,2)); ASSERT_TRUE(c.start(Eigen::Vector3d::Zero())); CartesianTrajectoryPoint p;
 EXPECT_FALSE(c.update(0,&p)); EXPECT_FALSE(c.update(.101,&p)); EXPECT_TRUE(c.active()); EXPECT_DOUBLE_EQ(c.elapsed(),0);
}
TEST(CircleTrajectory, StartAndStopAreSmooth) {
 GrindingCircleTrajectory c; ASSERT_TRUE(c.configure(.1,.05,1,2)); ASSERT_TRUE(c.start(Eigen::Vector3d::Zero()));
 CartesianTrajectoryPoint p; ASSERT_TRUE(c.update(.001,&p)); EXPECT_LT(p.velocity.norm(),1e-9); EXPECT_LT(p.acceleration.norm(),1e-5);
 while(c.active()) ASSERT_TRUE(c.update(.001,&p)); EXPECT_DOUBLE_EQ(p.velocity.norm(),0); EXPECT_DOUBLE_EQ(p.acceleration.norm(),0);
}
int main(int argc,char** argv){::testing::InitGoogleTest(&argc,argv);return RUN_ALL_TESTS();}
