#include <array>
#include <Eigen/Core>
#include <controller_manager/controller_manager.h>
#include <franka_hw/franka_cartesian_command_interface.h>
#include <franka_hw/franka_state_interface.h>
#include <geometry_msgs/WrenchStamped.h>
#include <hardware_interface/robot_hw.h>
#include <ros/ros.h>
class FakePoseHardware : public hardware_interface::RobotHW {
 public:
  franka::RobotState state{};
  std::array<double,16> command{};
  std::array<double,2> elbow{};
  franka_hw::FrankaStateInterface states;
  franka_hw::FrankaPoseCartesianInterface poses;
  FakePoseHardware() {
    Eigen::Map<Eigen::Matrix4d> pose(command.data()); pose.setIdentity(); pose(0,3)=.4; pose(2,3)=.4;
    state.O_T_EE=state.O_T_EE_d=command;
    franka_hw::FrankaStateHandle state_handle("panda_robot",state);
    states.registerHandle(state_handle);
    poses.registerHandle(franka_hw::FrankaCartesianPoseHandle(state_handle,command,elbow));
    registerInterface(&states);registerInterface(&poses);
  }
  void step() {state.O_T_EE=state.O_T_EE_d=command;}
};
int main(int argc,char** argv) {
  ros::init(argc,argv,"position_admittance_fake_hardware");ros::NodeHandle nh,private_nh("~");
  FakePoseHardware hardware; controller_manager::ControllerManager manager(&hardware,nh);
  auto pub=nh.advertise<geometry_msgs::WrenchStamped>("/ft_sensor/wrench",1);
  ros::AsyncSpinner spinner(2);spinner.start();ros::WallRate rate(1000);int cycle=0;
  while(ros::ok()) {
    if(cycle++%4==0) {std::vector<double> f;private_nh.param("external_force",f,std::vector<double>{0,0,0});geometry_msgs::WrenchStamped m;m.header.stamp=ros::Time::now();m.header.frame_id="panda_EE";if(f.size()==3){m.wrench.force.x=f[0];m.wrench.force.y=f[1];m.wrench.force.z=f[2];}pub.publish(m);}
    manager.update(ros::Time::now(),ros::Duration(.001)); hardware.step();rate.sleep();
  }
  spinner.stop();
}
