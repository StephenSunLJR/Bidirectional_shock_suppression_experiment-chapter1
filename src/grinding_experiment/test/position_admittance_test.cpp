#include "position_admittance.h"
#include <gtest/gtest.h>
#include <limits>
using namespace grinding_experiment;
TEST(PositionAdmittance, OutputsOffsetPositionAndRecovers) {
 PositionAdmittance c;PositionAdmittanceParameters p;p.mass.setConstant(5);p.damping.setConstant(80);p.stiffness.setConstant(300);ASSERT_TRUE(c.configure(p));
 Eigen::Vector3d position,velocity,desired(.4,.1,.5),force(3,0,0);
 for(int i=0;i<10000;i++) ASSERT_TRUE(c.update(force,desired,.001,&position,&velocity));
 EXPECT_NEAR(position.x(),.41,1e-6);EXPECT_NEAR(position.y(),.1,1e-9);
 force.setZero();for(int i=0;i<10000;i++) ASSERT_TRUE(c.update(force,desired,.001,&position,&velocity));
 EXPECT_NEAR(position.x(),.4,1e-6);
}
TEST(PositionAdmittance, LinearResponseWithoutOffsetOrVelocityClipping) {
 PositionAdmittance c;PositionAdmittanceParameters p;p.mass.setConstant(5);p.damping.setConstant(80);p.stiffness.setConstant(300);ASSERT_TRUE(c.configure(p));
 Eigen::Vector3d pos,vel; bool exceeded_speed=false;
 for(int i=0;i<10000;i++) { ASSERT_TRUE(c.update(Eigen::Vector3d(30,0,0),Eigen::Vector3d::Zero(),.001,&pos,&vel)); exceeded_speed |= vel.x() > .05; }
 EXPECT_TRUE(exceeded_speed); EXPECT_NEAR(pos.x(),.1,1e-6);
 const auto before=pos;
 EXPECT_FALSE(c.update(Eigen::Vector3d::Constant(std::numeric_limits<double>::quiet_NaN()),Eigen::Vector3d::Zero(),.001,&pos,&vel));
 EXPECT_EQ(pos,before);
}
TEST(PositionAdmittance, Superposition) {
 PositionAdmittance a,b,sum;PositionAdmittanceParameters p;ASSERT_TRUE(a.configure(p));ASSERT_TRUE(b.configure(p));ASSERT_TRUE(sum.configure(p));
 Eigen::Vector3d pa,va,pb,vb,ps,vs; const Eigen::Vector3d zero=Eigen::Vector3d::Zero();
 for(int i=0;i<1000;i++) {
   const Eigen::Vector3d fa(std::sin(i*.02),0,0), fb(0,std::cos(i*.03),0);
   ASSERT_TRUE(a.update(fa,zero,.001,&pa,&va)); ASSERT_TRUE(b.update(fb,zero,.001,&pb,&vb)); ASSERT_TRUE(sum.update(fa+fb,zero,.001,&ps,&vs));
   EXPECT_TRUE(ps.isApprox(pa+pb,1e-12)); EXPECT_TRUE(vs.isApprox(va+vb,1e-12));
 }
}
int main(int argc,char** argv){::testing::InitGoogleTest(&argc,argv);return RUN_ALL_TESTS();}
