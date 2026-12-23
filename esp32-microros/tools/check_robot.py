"""在含有亚博 config_robot.py 的虚拟机中查询配置协议版本。"""
import sys
import time

from config_robot import MicroROS_Robot


def main():
    port = sys.argv[1] if len(sys.argv) > 1 else "/dev/ttyUSB0"
    robot = MicroROS_Robot(port=port, debug=True)
    time.sleep(3)  # 打开串口可能触发复位
    for _ in range(3):
        version = robot.read_version()
        if version is not None:
            print("Firmware version:", version)
            return 0
        time.sleep(1)
    print("未收到有效版本响应，请检查串口、固件协议和响应时间。")
    return 1


if __name__ == "__main__":
    sys.exit(main())
