#ifndef NORYNTH_BRIDGE__FLEET_CLIENT_HPP
#define NORYNTH_BRIDGE__FLEET_CLIENT_HPP

#include <string>
#include <functional>
#include <thread>
#include "nlohmann/json.hpp"

namespace norynth_bridge
{

struct RobotTelemetry {
  std::string robot_id;
  float battery;
  float signal;
  float altitude;
  float speed;
  double lat;
  double lng;
  double alt;
  std::string status;
};

class FleetClient
{
public:
  using TelemetryCallback = std::function<void(const RobotTelemetry &)>;

  explicit FleetClient(const std::string & api_key, const std::string & fleet_id);
  ~FleetClient();

  void start();
  void stop();
  void publish_telemetry(const RobotTelemetry & telemetry);
  void set_command_callback(std::function<void(const std::string &, const std::string &)> cb);

private:
  void stream_loop();

  std::string api_key_;
  std::string fleet_id_;
  std::string base_url_;
  std::thread stream_thread_;
  bool running_{false};
  std::function<void(const std::string &, const std::string &)> command_callback_;
};

}  // namespace norynth_bridge

#endif
