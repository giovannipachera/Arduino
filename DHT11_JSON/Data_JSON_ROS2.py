import rclpy
from rclpy.node import Node
from std_msgs.msg import Float32MultiArray
import serial
import json

PORT = "/dev/ttyACM0"
BAUD = 9600

class ArduinoBridge(Node):
    def __init__(self):
        super().__init__('arduino_bridge')
        self.pub = self.create_publisher(Float32MultiArray, '/dht11', 10)
        self.ser = serial.Serial(PORT, BAUD, timeout=2)
        self.timer = self.create_timer(1.0, self.read_serial)
        self.get_logger().info("In ascolto da Arduino...")

    def read_serial(self):
        line = self.ser.readline().decode('utf-8').strip()
        try:
            data = json.loads(line)
            msg = Float32MultiArray()
            msg.data = [data['temp'], data['hum']]
            self.pub.publish(msg)
            self.get_logger().info(f"Temp: {data['temp']}°C  Hum: {data['hum']}%")
        except Exception:
            pass

def main():
    rclpy.init()
    rclpy.spin(ArduinoBridge())

if __name__ == '__main__':
    main()
