cmake_minimum_required(VERSION 3.16)
project(grinding_experiment)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(catkin REQUIRED COMPONENTS
  controller_interface
  dynamic_reconfigure
  franka_hw
  geometry_msgs
  hardware_interface
  message_generation
  pluginlib
  realtime_tools
  roscpp
  rospy
  std_msgs
  std_srvs
  variable_stiffness_controllers
)
find_package(Eigen3 REQUIRED)
# Eigen's config exports EIGEN3_INCLUDE_DIRS; catkin expects mixed-case names.
set(Eigen3_INCLUDE_DIRS ${EIGEN3_INCLUDE_DIRS})
find_package(Franka 0.7.0 REQUIRED)
find_package(ruckig 0.19.6 CONFIG REQUIRED)
get_target_property(RUCKIG_INCLUDE_DIRS ruckig::ruckig INTERFACE_INCLUDE_DIRECTORIES)

add_message_files(FILES GrindingDiagnostics.msg GrindingPlot.msg GrindingTarget.msg)
generate_messages(DEPENDENCIES std_msgs geometry_msgs)
generate_dynamic_reconfigure_options(cfg/GrindingTrackingGains.cfg)

# The core remains independent of ROS.
catkin_package(
  INCLUDE_DIRS include ${RUCKIG_INCLUDE_DIRS}
  LIBRARIES grinding_control_core grinding_experiment
  CATKIN_DEPENDS controller_interface dynamic_reconfigure franka_hw geometry_msgs
    hardware_interface message_runtime pluginlib realtime_tools roscpp rospy
    std_msgs std_srvs variable_stiffness_controllers
  DEPENDS Eigen3
)

