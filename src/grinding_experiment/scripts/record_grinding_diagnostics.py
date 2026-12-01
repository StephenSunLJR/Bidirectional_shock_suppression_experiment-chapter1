#!/usr/bin/env python3
"""Record diagnostics outside the real-time control thread."""
import csv
import datetime
import os
import threading
import time

import rospy
from grinding_experiment.msg import GrindingDiagnostics


class Recorder:
    def __init__(self):
        ros_home = os.environ.get("ROS_HOME", "~/.ros")
        self.directory = os.path.expanduser(rospy.get_param(
            "~directory", os.path.join(ros_home, "grinding_logs")))
        self.topic = rospy.get_param("~topic", "/grinding_energy_flow_control/diagnostics")
        os.makedirs(self.directory, exist_ok=True)
        self._lock = threading.RLock()
        self._closed = False
        self.file = None
        self.writer = None
        self.run_id = None
        self.last_cycle = 0
        self.last_flush = time.monotonic()
        self.columns = ["stamp_sec", "stamp_nsec", "frame_id"]
        self.fields = []
        for name, kind in zip(GrindingDiagnostics.__slots__, GrindingDiagnostics._slot_types):
            if name == "header":
                continue
            is_array = "[" in kind
            if is_array:
                count = int(kind.split("[")[1].split("]")[0])
                self.columns.extend(f"{name}_{index + 1}" for index in range(count))
            else:
                self.columns.append(name)
            self.fields.append((name, is_array))
        self.subscriber = rospy.Subscriber(self.topic, GrindingDiagnostics, self.callback,
                                           queue_size=10000, tcp_nodelay=True)
        rospy.on_shutdown(self.close)
        rospy.loginfo("Grinding recorder ready: %s", self.directory)

    def _close_file(self):
        if self.file:
            self.file.flush()
            self.file.close()
            self.file = None
            self.writer = None

    def close(self):
        with self._lock:
            self._closed = True
            self._close_file()

    def callback(self, message):
        with self._lock:
            if self._closed:
                return
            try:
                if self.file is None or message.run_id != self.run_id or message.cycle <= self.last_cycle:
                    self._close_file()
                    stamp = datetime.datetime.now().strftime("%Y%m%d_%H%M%S_%f")
                    path = os.path.join(self.directory, f"grinding_{stamp}_run{message.run_id}.csv")
                    self.file = open(path, "x", newline="", buffering=1024 * 1024)
                    self.writer = csv.writer(self.file)
                    self.writer.writerow(self.columns)
                    self.run_id = message.run_id
                    self.last_flush = time.monotonic()
                    rospy.loginfo("Recording grinding diagnostics: %s", path)
                self.last_cycle = message.cycle
                row = [message.header.stamp.secs, message.header.stamp.nsecs, message.header.frame_id]
                for name, is_array in self.fields:
                    value = getattr(message, name)
                    row.extend(value if is_array else [value])
                self.writer.writerow(row)
                if time.monotonic() - self.last_flush >= 0.25:
                    self.file.flush()
                    self.last_flush = time.monotonic()
            except (OSError, ValueError) as error:
                rospy.logfatal("Grinding diagnostics recording failed: %s", error)
                rospy.signal_shutdown("diagnostics recording failed")


if __name__ == "__main__":
    rospy.init_node("grinding_diagnostics_recorder")
    Recorder()
    rospy.spin()
