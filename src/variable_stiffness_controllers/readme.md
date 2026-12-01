# Bidirectional 控制器运行命令

以下命令均在工作空间根目录执行：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
```

实机运行前应在 Franka Desk 中解锁机械臂、启用 FCI，并确认机械臂不处于 `Reflex` 或 `User stopped` 状态。

## 1. 单独测试力传感器

终端 1：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
roslaunch hps_ft_sensor hps_ft_sensor.launch
```

终端 2，读取实时数据：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
rostopic echo /ft_sensor/wrench
```

查看发布频率：

```bash
rostopic hz /ft_sensor/wrench
```

## 2. 力传感器强制为零时启动控制器

终端 1，启动 Franka、加载控制器，但不启动真实力传感器：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
roslaunch variable_stiffness_controllers bidirectional_energy_flow_control.launch \
  robot_ip:=172.16.0.2 \
  start_ft_sensor:=false
```

终端 2，持续发布零力输入，并保持该命令运行：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
rostopic pub -r 250 /ft_sensor/wrench geometry_msgs/WrenchStamped \
  "header:
  seq: 0
  stamp: {secs: 0, nsecs: 0}
  frame_id: 'panda_EE'
wrench:
  force: {x: 0.0, y: 0.0, z: 0.0}
  torque: {x: 0.0, y: 0.0, z: 0.0}"
```

终端 3，确认控制器已经订阅零力话题：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
rostopic info /ft_sensor/wrench
```

然后启动控制器：

```bash
rosservice call /controller_manager/switch_controller \
  "start_controllers: ['bidirectional_energy_flow_control']
stop_controllers: []
strictness: 2
start_asap: false
timeout: 0.0"
```

## 3. 使用 Ruckig 路径规划启动控制器

确认以下参数在 `config/bidirectional_energy_flow_control.yaml` 中已经启用：

```yaml
trajectory_enabled: true
trajectory_control_period: 0.001
trajectory_max_velocity: [0.03, 0.03, 0.03]
trajectory_max_acceleration: [0.08, 0.08, 0.08]
trajectory_max_jerk: [0.3, 0.3, 0.3]
```

终端 1，同时启动 Franka、真实力传感器并加载控制器：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
roslaunch variable_stiffness_controllers bidirectional_energy_flow_control.launch \
  robot_ip:=172.16.0.2 \
  start_ft_sensor:=true \
  start_tracking_gain_gui:=true
```

终端 2，确认力传感器有实时数据：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
rostopic echo -n 1 /ft_sensor/wrench
```

然后启动控制器。启动瞬间的末端位姿会自动作为初始保持目标：

```bash
rosservice call /controller_manager/switch_controller \
  "start_controllers: ['bidirectional_energy_flow_control']
stop_controllers: []
strictness: 2
start_asap: false
timeout: 0.0"
```

终端 3，启动 Qt 目标点设置界面：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
rosrun variable_stiffness_controllers bidirectional_target_gui.py
```

界面操作顺序：

1. 点击“读取当前位姿”。
2. 输入目标 XYZ，或者使用 XYZ 的 `±1 mm`、`±10 mm` 按钮调整。
3. 保持“保持已锁定目标姿态”勾选。姿态在点击“读取当前位姿”时只锁定一次，不会在发送新目标时重新读取实际姿态。
4. 点击“发送目标点”，Ruckig 会为新的 XYZ 目标生成轨迹。

界面默认拒绝距离当前末端超过 `0.10 m` 的单次目标。需要时可在确认工作空间安全后修改“单次最大位移”。UI 发送的 XYZ 只是最终目标；控制器每周期接收的是 Ruckig 输出的连续 `p_des/dp_des/ddp_des`。在运动中重新设定目标时，新轨迹从上一周期的规划参考状态续接，不会从实际末端位置重置。当前版本只规划 XYZ，因此控制器始终保持启动时的末端姿态，UI 姿态不会直接进入控制回路。

如需在终端查看 Ruckig 生成的实时参考轨迹：

```bash
rostopic echo /bidirectional_energy_flow_control/diagnostics
```

其中主要字段为 `trajectory_active`、`trajectory_position`、`trajectory_velocity` 和 `trajectory_acceleration`。

### 启动 PlotJuggler 并记录实验数据

历史 CSV 的可视化不需要连接 ROS 或机械臂。在桌面终端运行：

```bash
cd /home/franka/stephensun
python3 src/variable_stiffness_controllers/scripts/plot_bidirectional_history.py
```

默认读取 `~/.ros/bidirectional_logs/` 中最后修改的 Bidirectional CSV；如果设置了 `ROS_HOME`，则使用该目录下的 `bidirectional_logs`。也可以指定文件和相对于该文件首条记录的时间范围：

```bash
python3 src/variable_stiffness_controllers/scripts/plot_bidirectional_history.py \
  /home/franka/.ros/bidirectional_logs/bidirectional_20261130_195637_655920_run2.csv \
  --start 160 --end 163