add_library(grinding_experiment_types INTERFACE)
target_compile_features(grinding_experiment_types INTERFACE cxx_std_20)
target_include_directories(grinding_experiment_types INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
target_link_libraries(grinding_experiment_types INTERFACE Eigen3::Eigen)

add_library(grinding_control_core src/grinding_energy_flow_control.cpp)
target_link_libraries(grinding_control_core PUBLIC grinding_experiment_types)

add_library(grinding_experiment src/grinding_energy_flow_control_main.cpp)
add_dependencies(grinding_experiment ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_include_directories(grinding_experiment SYSTEM PUBLIC ${catkin_INCLUDE_DIRS} ${Franka_INCLUDE_DIRS})
# ROS also ships an older Ruckig header. Its class layout must never shadow
# the version used to compile the reused trajectory library.
target_include_directories(grinding_experiment BEFORE PUBLIC ${RUCKIG_INCLUDE_DIRS})
target_link_libraries(grinding_experiment PUBLIC grinding_control_core ruckig::ruckig
  ${catkin_LIBRARIES} ${Franka_LIBRARIES})

# Separate circular-task adapter reuses the original, unmodified control core.
add_library(grinding_circle_controller src/grinding_circle_controller_main.cpp)
add_dependencies(grinding_circle_controller ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_include_directories(grinding_circle_controller SYSTEM PUBLIC ${catkin_INCLUDE_DIRS} ${Franka_INCLUDE_DIRS})
target_include_directories(grinding_circle_controller BEFORE PUBLIC ${RUCKIG_INCLUDE_DIRS})
target_link_libraries(grinding_circle_controller PUBLIC grinding_control_core ruckig::ruckig
  ${catkin_LIBRARIES} ${Franka_LIBRARIES})

# Independent baseline plugin; the existing controller libraries are unchanged.
add_library(cartesian_admittance_core src/cartesian_admittance_control.cpp src/cartesian_admittance_nullspace.cpp)
target_link_libraries(cartesian_admittance_core PUBLIC grinding_experiment_types)
add_library(cartesian_admittance_controller src/cartesian_admittance_controller_main.cpp src/position_admittance_controller.cpp)
add_dependencies(cartesian_admittance_controller ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_include_directories(cartesian_admittance_controller SYSTEM PUBLIC ${catkin_INCLUDE_DIRS} ${Franka_INCLUDE_DIRS})
target_include_directories(cartesian_admittance_controller BEFORE PUBLIC ${RUCKIG_INCLUDE_DIRS})
target_link_libraries(cartesian_admittance_controller PUBLIC cartesian_admittance_core ruckig::ruckig ${catkin_LIBRARIES} ${Franka_LIBRARIES})

if(CATKIN_ENABLE_TESTING)
  find_package(rostest REQUIRED)
  find_package(controller_manager REQUIRED)
  catkin_add_nosetests(test/test_grinding_tools.py)
  catkin_add_nosetests(test/test_grinding_plot_monitor.py)
  catkin_add_nosetests(test/test_grinding_plot_full.py)
  catkin_add_gtest(grinding_energy_flow_control_test
    test/grinding_energy_flow_control_test.cpp
  )
  if(TARGET grinding_energy_flow_control_test)
    target_link_libraries(grinding_energy_flow_control_test grinding_control_core)
  endif()
  catkin_add_gtest(linear_cartesian_trajectory_test test/linear_cartesian_trajectory_test.cpp)
  if(TARGET linear_cartesian_trajectory_test)
    target_link_libraries(linear_cartesian_trajectory_test grinding_experiment_types)
  endif()
  catkin_add_gtest(grinding_circle_trajectory_test test/grinding_circle_trajectory_test.cpp)
  if(TARGET grinding_circle_trajectory_test)
    target_link_libraries(grinding_circle_trajectory_test grinding_experiment_types)
  endif()
  catkin_add_gtest(cartesian_admittance_control_test test/cartesian_admittance_control_test.cpp)
  if(TARGET cartesian_admittance_control_test)
    target_link_libraries(cartesian_admittance_control_test cartesian_admittance_core grinding_control_core)
  endif()
  catkin_add_gtest(position_admittance_test test/position_admittance_test.cpp)
  if(TARGET position_admittance_test)
    target_link_libraries(position_admittance_test grinding_experiment_types)
  endif()
  add_executable(position_admittance_fake_hardware test/position_admittance_fake_hardware.cpp)
  target_include_directories(position_admittance_fake_hardware SYSTEM PRIVATE ${catkin_INCLUDE_DIRS} ${controller_manager_INCLUDE_DIRS})
  target_link_libraries(position_admittance_fake_hardware PRIVATE Eigen3::Eigen ${catkin_LIBRARIES} ${controller_manager_LIBRARIES})
  install(TARGETS position_admittance_fake_hardware RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
  add_rostest_gtest(grinding_ros_control_test test/grinding_ros_control.test
    test/grinding_ros_control_test.cpp)
  if(TARGET grinding_ros_control_test)
    target_include_directories(grinding_ros_control_test PRIVATE test)
    target_link_libraries(grinding_ros_control_test grinding_experiment ${catkin_LIBRARIES})
    add_dependencies(grinding_ros_control_test ${${PROJECT_NAME}_EXPORTED_TARGETS})
  endif()
  add_executable(grinding_fake_hardware_node test/grinding_fake_hardware_node.cpp)
  target_compile_features(grinding_fake_hardware_node PRIVATE cxx_std_20)
  target_include_directories(grinding_fake_hardware_node SYSTEM PRIVATE
    ${catkin_INCLUDE_DIRS} ${controller_manager_INCLUDE_DIRS})
  target_link_libraries(grinding_fake_hardware_node PRIVATE Eigen3::Eigen
    ${catkin_LIBRARIES} ${controller_manager_LIBRARIES})
  install(TARGETS grinding_fake_hardware_node
    RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
  catkin_install_python(PROGRAMS test/grinding_integration_test.py
    test/grinding_circle_integration_test.py
    DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
  add_rostest(test/grinding_integration.test
    DEPENDENCIES grinding_experiment grinding_fake_hardware_node)
  add_rostest(test/grinding_circle_integration.test
    DEPENDENCIES grinding_circle_controller grinding_fake_hardware_node)
endif()

install(TARGETS grinding_control_core grinding_experiment
  ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)
install(TARGETS cartesian_admittance_core cartesian_admittance_controller
  ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
install(TARGETS grinding_circle_controller
  ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
install(DIRECTORY include/
  DESTINATION ${CATKIN_GLOBAL_INCLUDE_DESTINATION}
)
install(DIRECTORY config/
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/config
)
install(DIRECTORY launch/ DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/launch)
install(DIRECTORY urdf/ DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/urdf)
install(DIRECTORY meshes/ DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/meshes)
install(DIRECTORY worlds/ DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/worlds)
install(FILES grinding_experiment_plugin.xml DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION})
install(FILES cartesian_admittance_plugin.xml DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION})
install(FILES grinding_circle_plugin.xml DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION})
catkin_install_python(PROGRAMS
  scripts/record_grinding_diagnostics.py
  scripts/grinding_plot_monitor.py
  scripts/grinding_plot_full_monitor.py
  scripts/generate_plotjuggler_layouts.py
  scripts/grinding_target_gui.py
  scripts/grinding_gain_gui.py
  scripts/safe_ctrl_c_launcher.py
  DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
install(FILES README.md VALIDATION.md
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
)
