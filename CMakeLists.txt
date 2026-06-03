cmake_minimum_required(VERSION 3.8)
project(norynth_bridge)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(beast REQUIRED)
find_package(nlohmann_json REQUIRED)

# Messages
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/FleetStatus.msg"
  "msg/RobotCommand.msg"
  DEPENDENCIES std_msgs geometry_msgs
)

# Bridge node
add_executable(norynth_bridge_node
  src/bridge_node.cpp
  src/fleet_client.cpp
  src/telemetry_publisher.cpp
)

target_include_directories(norynth_bridge_node PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(norynth_bridge_node
  ${rclcpp_LIBRARIES}
  ${beast_LIBRARIES}
  ${nlohmann_json_LIBRARIES}
)

ament_target_dependencies(norynth_bridge_node
  rclcpp
  std_msgs
  sensor_msgs
  nav_msgs
  geometry_msgs
)

install(TARGETS
  norynth_bridge_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch/
  DESTINATION share/${PROJECT_NAME}/launch
)

ament_package()