```

窗口按位置、力、能量与 α、功率、跟踪误差、补偿、关节及状态分标签显示；底部工具栏支持缩放、平移和保存图片。力曲线会隐藏传感器无效或过期的样本；可在 Status 标签查看状态和数据年龄。如果 CSV 本身没有这些标志，工具无法自动判断数据有效性。力和力矩保留记录中的输入坐标系，力矩参考点为末端原点，不应直接当成传感器坐标系原点的额定力矩。

默认显示每条记录。`--stride 10` 可降低大文件绘图负担，但可能漏掉瞬态峰值；排查碰撞或高频振动时应使用默认值并用 `--start/--end` 截取。无图形桌面时可加 `--save-dir /tmp/bidirectional_plots` 导出 PNG。

实时监控和实验记录：

控制器运行后，在新终端启动统一监控节点和预配置的 PlotJuggler 布局：

```bash
cd /home/franka/stephensun
source /opt/ros/noetic/setup.bash
source devel_diagnostics/setup.bash
roslaunch variable_stiffness_controllers bidirectional_plot.launch
```

布局使用 `/bidirectional_plot/metrics` 消息，分别显示力传感器六维输入、α、三组末端位置、能量、功率、笛卡尔跟踪误差、速度误差、积分及补偿力。能量和功率位于不同标签页。位置与笛卡尔跟踪量使用 `panda_link0` 轴；传感器输入保留 `external_wrench_frame` 配置的坐标系，默认为 `panda_EE`。消息中还包含六维 PID 增益，可在 PlotJuggler 的变量列表中手动添加。

监控节点只转发状态正常、传感器有效且新鲜、各字段有限的样本，默认以 50 Hz 发布。无效时不会发布新点，已有曲线可能停在最后一个有效值；请结合原始诊断状态判断。50 Hz 监控不适合分析高于 25 Hz 的振动。需要修改发布频率可在启动命令后追加 `publish_rate:=100.0`。

要查看完整、未经过监控节点降频的诊断数据，可以在 PlotJuggler 的 `Streaming -> ROS Topic Subscriber` 中另行订阅：

```text
/bidirectional_energy_flow_control/diagnostics
```

需要绘制和记录的字段：

| 数据 | PlotJuggler 字段 |
| --- | --- |
| 实际末端轨迹 XYZ | `p[0]`、`p[1]`、`p[2]` |
| 实际末端线速度 XYZ | `dp[0]`、`dp[1]`、`dp[2]` |
| 目标位置 | `p_des[0]`、`p_des[1]`、`p_des[2]` |
| 目标速度 | `dp_des[0]`、`dp_des[1]`、`dp_des[2]` |
| 名义机器人位置 | `p_n[0]`、`p_n[1]`、`p_n[2]` |
| 名义机器人速度 | `dp_n[0]`、`dp_n[1]`、`dp_n[2]` |
| 目标与名义机器人位置误差 | `p_des_minus_p_n[0]`、`p_des_minus_p_n[1]`、`p_des_minus_p_n[2]` |
| 目标与实际末端位置误差 | `p_des_minus_p[0]`、`p_des_minus_p[1]`、`p_des_minus_p[2]` |
| 名义与实际末端位置误差 | `p_n_minus_p[0]`、`p_n_minus_p[1]`、`p_n_minus_p[2]` |
| 真实机器人零空间任务泄漏 | `nullspace_task_leakage[0..5]` |
| 名义机器人零空间任务泄漏 | `nominal_nullspace_task_leakage[0..5]` |
| 双向能量调节系数 | `alpha` |

所有位置和线速度均在 `panda_link0` 坐标系下表达。实验结束后使用 PlotJuggler 的 `File -> Save Data` 保存数据。

补偿控制器已改为六维笛卡尔误差：`e=[p_n-p, e_R(R_n,R)]`，
`delta_v=[v_n-v, omega_n-omega]`，补偿旋量为
`W_c=K_v*delta_v+K_p*e+K_i*integral(e)`。六个分量均在 `panda_link0` 轴下，
顺序为 XYZ、旋转 XYZ；三个增益及积分限值现在均须填写 6 项。
真实侧为 `(1-alpha)*J_r^T*W_c`，名义侧为 `-lambda*alpha*J_n^T*W_c`；
名义侧速度反馈采用隐式积分。力/力矩乘相应速度差计算功率，原有 α 滤波、
死区、能量罐及强制 α 逻辑保持原实现。积分初始化和 reset_integral 都会清零。
姿态误差使用 SO(3) 的正弦误差，接近 180° 存在退化；参数是实验初值，未经实机验证。

零空间关节姿态、名义关节动力学和关节空间安全返回仍保留。当前离散能量罐功率
使用积分前的速度和旋量，名义侧反馈的隐式修正与输出限幅未在该记账中闭合，
不能据此认定实机无源或安全。修改诊断消息后须重新编译并重启其发布/订阅节点。

### 在线调节补偿控制器参数

控制器运行期间执行：

```bash
source /opt/ros/noetic/setup.bash
source /home/franka/stephensun/devel_diagnostics/setup.bash
rosrun rqt_reconfigure rqt_reconfigure
```

在界面中展开 `/bidirectional_energy_flow_control/tracking_gains`。六维末端轴
`x/y/z/rx/ry/rz` 的 `velocity_gain`、`position_gain` 和 `integral_gain` 会在线更新；
`gain_ramp_duration` 控制增益渐变时间，`reset_integral` 执行一次积分清零。
诊断话题和 CSV 中的三组 `tracking_*_gain` 是实际生效值。

也可以随控制器同时打开界面：

```bash
roslaunch variable_stiffness_controllers bidirectional_energy_flow_control.launch \
  robot_ip:=172.16.0.2 start_ft_sensor:=true start_tracking_gain_gui:=true
```
