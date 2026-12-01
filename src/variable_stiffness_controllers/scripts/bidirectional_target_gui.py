#!/usr/bin/env python3

import math
import sys
import threading

import numpy as np
import rospy
from PyQt5 import QtCore, QtWidgets
from franka_msgs.msg import FrankaState
from geometry_msgs.msg import PoseStamped
from tf.transformations import (
    euler_from_quaternion,
    quaternion_from_euler,
    quaternion_from_matrix,
)
from variable_stiffness_controllers.msg import BidirectionalDiagnostics


class BidirectionalTargetGui(QtWidgets.QWidget):
    def __init__(self):
        super().__init__()
        self._lock = threading.Lock()
        self._current_position = None
        self._current_quaternion = None
        self._locked_quaternion = None
        self._alpha = 0.0
        self._trajectory_active = False
        self._desired_position = np.zeros(3)

        self._target_topic = rospy.get_param(
            "~target_topic", "/bidirectional_energy_flow_control/target_pose"
        )
        self._state_topic = rospy.get_param(
            "~state_topic", "/franka_state_controller/franka_states"
        )
        self._diagnostics_topic = rospy.get_param(
            "~diagnostics_topic",
            "/bidirectional_energy_flow_control/diagnostics",
        )
        self._frame_id = rospy.get_param("~frame_id", "panda_link0")

        self._publisher = rospy.Publisher(
            self._target_topic, PoseStamped, queue_size=1, latch=False
        )
        self._state_subscriber = rospy.Subscriber(
            self._state_topic,
            FrankaState,
            self._state_callback,
            queue_size=1,
            tcp_nodelay=True,
        )
        self._diagnostics_subscriber = rospy.Subscriber(
            self._diagnostics_topic,
            BidirectionalDiagnostics,
            self._diagnostics_callback,
            queue_size=1,
            tcp_nodelay=True,
        )

        self._position_inputs = [self._make_spin_box(-1.5, 1.5, 4, 0.001) for _ in range(3)]
        self._rpy_inputs = [self._make_spin_box(-180.0, 180.0, 2, 1.0) for _ in range(3)]
        self._current_position_labels = [QtWidgets.QLabel("--") for _ in range(3)]
        self._current_rpy_labels = [QtWidgets.QLabel("--") for _ in range(3)]
        self._lock_orientation = QtWidgets.QCheckBox("保持已锁定目标姿态")
        self._lock_orientation.setChecked(True)
        self._max_step = self._make_spin_box(0.001, 1.0, 3, 0.01)
        self._max_step.setValue(0.10)
        self._send_button = QtWidgets.QPushButton("发送目标点")
        self._send_button.setEnabled(False)
        self._copy_button = QtWidgets.QPushButton("读取当前位姿")
        self._copy_button.setEnabled(False)
        self._status_label = QtWidgets.QLabel("等待 Franka 状态消息……")
        self._diagnostics_label = QtWidgets.QLabel("alpha: --    Ruckig: --")

        self._build_layout()
        self._connect_signals()
        self.setWindowTitle("Bidirectional Target Pose")
        self.resize(660, 430)

        self._timer = QtCore.QTimer(self)
        self._timer.timeout.connect(self._refresh_display)
        self._timer.start(100)

    @staticmethod
    def _make_spin_box(minimum, maximum, decimals, step):
        box = QtWidgets.QDoubleSpinBox()
        box.setRange(minimum, maximum)
        box.setDecimals(decimals)
        box.setSingleStep(step)
        box.setKeyboardTracking(False)
        return box

    def _build_layout(self):
        root = QtWidgets.QVBoxLayout(self)

        current_group = QtWidgets.QGroupBox("当前末端位姿（panda_link0）")
        current_grid = QtWidgets.QGridLayout(current_group)
        current_grid.addWidget(QtWidgets.QLabel(""), 0, 0)
        for column, name in enumerate(("X", "Y", "Z"), 1):
            current_grid.addWidget(QtWidgets.QLabel(name), 0, column)
            current_grid.addWidget(self._current_position_labels[column - 1], 1, column)
        current_grid.addWidget(QtWidgets.QLabel("位置 [m]"), 1, 0)
        for column, name in enumerate(("Roll", "Pitch", "Yaw"), 1):
            current_grid.addWidget(QtWidgets.QLabel(name), 2, column)
            current_grid.addWidget(self._current_rpy_labels[column - 1], 3, column)
        current_grid.addWidget(QtWidgets.QLabel("姿态 [deg]"), 3, 0)
        current_grid.addWidget(self._copy_button, 4, 0, 1, 4)
        root.addWidget(current_group)

        target_group = QtWidgets.QGroupBox("目标位姿")
        target_grid = QtWidgets.QGridLayout(target_group)
        target_grid.addWidget(QtWidgets.QLabel(""), 0, 0)
        for column, name in enumerate(("X", "Y", "Z"), 1):
            target_grid.addWidget(QtWidgets.QLabel(name), 0, column)
            target_grid.addWidget(self._position_inputs[column - 1], 1, column)
        target_grid.addWidget(QtWidgets.QLabel("位置 [m]"), 1, 0)

        for row, (label, delta) in enumerate(
            (("-10 mm", -0.010), ("-1 mm", -0.001), ("+1 mm", 0.001), ("+10 mm", 0.010)),
            2,
        ):
            target_grid.addWidget(QtWidgets.QLabel(label), row, 0)
            for axis in range(3):
                button = QtWidgets.QPushButton(label)
                button.clicked.connect(
                    lambda _checked=False, a=axis, d=delta: self._increment_axis(a, d)
                )
                target_grid.addWidget(button, row, axis + 1)

        for column, name in enumerate(("Roll", "Pitch", "Yaw"), 1):
            target_grid.addWidget(QtWidgets.QLabel(name), 6, column)
            target_grid.addWidget(self._rpy_inputs[column - 1], 7, column)
        target_grid.addWidget(QtWidgets.QLabel("姿态 [deg]"), 7, 0)
        target_grid.addWidget(self._lock_orientation, 8, 0, 1, 4)
        root.addWidget(target_group)

        controls = QtWidgets.QHBoxLayout()
        controls.addWidget(QtWidgets.QLabel("单次最大位移 [m]"))
        controls.addWidget(self._max_step)
        controls.addStretch()
        controls.addWidget(self._send_button)
        root.addLayout(controls)
        root.addWidget(self._diagnostics_label)
        root.addWidget(self._status_label)

    def _connect_signals(self):
        self._copy_button.clicked.connect(self._copy_current_pose)
        self._send_button.clicked.connect(self._send_target)
        self._lock_orientation.toggled.connect(self._set_orientation_editable)
        self._set_orientation_editable(True)

    def _state_callback(self, message):
        transform = np.asarray(message.O_T_EE, dtype=float).reshape((4, 4), order="F")
        quaternion = quaternion_from_matrix(transform)
        with self._lock:
            self._current_position = transform[:3, 3].copy()
            self._current_quaternion = np.asarray(quaternion, dtype=float)

    def _diagnostics_callback(self, message):
        with self._lock:
            self._alpha = message.alpha
            self._trajectory_active = message.trajectory_active
            self._desired_position = np.asarray(message.p_des, dtype=float)

    def _refresh_display(self):
        with self._lock:
            position = None if self._current_position is None else self._current_position.copy()
            quaternion = None if self._current_quaternion is None else self._current_quaternion.copy()
            alpha = self._alpha
            active = self._trajectory_active
            desired = self._desired_position.copy()
        if position is None or quaternion is None:
            return
        rpy = np.degrees(euler_from_quaternion(quaternion))
        for label, value in zip(self._current_position_labels, position):
            label.setText(f"{value:.5f}")
        for label, value in zip(self._current_rpy_labels, rpy):
            label.setText(f"{value:.2f}")
        self._copy_button.setEnabled(True)
        self._send_button.setEnabled(True)
        self._diagnostics_label.setText(
            "alpha: {:.4f}    Ruckig: {}    p_des: [{:.4f}, {:.4f}, {:.4f}]".format(
                alpha,
                "运行中" if active else "停止",
                desired[0],
                desired[1],
                desired[2],
            )
        )

    def _copy_current_pose(self):
        with self._lock:
            if self._current_position is None or self._current_quaternion is None:
                return
            position = self._current_position.copy()
            self._locked_quaternion = self._current_quaternion.copy()
            rpy = np.degrees(euler_from_quaternion(self._locked_quaternion))
        for box, value in zip(self._position_inputs, position):
            box.setValue(float(value))
        for box, value in zip(self._rpy_inputs, rpy):
            box.setValue(float(value))
        self._status_label.setText("已读取当前位置并锁定当前姿态；修改 XYZ 后发送目标点。")

    def _increment_axis(self, axis, delta):
        self._position_inputs[axis].setValue(
            self._position_inputs[axis].value() + delta
        )

    def _set_orientation_editable(self, locked):
        for box in self._rpy_inputs:
            box.setEnabled(not locked)

    def _send_target(self):
        with self._lock:
            if self._current_position is None or self._current_quaternion is None:
                self._status_label.setText("没有收到 Franka 状态，不能发送目标。")
                return
            current_position = self._current_position.copy()
            locked_quaternion = (
                None
                if self._locked_quaternion is None
                else self._locked_quaternion.copy()
            )

        target_position = np.asarray([box.value() for box in self._position_inputs])
        distance = float(np.linalg.norm(target_position - current_position))
        if distance > self._max_step.value():
            QtWidgets.QMessageBox.warning(
                self,
                "目标被拒绝",
                "目标距离当前末端 {:.3f} m，超过单次最大位移 {:.3f} m。".format(
                    distance, self._max_step.value()
                ),
            )
            return

        if self._lock_orientation.isChecked():
            if locked_quaternion is None:
                self._status_label.setText("请先点击“读取当前位姿”以锁定目标姿态。")
                return
            quaternion = locked_quaternion
        else:
            rpy = [math.radians(box.value()) for box in self._rpy_inputs]
            quaternion = quaternion_from_euler(*rpy)

        message = PoseStamped()
        message.header.stamp = rospy.Time.now()
        message.header.frame_id = self._frame_id
        message.pose.position.x, message.pose.position.y, message.pose.position.z = target_position
        message.pose.orientation.x = quaternion[0]
        message.pose.orientation.y = quaternion[1]
        message.pose.orientation.z = quaternion[2]
        message.pose.orientation.w = quaternion[3]
        self._publisher.publish(message)
        self._status_label.setText(
            "目标已发送：[{:.4f}, {:.4f}, {:.4f}]，位移 {:.3f} m".format(
                target_position[0], target_position[1], target_position[2], distance
            )
        )

    def closeEvent(self, event):
        rospy.signal_shutdown("target GUI closed")
        super().closeEvent(event)


def main():
    rospy.init_node("bidirectional_target_gui", disable_signals=True)
    application = QtWidgets.QApplication(sys.argv)
    window = BidirectionalTargetGui()
    window.show()
    return application.exec_()


if __name__ == "__main__":
    sys.exit(main())
