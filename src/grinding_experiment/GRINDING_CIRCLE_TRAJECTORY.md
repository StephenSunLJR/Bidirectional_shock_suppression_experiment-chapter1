# 独立圆轨迹跟踪任务

`grinding_circle_controller_main.cpp` 是独立 ROS 适配插件，链接未修改的 `grinding_control_core`，不修改原控制器源文件或原参数文件。它与原控制器使用相同控制器名称、力接口、姿态保持、零空间、力矩限幅、诊断及返回逻辑，因此不能同时运行。普通目标点接口在该任务插件中不接收指令。

启动时以实际末端位置 `p0` 为圆周起点；圆心为 `(p0.x-0.1, p0.y)`，从起点沿 Y 正方向逆时针运动。XY 范围为 `x ∈ [p0.x-0.2,p0.x]`、`y ∈ [p0.y-0.1,p0.y+0.1]`，Z 保持 `p0.z`。确认整条空间路径、工具和外部环境在所有位置均可达且安全。XY 轨迹是 `x=p0.x+R(cos θ-1), y=p0.y+R sin θ`。原控制器启动时的姿态作为目标姿态。

半径 0.1 m、稳态合速度 0.05 m/s、15 圈，2 秒加速及 2 秒减速；相位加减速采用五次多项式，整段从静止开始并停在起点，总计约 190.50 s。稳态段 `|v_des|=0.05 m/s`；参考点匀速不保证真实机器人匀速，也不保证能量/速度约束持续满足。每圈 12.57 s（稳态）。具体参数在 `config/grinding_circle_trajectory.yaml`。控制器读取原 `trajectory_max_velocity/acceleration/jerk` 以保守检查参考轨迹，不能替代关节级或碰撞安全验证。

控制器被激活只保持启动点，不自动开始圆周。显式请求 `/grinding_energy_flow_control/start_circle`；该服务只表示请求被接受，实际是否开始应查询 `/grinding_energy_flow_control/circle_status`。启动前需外力有效、实测位置距离激活点不超过 3 mm 且最大关节速度不超过 0.03 rad/s；不满足则状态为 rejected，必须重新激活控制器后才允许再次请求。原控制器条件检查失败、力传感器过期、控制输出无效或请求安全返回会使任务状态为 interrupted，不会自动恢复运行。故障处理仍沿用原控制器，并不保证故障时平滑停止；有关实际停止和避碰必须单独验证。按原启动器 Ctrl+C 会请求关节返回，这本身会运动，需事先确认路径安全。

`GrindingDiagnostics` 继续记录 `p_des`、`dp_des`、`ddp_des`、`p`、`p_n`，其中 `p_des` 是轨迹参考，可用于检查速度和跟踪误差；`trajectory_active` 对应运行状态，`p_goal` 是启动点。日志默认 `~/.ros/grinding_circle_logs/`。原 GUI 的目标发送功能不适用于这个专用插件。

尚未连接实机验证；模拟使用 `grinding_circle_simulation.yaml` 的假硬件参数，与实机配置不同，不可将仿真结果视为实机稳定或安全保证。新插件和相关参数在隔离 `/tmp/grinding_circle_devel` 中构建，旧环境不会自动获得它。原参数 `maximum_torque_step=100`、`absolute_torque_limit=[300,300,300,300,80,80,80]` 仅为软件设定，不能视为安全力矩；启动前必须完成独立验证。既往曾发生传感器故障与 Reflex，不要在未验证后直接执行实机轨迹。
