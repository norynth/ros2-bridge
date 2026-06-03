#include <rclcpp/rclcpp.hpp>
#include <memory>
#include "norynth_bridge/fleet_client.hpp"

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<rclcpp::Node>("norynth_bridge");

  auto api_key = node->declare_parameter<std::string>("api_key", "");
  auto fleet_id = node->declare_parameter<std::string>("fleet_id", "default");

  if (api_key.empty()) {
    const char * env_key = std::getenv("NORYNTH_API_KEY");
    if (env_key) {
      api_key = env_key;
    } else {
      RCLCPP_ERROR(node->get_logger(), "No API key provided. Set NORYNTH_API_KEY or pass --ros-args -p api_key:=<key>");
      rclcpp::shutdown();
      return 1;
    }
  }

  RCLCPP_INFO(node->get_logger(), "Starting Norynth ROS2 bridge for fleet: %s", fleet_id.c_str());

  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
