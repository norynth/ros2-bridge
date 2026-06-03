[![ROS2](https://img.shields.io/badge/ROS2-Humble%20%2F%20Iron-22314E?style=flat-square&logo=ros&logoColor=white)](https://docs.ros.org/)
[![License](https://img.shields.io/badge/License-Apache%202.0-red?style=flat-square)](LICENSE)
[![Docs](https://img.shields.io/badge/Docs-robotics.norynth.com-00C853?style=flat-square)](https://robotics.norynth.com/docs/ros2)

# Norynth Robotics — ROS2 Bridge

> ROS2 package for integrating Norynth Robotics platform with ROS2-based robotic systems.
> Bidirectional fleet management, telemetry streaming, and command dispatch.

## Overview

The Norynth ROS2 Bridge connects your ROS2 robots to the Norynth Robotics platform, enabling:

- **Fleet synchronization** — Automatically register ROS2 nodes as fleet robots
- **Telemetry publishing** — Stream ROS2 topics (battery, odometry, status) to Norynth
- **Command subscription** — Receive fleet commands as ROS2 topics
- **Mission management** — Dispatch and monitor ROS2-based missions

## Supported ROS2 Distributions

- Humble Hawksbill
- Iron Irwini
- Rolling

## Quick Start

### 1. Install

```bash
# From source
cd ~/ros2_ws/src
git clone https://github.com/norynth/ros2-bridge.git
cd ~/ros2_ws
colcon build --packages-select norynth_bridge

# Or via apt (when available)
sudo apt install ros-${ROS_DISTRO}-norynth-bridge
```

### 2. Configure

```bash
export NORYNTH_API_KEY="nr_live_xxxxxxxxxxxx"
export NORYNTH_FLEET_ID="my-fleet"
```

### 3. Launch

```bash
ros2 launch norynth_bridge fleet_bridge.launch.py
```

### Published Topics

| Topic | Type | Description |
|---|---|---|
| `/norynth/fleet/status` | `norynth_bridge::msg::FleetStatus` | Fleet-wide status updates |
| `/norynth/robot/commands` | `norynth_bridge::msg::RobotCommand` | Incoming robot commands from platform |

### Subscribed Topics

| Topic | Type | Description |
|---|---|---|
| `/robot/battery` | `sensor_msgs::msg::BatteryState` | Battery status reported to fleet |
| `/robot/odom` | `nav_msgs::msg::Odometry` | Position reported to fleet |
| `/robot/status` | `std_msgs::msg::String` | Custom status string |

## Architecture

```
┌──────────────┐     ROS2 Topics     ┌──────────────┐     HTTPS/SSE      ┌──────────────┐
│   ROS2       │ ◄──────────────────► │  Norynth     │ ◄─────────────────► │  Norynth     │
│   Robot(s)   │     /robot/battery   │  Bridge Node │     Fleet API      │  Platform    │
│              │     /robot/odom      │              │     Telemetry SSE  │  (Cloud)     │
│              │     /norynth/commands│              │     Commands       │              │
└──────────────┘                     └──────────────┘                    └──────────────┘
```

## Development

```bash
# Install dependencies
rosdep install --from-paths src --ignore-src -r -y

# Build
colcon build --packages-select norynth_bridge

# Run tests
colcon test --packages-select norynth_bridge
```

## API Documentation

Full ROS2 integration guide: [robotics.norynth.com/docs/ros2](https://robotics.norynth.com/docs/ros2)

## License

Apache 2.0
