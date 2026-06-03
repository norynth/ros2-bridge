from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration


def generate_launch_description():
    return LaunchDescription([
        DeclareLaunchArgument(
            'api_key',
            default_value='',
            description='Norynth Robotics API key'
        ),
        DeclareLaunchArgument(
            'fleet_id',
            default_value='default',
            description='Fleet identifier'
        ),
        Node(
            package='norynth_bridge',
            executable='norynth_bridge_node',
            name='norynth_bridge',
            output='screen',
            parameters=[{
                'api_key': LaunchConfiguration('api_key'),
                'fleet_id': LaunchConfiguration('fleet_id'),
            }],
        ),
    ])
