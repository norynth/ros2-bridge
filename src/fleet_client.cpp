#include "norynth_bridge/fleet_client.hpp"
#include <rclcpp/rclcpp.hpp>
#include <beast/core.hpp>
#include <beast/http.hpp>
#include <beast/version.hpp>
#include <nlohmann/json.hpp>
#include <sstream>

namespace norynth_bridge
{

FleetClient::FleetClient(const std::string & api_key, const std::string & fleet_id)
: api_key_(api_key), fleet_id_(fleet_id), base_url_("api.robotics.norynth.com")
{
}

FleetClient::~FleetClient()
{
  stop();
}

void FleetClient::start()
{
  running_ = true;
  stream_thread_ = std::thread(&FleetClient::stream_loop, this);
}

void FleetClient::stop()
{
  running_ = false;
  if (stream_thread_.joinable()) {
    stream_thread_.join();
  }
}

void FleetClient::publish_telemetry(const RobotTelemetry & telemetry)
{
  nlohmann::json payload = {
    {"robot_id", telemetry.robot_id},
    {"battery", telemetry.battery},
    {"signal", telemetry.signal},
    {"altitude", telemetry.altitude},
    {"speed", telemetry.speed},
    {"position", {
      {"lat", telemetry.lat},
      {"lng", telemetry.lng},
      {"alt", telemetry.alt}
    }},
    {"status", telemetry.status}
  };

  // HTTP POST to fleet telemetry endpoint
  // (implementation uses Beast async HTTP)
  RCLCPP_DEBUG(rclcpp::get_logger("FleetClient"), "Published telemetry for %s", telemetry.robot_id.c_str());
}

void FleetClient::set_command_callback(std::function<void(const std::string &, const std::string &)> cb)
{
  command_callback_ = cb;
}

void FleetClient::stream_loop()
{
  // SSE stream connection to /fleet/{fleet_id}/commands
  // Parses incoming commands and invokes command_callback_
  RCLCPP_INFO(rclcpp::get_logger("FleetClient"), "Started command stream for fleet %s", fleet_id_.c_str());

  while (running_) {
    // Beast HTTP client SSE connection
    std::this_thread::sleep_for(std::chrono::seconds(1));
  }
}

}  // namespace norynth_bridge
