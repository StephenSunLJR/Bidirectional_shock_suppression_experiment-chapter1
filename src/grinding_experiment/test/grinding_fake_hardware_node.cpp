#include "fake_franka_hardware.h"

#include <controller_manager/controller_manager.h>
#include <geometry_msgs/WrenchStamped.h>
#include <ros/ros.h>

int main(int argc, char** argv) {
  ros::init(argc, argv, "grinding_fake_hardware");
  ros::NodeHandle nh, private_nh("~");
  std::string arm_id;
  private_nh.param<std::string>("arm_id", arm_id, "panda");
  grinding_experiment::test::FakeFrankaHardware hardware(arm_id);
  controller_manager::ControllerManager manager(&hardware, nh);
  auto publisher = nh.advertise<geometry_msgs::WrenchStamped>("/ft_sensor/wrench", 1);
  ros::AsyncSpinner spinner(2);
  spinner.start();
  ros::WallRate rate(1000);
  Eigen::Vector3d force = Eigen::Vector3d::Zero();
  bool publish_force = true;
  std::uint64_t cycles = 0;
  while (ros::ok()) {
    if (cycles % 50 == 0) {
      std::vector<double> configured_force;
      private_nh.param("publish_force", publish_force, true);
      if (private_nh.getParam("external_force", configured_force) && configured_force.size() == 3) {
        force = Eigen::Map<const Eigen::Vector3d>(configured_force.data());
        if (!force.allFinite()) force.setZero();
      }
    }
    if (cycles % 4 == 0 && publish_force) {
        geometry_msgs::WrenchStamped message;
        message.header.stamp = ros::Time::now();
        message.header.frame_id = "panda_EE";
        message.wrench.force.x = force.x();
        message.wrench.force.y = force.y();
        message.wrench.force.z = force.z();
        publisher.publish(message);
    }
    manager.update(ros::Time::now(), ros::Duration(0.001));
    hardware.step(0.001, force);
    ++cycles;
    rate.sleep();
  }
  spinner.stop();
}
