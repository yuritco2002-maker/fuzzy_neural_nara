import rclpy
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from sensor_msgs.msg import LaserScan
from geometry_msgs.msg import PointStamped
import math
import numpy as np

class Relay(Node):

    def __init__(self):
        super().__init__('lidar_subscriber')
        self.sub = self.create_subscription(
            LaserScan,
            '/noblenara/scan_filtered',
            self.callback,
            qos_profile_sensor_data,
        )
        self.pub = self.create_publisher(
            PointStamped, 
            '/noblenara/closest_obstacle',
            10
        )

    def callback(self, msg: LaserScan):       
        ranges = np.asarray(msg.ranges, dtype=np.float32)
        angles = msg.angle_min + np.arange(len(ranges)) * msg.angle_increment
        
        valid = np.isfinite(ranges) & (ranges >= msg.range_min) & (ranges <= msg.range_max) & (np.abs(angles) <= math.radians(90.0))

        if not valid.any():
            self.get_logger().warn('No valid readings')
            return

        masked = np.where(valid, ranges, np.inf)  # invalid -> inf, indices stay intact
        i = int(np.argmin(masked))
        distance = float(masked[i])
        angle = msg.angle_min + i * msg.angle_increment  # radians

        self.get_logger().info(f'Closest: {distance:.2f} m at {math.degrees(angle):.1f}°')

        out = PointStamped()
        out.header = msg.header  # keeps stamp + frame_id
        out.point.x = distance * math.cos(angle)
        out.point.y = distance * math.sin(angle)
        self.pub.publish(out)


def main(args=None):
    rclpy.init(args=args)
    node = Relay()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()