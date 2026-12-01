#!/usr/bin/env python3
"""XYZ target input; the controller holds the orientation captured at activation."""
import math
import sys
import threading
import time

import rospy
from grinding_experiment.msg import GrindingDiagnostics, GrindingTarget
from PyQt5 import QtCore, QtWidgets


class GrindingTargetGui(QtWidgets.QWidget):
    def __init__(self):
        super().__init__()
        self._lock = threading.Lock()
        self._position = None
        self._last_valid = 0.0
        self._valid = False
        self._summary = "等待控制器诊断……"
        self._frame = rospy.get_param("~frame_id", "panda_link0")
        configured_velocity = rospy.get_param(
            "/grinding_energy_flow_control/trajectory_max_velocity", [0.025, 0.025, 0.025])
        try:
            limits = [float(value) for value in configured_velocity]
            self._speed_limit = min(limits) if len(limits) == 3 and all(
                math.isfinite(value) and value > 0 for value in limits) else 0.025
        except (TypeError, ValueError):
            self._speed_limit = 0.025
        self._publisher = rospy.Publisher(rospy.get_param(
            "~motion_target_topic", "/grinding_energy_flow_control/target_motion"),
            GrindingTarget, queue_size=1)
        self._subscriber = rospy.Subscriber(rospy.get_param(
            "~diagnostics_topic", "/grinding_energy_flow_control/diagnostics"),
            GrindingDiagnostics, self._diagnostics_callback, queue_size=1, tcp_nodelay=True)
        layout = QtWidgets.QVBoxLayout(self)
        grid = QtWidgets.QGridLayout()
        self._current_labels = []
        self._inputs = []
        for axis, name in enumerate("XYZ"):
            grid.addWidget(QtWidgets.QLabel(name), 0, axis + 1)
            label = QtWidgets.QLabel("--")
            self._current_labels.append(label)
            grid.addWidget(label, 1, axis + 1)
            box = QtWidgets.QDoubleSpinBox()
            box.setRange(-2.0, 2.0)
            box.setDecimals(4)
            box.setSingleStep(0.001)
            box.setKeyboardTracking(False)
            self._inputs.append(box)
            grid.addWidget(box, 2, axis + 1)
        grid.addWidget(QtWidgets.QLabel("当前位置 [m]"), 1, 0)
        grid.addWidget(QtWidgets.QLabel("最终目标 [m]"), 2, 0)
        for row, delta in enumerate((-0.010, -0.001, 0.001, 0.010), 3):
            for axis in range(3):
                button = QtWidgets.QPushButton(f"{delta * 1000:+.0f} mm")
                button.clicked.connect(lambda checked=False, a=axis, d=delta:
                                       self._inputs[a].setValue(self._inputs[a].value() + d))
                grid.addWidget(button, row, axis + 1)
        layout.addLayout(grid)
        controls = QtWidgets.QHBoxLayout()
        self._copy_button = QtWidgets.QPushButton("读取当前位置")
        self._copy_button.clicked.connect(self._copy_current)
        controls.addWidget(self._copy_button)
        controls.addWidget(QtWidgets.QLabel("单次最大位移 [m]"))
        self._max_step = QtWidgets.QDoubleSpinBox()
        self._max_step.setRange(0.001, 1.0)
        self._max_step.setDecimals(3)
        self._max_step.setValue(0.1)
        controls.addWidget(self._max_step)
        controls.addWidget(QtWidgets.QLabel("XYZ各轴速度上限 [m/s]"))
        self._speed = QtWidgets.QDoubleSpinBox()
        self._speed.setRange(min(0.00001, self._speed_limit), self._speed_limit)
        self._speed.setDecimals(5)
        self._speed.setSingleStep(0.001)
        self._speed.setKeyboardTracking(False)
        self._speed.setValue(self._speed_limit)
        self._speed.setToolTip("每次发送目标时生效；不能超过 YAML 中各轴的速度上限。")
        controls.addWidget(self._speed)
        self._send_button = QtWidgets.QPushButton("发送目标")
        self._send_button.clicked.connect(self._send_target)
        controls.addWidget(self._send_button)
        layout.addLayout(controls)
        self._diagnostics_label = QtWidgets.QLabel(self._summary)
        self._status_label = QtWidgets.QLabel("等待控制器启动并发布有效诊断。")
        layout.addWidget(self._diagnostics_label)
        layout.addWidget(self._status_label)
        self._copy_button.setEnabled(False)
        self._send_button.setEnabled(False)
        self.setWindowTitle("Grinding XYZ Target")
        self.resize(860, 350)
        self._timer = QtCore.QTimer(self)
        self._timer.timeout.connect(self._refresh)
        self._timer.start(100)

    def _diagnostics_callback(self, message):
        with self._lock:
            self._valid = (message.diagnostics_valid and message.status == message.STATUS_OK
                           and all(math.isfinite(value) for value in message.p))
            if self._valid:
                self._position = list(message.p)
                self._last_valid = time.monotonic()
            self._summary = (
                f"status={message.status}  α={message.alpha:.3f}  ρ={message.rho:.3f}  "
                f"γ={message.gamma:.3f}  β={message.beta:.3f}  E={message.tank_energy:.4f} J\n"
                f"Ruckig={'运行' if message.trajectory_active else '保持'}  "
                f"p_des=[{', '.join(f'{x:.4f}' for x in message.p_des)}]  "
                f"速度上限=[{', '.join(f'{x:.4f}' for x in message.trajectory_velocity_limit)}] m/s")

    def _snapshot(self):
        with self._lock:
            fresh = self._valid and time.monotonic() - self._last_valid < 1.0
            return fresh, None if self._position is None else list(self._position), self._summary

    def _refresh(self):
        fresh, position, summary = self._snapshot()
        self._copy_button.setEnabled(fresh)
        self._send_button.setEnabled(fresh)
        self._diagnostics_label.setText(summary)
        if position is not None:
            for label, value in zip(self._current_labels, position):
                label.setText(f"{value:.5f}")

    def _copy_current(self):
        fresh, position, _ = self._snapshot()
        if not fresh:
            return
        for box, value in zip(self._inputs, position):
            box.setValue(value)
        self._status_label.setText("已读取当前位置；调整 XYZ 后发送。")

    def _send_target(self):
        fresh, position, _ = self._snapshot()
        target = [box.value() for box in self._inputs]
        if not fresh or not all(math.isfinite(value) for value in target):
            self._status_label.setText("没有新鲜有效的控制器状态，目标未发送。")
            return
        distance = math.sqrt(sum((x-y)**2 for x, y in zip(target, position)))
        if distance > self._max_step.value():
            self._status_label.setText(f"目标未发送：位移 {distance:.3f} m 超过设定上限。")
            return
        message = GrindingTarget()
        message.header.stamp = rospy.Time.now()
        message.header.frame_id = self._frame
        message.position.x, message.position.y, message.position.z = target
        message.max_speed = self._speed.value()
        self._publisher.publish(message)
        self._status_label.setText(
            f"目标已发送：{target}，位移 {distance:.3f} m，XYZ各轴速度上限 {message.max_speed:.5f} m/s。")

    def closeEvent(self, event):
        rospy.signal_shutdown("target GUI closed")
        super().closeEvent(event)


if __name__ == "__main__":
    rospy.init_node("grinding_target_gui", disable_signals=True)
    application = QtWidgets.QApplication(sys.argv)
    window = GrindingTargetGui()
    window.show()
    sys.exit(application.exec_())
