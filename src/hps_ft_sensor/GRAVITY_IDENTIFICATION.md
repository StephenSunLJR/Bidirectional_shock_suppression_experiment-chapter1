# HPS 负载静态重力辨识

`src/hps_sensor.cpp` 里的厂家标定分支目前只传入零初始化的位姿与读数，不能直接用于标定。`scripts/hps_gravity_identify.py` 是独立的静态数据采集和离线辨识工具：不控制机器人，不更改 SDK 的标定、传感器配置或控制器，也不自动补偿 `/ft_sensor/wrench`。

## 测量约定

采集 `/ft_sensor/wrench`（默认 `panda_EE`，力和力矩以 EE 坐标表示，力矩关于 EE 原点）及 `/franka_state_controller/franka_states` 的 `O_T_EE`。只使用静止姿态，按时间戳检查两话题同步，并拒绝关节速度或姿态变化超限的采样。请核实话题名、坐标系、传感器安装变换与机器人系统时钟。不要在采集过程中重新启动或清零传感器，不要改变末端组件；否则多个姿态不再共享一个固定偏置。

数据已经经过 HPS SDK、硬件清零、`raw_wrench_bias`、轴缩放、坐标变换和滤波。因此得到的偏置是**该输出链的有效偏置**，不是传感器出厂原始电子零偏；不可直接写入 `raw_wrench_bias`。固定姿态清零后记录仍可辨识相对重力变化，但偏置包含了清零姿态的重力，不可简单将结果当作未清零传感器的偏置。

采用

```
g_E = R_B_E.T * [0, 0, -9.80665]
F_E = b_F + s * m * g_E
tau_E = b_tau + (s * m * r_EC) × g_E
```

其中 s 为全局力方向符号、r_EC 是从 EE 原点指向负载整体重心的向量。先线性拟合有符号质量和一阶矩，再求质量与重心。输出 `com_ee_m` 是 EE 坐标与 EE 原点下的结果。只有明确传入并核实 `--ee-to-sensor-translation`、`--ee-to-sensor-rpy`，才输出 `com_sensor_m`；变换采用 `Rz(yaw) Ry(pitch) Rx(roll)`，平移为 EE 原点指向传感器原点、以 EE 轴表示，单位 m。`gravity_response_sign` 不是自动修正指令，需结合实际施力方向验证。

配置示例 `raw_wrench_scale: [1,1,-1,1,1,1]` 对力的单轴反号并非统一三维刚体旋转，可能与所采用的刚体重力模型不一致。不能仅因为 `quality_pass` 为真就认定变换正确；请结合已知方向施力、多姿态独立验证和接线安装检查。实际 `/hps_wrench_publisher` 运行参数不一定与磁盘配置相同。

## 操作

保持安全、无外界接触，启动现有 HPS 话题和 Franka 状态话题。采集期间只使用已有的、你确认可控的方式移动机器人；工具本身不会运动机器人。在需要测量的姿态停稳后按 Enter 记录，建议 10～16 个覆盖不同重力方向的姿态。避免只绕重力轴旋转；不能为了覆盖姿态而超出机械臂或负载允许范围。完成输入 q。CSV 必须是不存在的新文件。

```
source /opt/ros/noetic/setup.bash
source /home/franka/stephensun/devel_diagnostics/setup.bash
python3 /home/franka/stephensun/src/hps_ft_sensor/scripts/hps_gravity_identify.py collect --csv /tmp/hps_gravity_samples.csv
```

检查当前实际话题和参数（若状态命名空间不同，用 `--state-topic` 指定）：

```
rostopic list | grep -E 'wrench|franka_states'
rostopic hz /ft_sensor/wrench
rostopic hz /franka_state_controller/franka_states
rosparam get /hps_wrench_publisher
```

离线拟合，输出文件也必须是不存在的新文件：

```
python3 /home/franka/stephensun/src/hps_ft_sensor/scripts/hps_gravity_identify.py fit \
  --csv /tmp/hps_gravity_samples.csv --output /tmp/hps_gravity_result.json
```

如已从实际运行参数和安装检查确认 EE 到传感器的平移与 RPY，可以附加两个选项，例如（下面数值来自配置文件，仅作示例，须先核实）：

```
  --ee-to-sensor-translation 0 0 0.03 \
  --ee-to-sensor-rpy 0 3.141592653589793 2.356194490192345
```

脚本要求至少 6 个姿态，但留一验证意味着至少 7 个；建议更多。姿态覆盖不足时不输出辨识值。`quality_pass` 使用默认的留一最大误差 0.3 N、0.03 Nm，只是可调的初筛阈值，不保证实际标定质量或安全。拟合后还应另采未用于辨识的姿态，验证补偿公式与方向；再以低速无接触轨迹检查动态残差。工具不进行运动惯性补偿或传感器内部标定。

