#!/usr/bin/env python3
"""Apply one controller gain group per click during a Gazebo experiment."""

import math
import sys
import threading

import rospy
from dynamic_reconfigure.msg import DoubleParameter
from dynamic_reconfigure.srv import Reconfigure, ReconfigureRequest
from grinding_experiment.msg import GrindingDiagnostics
from PyQt5 import QtCore, QtWidgets


GROUPS = (
    ("tracking_velocity_gain", "Kγ · tracking_velocity_gain", "velocity_gain_j", 7, 500.0,
     [10, 10, 10, 8, 6, 4, 2]),
    ("tracking_position_gain", "Kp · tracking_position_gain", "position_gain_j", 7, 500.0,
     [10, 10, 10, 8, 6, 4, 2]),
    ("tracking_integral_gain", "Ki · tracking_integral_gain", "integral_gain_j", 7, 200.0,
     [0] * 7),
    ("task_stiffness", "K₀ · task_stiffness [N/m]", "task_stiffness_", 3, 2000.0,
     [100] * 3),
    ("task_damping", "D₀ · task_damping [N·s/m]", "task_damping_", 3, 500.0,
     [12] * 3),
)


class GrindingGainGui(QtWidgets.QWidget):
    result = QtCore.pyqtSignal(str, bool, str)

    def __init__(self):
        super().__init__()
        self._lock = threading.Lock()
        self._latest = None
        self._ready = False
        self._pending = set()
        self._service = rospy.get_param(
            "~reconfigure_service",
            "/grinding_energy_flow_control/tracking_gains/set_parameters")
        self._groups = {}
        outer = QtWidgets.QVBoxLayout(self)
        outer.addWidget(QtWidgets.QLabel(
            "各组分别填写并点击“应用”；目标值按下方渐变时间进入控制器。下方显示实际生效值。"))
        outer.addWidget(QtWidgets.QLabel(
            "仿真调参：在线改变 K₀ 会改变储能；当前能量罐不结算这项增益变化。"))
        scroll = QtWidgets.QScrollArea()
        scroll.setWidgetResizable(True)
        body = QtWidgets.QWidget()
        layout = QtWidgets.QVBoxLayout(body)
        for key, title, prefix, count, maximum, defaults in GROUPS:
            group = QtWidgets.QGroupBox(title)
            row = QtWidgets.QHBoxLayout(group)
            raw = rospy.get_param("/grinding_energy_flow_control/" + key, defaults)
            try:
                values = [float(value) for value in raw]
                if len(values) != count or not all(math.isfinite(v) and 0 <= v <= maximum for v in values):
                    raise ValueError("invalid configured gains")
            except (TypeError, ValueError):
                values = defaults
            boxes = []
            for index, value in enumerate(values):
                cell = QtWidgets.QVBoxLayout()
                cell.addWidget(QtWidgets.QLabel(
                    "J{}".format(index + 1) if count == 7 else "XYZ"[index]))
                box = QtWidgets.QDoubleSpinBox()
                box.setRange(0, maximum)
                box.setDecimals(4)
                box.setSingleStep(1 if count == 7 else 0.5)
                box.setKeyboardTracking(False)
                box.setValue(value)
                boxes.append(box)
                cell.addWidget(box)
                row.addLayout(cell)
            button = QtWidgets.QPushButton("应用这一组")
            button.setEnabled(False)
            button.clicked.connect(lambda checked=False, name=key: self._apply(name))
            row.addWidget(button)
            actual = QtWidgets.QLabel("实际值：等待有效诊断")
            section = QtWidgets.QVBoxLayout()
            section.addWidget(group)
            section.addWidget(actual)
            layout.addLayout(section)
            self._groups[key] = (prefix, boxes, button, actual)
        layout.addStretch()
        scroll.setWidget(body)
        outer.addWidget(scroll)
        footer = QtWidgets.QHBoxLayout()
        footer.addWidget(QtWidgets.QLabel("渐变时间 [s]"))
        self._ramp = QtWidgets.QDoubleSpinBox()
        self._ramp.setRange(0.01, 10.0)
        self._ramp.setDecimals(2)
        self._ramp.setSingleStep(0.1)
        self._ramp.setValue(float(rospy.get_param(
            "/grinding_energy_flow_control/tracking_gain_ramp_duration", 1.0)))
        footer.addWidget(self._ramp)
        footer.addStretch()
        outer.addLayout(footer)
        self._status = QtWidgets.QLabel("等待控制器运行并发布有效诊断。")
        outer.addWidget(self._status)
        self.result.connect(self._on_result)
        self._subscriber = rospy.Subscriber(
            rospy.get_param("~diagnostics_topic", "/grinding_energy_flow_control/diagnostics"),
            GrindingDiagnostics, self._on_diagnostics, queue_size=1, tcp_nodelay=True)
        self._timer = QtCore.QTimer(self)
        self._timer.timeout.connect(self._refresh)
        self._timer.start(200)
        self.setWindowTitle("Grinding 在线控制增益 · 仿真")
        self.resize(1180, 710)

    def _on_diagnostics(self, message):
        with self._lock:
            self._latest = {key: list(getattr(message, key)) for key in self._groups}
            self._ready = message.diagnostics_valid and message.status == message.STATUS_OK

    def _refresh(self):
        with self._lock:
            latest, ready = self._latest, self._ready
        for key, (_, _, button, actual) in self._groups.items():
            button.setEnabled(ready and key not in self._pending)
            if latest is not None and ready:
                actual.setText("实际值：" + ", ".join("{:.4f}".format(v) for v in latest[key]))
            elif not ready:
                actual.setText("实际值：等待有效诊断")

    def _apply(self, key):
        if not self._ready or key in self._pending:
            return
        prefix, boxes, button, _ = self._groups[key]
        suffixes = [str(i + 1) for i in range(7)] if len(boxes) == 7 else list("xyz")
        values = {prefix + suffix: box.value() for suffix, box in zip(suffixes, boxes)}
        values["gain_ramp_duration"] = self._ramp.value()
        self._pending.add(key)
        button.setEnabled(False)
        self._status.setText("正在提交 {}……".format(key))
        threading.Thread(target=self._call_service, args=(key, values), daemon=True).start()

    def _call_service(self, key, values):
        try:
            rospy.wait_for_service(self._service, timeout=2.0)
            request = ReconfigureRequest()
            request.config.doubles = [DoubleParameter(name=name, value=value)
                                      for name, value in values.items()]
            response = rospy.ServiceProxy(self._service, Reconfigure)(request)
            returned = {item.name: item.value for item in response.config.doubles}
            accepted = all(name in returned and math.isclose(returned[name], value,
                            rel_tol=1e-9, abs_tol=1e-9) for name, value in values.items())
            message = ("目标值已接受；查看下方实际值确认渐变完成。" if accepted else
                       "控制器未接受全部输入值，请检查范围及动态配置。")
            self.result.emit(key, accepted, message)
        except (rospy.ROSException, rospy.ServiceException) as error:
            self.result.emit(key, False, str(error))

    @QtCore.pyqtSlot(str, bool, str)
    def _on_result(self, key, accepted, message):
        self._pending.discard(key)
        self._status.setText("{}：{}".format(key, message))
        self._refresh()

    def closeEvent(self, event):
        rospy.signal_shutdown("gain GUI closed")
        super().closeEvent(event)


if __name__ == "__main__":
    rospy.init_node("grinding_gain_gui", disable_signals=True)
    application = QtWidgets.QApplication(sys.argv)
    window = GrindingGainGui()
    window.show()
    sys.exit(application.exec_())
