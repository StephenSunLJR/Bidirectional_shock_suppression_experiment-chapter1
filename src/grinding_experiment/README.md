# Grinding experiment：控制器设计与数据契约

## 双模型笛卡尔跟踪模式

`cartesian_tracking_enabled: true` 时，以基坐标系下的名义与真实末端位置差、
姿态误差、线速度和角速度差构成六维 PID 力旋量；分量顺序为平移 XYZ、转动 XYZ。
真实侧使用 `(1-alpha)*J_r^T*w_c`，名义侧使用 `-alpha*J_n^T*w_c`。
α 所需的 b 使用 `(V_n-V_r)^T*w_c`，β 的补偿功率使用 `V_r^T*w_c`，
不能将两个不同雅可比映射后的关节力矩视为同一数值。笛卡尔误差积分按轴限幅，
姿态误差是 SO(3) 正弦误差，其时间导数在大角度下不等于简单角速度差。
隐式部分使用 `alpha*J_n^T*K_v*J_n`，名义关节 q、dq、M 仍然保留用于动力学、
雅可比和零空间计算；这不是直接对六维末端状态进行独立动力学积分。

新参数 `cartesian_tracking_{velocity,position,integral}_gain` 与
`cartesian_tracking_integral_limit` 均为 6 项，平移和转动单位不同。YAML 中的值
仅是未验证的实验初值，不能从旧的七关节增益推导，也不能直接当作实机安全增益。
旧七关节增益和 GUI 的七关节跟踪设置在此模式下不起作用；任务刚度/阻尼仍可在线调整，
笛卡尔跟踪增益当前只在启动时读取。`tracking_error` 等七关节诊断仅作参考；新增
`cartesian_tracking_error`、`cartesian_tracking_velocity_error`、
`cartesian_tracking_integral`、`cartesian_compensation_wrench` 及对应增益字段。
`compensation_torque` 是真实模型的 J_r 映射，`bidirectional_torque` 是名义 J_n 映射。

当前能量罐仍使用更新前功率和上下界截断，隐式反馈与力矩限幅的离散能量一致性、
零空间漏耦合与故障处理均尚未完成证明或实机验证。不要据此认定无源或碰撞力安全。
设置 `cartesian_tracking_enabled: false` 可用于历史回归；旧版消息类型需要重启所有节点。
本节覆盖下文旧关节跟踪公式、增益和时间顺序的相关表述。

## 姿态与目标接口

名义侧和真实侧都以控制器激活时的姿态为绝对姿态参考，分别使用
`nominal_orientation_stiffness`、`nominal_orientation_damping` 和
`real_orientation_stiffness`、`real_orientation_damping`。姿态弹簧势能及功率
分别计入两侧储能和功率；增益为初始实验值，未经实机验证。
`PoseStamped.orientation` 被忽略，`GrindingTarget` 只有 XYZ 和速度，
因此当前没有外部目标姿态设定接口。

笛卡尔跟踪模式下，名义和真实末端之间的相对姿态/角速度 PID 仍可产生力矩，
且外力矩进入名义动力学及相关功率计算，零空间投影使用 6×7 雅可比；
位置轨迹只规划 XYZ。受功率调节、饱和与模型误差等因素影响，不能保证姿态完全不变，
也未证明控制系统无源或安全。旋转误差在 180° 附近存在退化。

本节覆盖下文旧三维设计的相关描述；下文保留了原控制器设计与历史验证记录。

## 当前阶段和文件归属

第1-8步代码已具备：独立算法核心、ROS/Franka 插件、直线轨迹、动态调参、启动和调试工具。
第9步提供假硬件软件联调和实机操作流程；实机保持、运动、接触实验未执行。
Gazebo 入口另行使用真实 Panda 模型、Franka 关节外力矩估计和 40×40×20 cm 地面物块；与线性假硬件入口分开。
按用户要求，生产配置的六个人工实验参数保持未填写，不用软件测试值代替。

```text
grinding_experiment/
├── CMakeLists.txt / package.xml
├── grinding_experiment_plugin.xml
├── include/
│   ├── grinding_energy_flow_control.h
│   └── grinding_energy_flow_control_main.h
├── src/
│   ├── grinding_energy_flow_control.cpp
│   └── grinding_energy_flow_control_main.cpp
├── config/
│   ├── grinding_energy_flow_control.yaml   # 生产参数接口，六项.nan
│   ├── grinding_simulation.yaml            # 仅线性假硬件测试用
│   ├── grinding_gazebo.yaml                # 仅 Panda Gazebo 接触仿真用
│   ├── grinding_plotjuggler.xml            # 常用变量实时曲线布局
│   └── grinding_plotjuggler_full.xml       # 完整诊断话题的指定变量曲线布局
├── cfg/GrindingTrackingGains.cfg
├── msg/GrindingDiagnostics.msg / GrindingPlot.msg / GrindingTarget.msg
├── launch/
│   ├── grinding_controller.launch
│   ├── grinding_energy_flow_control.launch
│   ├── grinding_simulation.launch
│   └── grinding_gazebo.launch
├── urdf/panda_grinding.urdf.xacro           # Panda+椭圆工具，无末端六维传感器
├── meshes/elliptic_tool.stl               # 椭圆工具示意外形
├── worlds/contact_block.sdf                # 40×40×20cm 地面接触物块
├── scripts/
│   ├── record_grinding_diagnostics.py
│   ├── grinding_plot_monitor.py
│   ├── grinding_plot_full_monitor.py
│   ├── generate_plotjuggler_layouts.py
│   ├── grinding_target_gui.py
│   ├── grinding_gain_gui.py
│   └── safe_ctrl_c_launcher.py
├── test/                                  # 核心、接口、工具、整链路测试
└── VALIDATION.md                           # 软件结果与实机待验证项目
```

包根目录布局参考 unified_controllers。核心库为 grinding_control_core，插件库为 grinding_experiment；
插件类型 grinding_experiment/GrindingEnergyFlowControl 对应 GrindingEnergyFlowControlMain。
直线轨迹实现在本包；HPS 仍使用独立 hps_ft_sensor 节点。
为隔离旧控制器的 KDL 等依赖，旧包增加默认关闭的 VARIABLE_STIFFNESS_TRAJECTORY_ONLY 选项；
它只用于独立构建现有轨迹包装器，正常工作空间构建默认不变。

## 维度、坐标和接口

| 量 | 约定 |
|---|---|
| 实际/名义关节状态、PID、关节力矩 | 7维，panda_joint1 到 panda_joint7；不锁定第三关节 |
| 任务位置、速度、刚度和阻尼 | XYZ 三维，基坐标系；K_0、D_0 为3×3 |
| 任务雅可比 | J_p 为3×7，零空间投影也使用此雅可比 |
| 外力 | 末端原点的环境对机器人作用力，在基坐标系表达，单位N |
| 力矩接口 | Nm，不重复添加 Franka 内置重力补偿 |
| 模型 | M(q)、C(q,dq)dq、J_p(q)、末端变换；名义模型在 q_n、dq_n 处计算，同一负载，无额外 lambda 缩放 |
| 目标 | 直线插值控制 XYZ；目标姿态固定在控制器激活时，没有外部目标姿态接口 |

HPS 先将六维力旋量平移到末端原点；Main 使用当前模型末端姿态将输入力旋转到基坐标系。
姿态控制或笛卡尔跟踪开启时，传感器六维力旋量进入名义模型和相关功率计算。
目标速度、加速度作为轨迹状态和诊断保留；任务阻尼作用于绝对末端速度，不增加速度误差反馈或加速度前馈。
轨迹使用实际控制周期 h 和公共五次时间参数，按各轴速度、加速度及 jerk 上限确定运动时间；空间参考点位于起点至终点的直线上，姿态参考为激活时姿态。

## 初始化和跨周期状态

实际输入和模型有效后，q_n=q、dq_n=dq；零空间参考捕获同一启动关节位置。
关节积分清零；alpha=0、rho=1、gamma=1、beta=1，能量罐设为 YAML 中的初值。
初始位置目标为实际末端位置，参考速度、加速度置零。
初始调节值不是对能量上限的豁免，第一有效控制周期即执行下述判断。

ControlState 保存下一周期需要的名义状态、积分、零空间参考、四个调节量和能量罐。
一个周期使用候选状态计算，只有完整计算有效才提交；无效模型、非有限输入或结果不能部分推进名义状态/积分/能量。
ControlOutput 返回算法状态和限幅前力矩；硬件限幅及异常回退由 Main 负责。

## 已确认的控制规则

1. 关节误差 e_nr=q_n-q，补偿器为 K_gamma*d(e_nr)/dt + K_p*e_nr + K_i*integral(e_nr)。积分逐关节限幅。
2. alpha 允许跳变；能量到下界时 alpha=1 的优先级最高。否则 A、B 须分别严格大于 `alpha_power_a_min`、`alpha_power_b_min` 才计算 alpha，其余取零。阈值仅用于切换判断，能量记账仍使用原始功率；不存在滞环或滤波。真实低功率作用也可能被忽略，阈值需要结合标定和实验验证。
3. K_T=0 的条件是 P_task>=0 且 E_tank<=E_lower；rho 保持条件同样是 K_T=0 且 P_task>=0。
4. rho=1 必须使用候选 rho=1 的真实能量判断。保留原始 rho_E 用于诊断，实际生效值限制在 [rho_min, 1]；不增加恢复限速。
5. gamma 只限制加权弹簧功率，上界是固定 YAML 参数；不是能量罐总放能上限，也不做碰撞阶段判断。
6. beta 限制真实侧计算运动功率，只做上限饱和，需求降低后允许回落。
7. 阻尼耗散 sigma*P_D 与三个记账功率的负部分可充能；正负分量同时结算。
8. 允许一步低于正下界；若更新能量为负则置零。上界仍限制过度充能。
9. 零空间姿态使用启动时关节参考；笛卡尔跟踪模式下投影使用六维任务雅可比。

## 单周期计算次序

为避免代数循环，先冻结实测状态、当前名义状态、当前轨迹参考，以及上一周期 alpha_-、rho_-、E_k。
以下所有能量和功率均基于这一份积分前快照。U_n0=0.5*e_dn^T*K_0*e_dn，U_r0 同理。

| 顺序 | 计算 | 依赖和时间约定 |
|---|---|---|
| 1 | 验证输入与周期，计算实际/名义模型 | 无效则本周期不提交状态 |
| 2 | 任务误差、关节误差、积分候选、tau_c | 本周期 q_n、dq_n 均为积分前值 |
| 3 | 动能 T_n、T_r，势能基值 U_n0、U_r0，以及 a、b | a=(dp_n-dp)^T*F_ext；b=(dq_n-dq)^T*tau_c |
| 4 | alpha | E_k<=E_lower 时取1；否则 A 或 B 未严格超过各自最小值时取0；其余取 min(A/B,1) |
| 5 | S_T、任务预览功率、K_T | S_T=0 当 E_k>=E_upper；P_preview=rho_-*((1-alpha)*e_dn^T*K_0*dp_n+alpha*e_dr^T*K_0*dp) |
| 6 | rho | 先判断候选 rho=1 的能量；再判断保持；否则将原式 rho_E 限制在 [rho_min, 1] |
| 7 | 用生效 rho 重算 P_task,0，确定 gamma | 固定上界限制弹簧正功率 |
| 8 | beta 候选及饱和值 | 使用本周期 alpha、rho、gamma 和实际末端速度 |
| 9 | 重新核算 P_D、P_G、P_B、A、B 及参数变化能量 | 全部使用实际生效的调节量；变化能量按下节结算 |
| 10 | 更新能量罐并记录上下界/置零状态 | 本周期只使用开始时 E_k 判断开关，不在同一周期递归重算参数 |
| 11 | 计算两侧力矩、零空间项和名义积分候选 | 任务阻尼、零空间阻尼和名义侧跟踪速度反馈采用隐式速度更新 |
| 12 | 检查结果、提交状态并保存诊断 | 计算力矩与 Main 实际下发力矩分别记录 |

名义侧双向速度反馈采用隐式速度，冻结 alpha 和实测速度于 k：
`(M_n+h*D_n+h*alpha*K_v)*dq_n_next = M_n*dq_n + h*(tau_explicit + alpha*K_v*dq_n)`。
其中 `tau_explicit` 已含原先按 k 计算的 `-alpha*tau_c`；位置与积分项仍按 k 计算。
真实侧和 α/能量罐功率判断仍使用积分前 `tau_c`。因此积分前诊断
`bidirectional_torque=alpha*tau_c(k)` 与实际用于名义积分的
`nominal_bidirectional_torque_applied=alpha*(tau_c(k)+K_v*(dq_n_next-dq_n))` 不同。
该差异会改变离散功率收支；当前能量罐仍按 k 时刻功率结算，不能据此宣称修正后的
整个离散系统无源或能量守恒，需另行推导及验证。此改动不代替模型异常的安全处置。

K_T 的无循环等价式为：`K_T=0 iff E_k<=E_lower and P_preview>=0`，否则取1。
它使用调节前正的 rho_-，避免先依赖尚未确定的 rho/gamma。
在正常参数域内，K_T=0 时最终门控 P_task=0，故 rho 保持条件中的 P_task>=0 自动成立。
这是对修正条件的离散执行解释，不使用上一周期 K_T 延迟一拍。

rho 的分支优先级：

```text
E_one = T_r + U_r0 + E_comp_bar
if E_one <= E_max and K_T == 1: rho = 1
else if K_T == 0:              rho = rho_previous
else:                          rho = clamp((E_max - E_comp_bar - T_r) / U_r0, rho_min, 1)
```

最后一分支才计算原始 rho_E，诊断用 rho_energy_candidate_valid 标记是否真的计算过；
rho_energy_candidate 保留限幅前的有限值，rho 为实际生效值。零分母或非有限结果仍作为无效计算处理。
当 T_r+E_comp_bar+rho_min*U_r0 > E_max 时，下限与能量上限不能同时满足；
此时生效 rho=rho_min，但 real_energy_constraint_satisfied 会如实为 false，不代表能量被限制住。
按当前规则，能量到下界但弹簧功率为负时仍可能允许恢复 rho，不额外增加禁止条件。

令 P0 为使用生效 rho 的 P_task,0，P_gamma_max 为固定弹簧功率上界：

```text
gamma = P_gamma_max/P0  if 0 <= P_gamma_max < P0, otherwise 1
P_task = K_T*gamma*P0   if P0 >= 0, otherwise S_T*P0
```

P_task 是门控记账量；实际加权弹簧功率为 gamma*P0。两者均保留语义，不以 K_T=0 冒充实际弹簧力为零。
P_G=(1-gamma)*P0。令 D_r=dp^T*D_0*dp，P_active=gamma*rho*e_dr^T*K_0*dp+(1-alpha)*dq^T*tau_c：

```text
P_motion_at_beta_one = P_active - D_r
beta_requested = 1                         if P_motion_at_beta_one <= P_bar
                 (P_active-P_bar)/D_r      otherwise
beta = min(beta_requested, beta_max)
```

若需要额外阻尼但 D_r=0，没有有限 beta 能满足该约束：使用 beta_max 并将功率约束标为未满足。
饱和不会进一步修改有源力矩；后续周期重新计算，允许 beta 回落。诊断中的运动功率是硬件限幅前的计算值。

## 参数跳变和能量罐结算

同时改变 alpha、rho 时，不直接用两个终值系数乘差分，以免混淆有限跳变的交叉项。
冻结 q、dq、q_n、dq_n、p_des，按“先 alpha，后 rho”进行精确的参数储能分解：

```text
A_account = (T_r + rho_previous*U_r0) - (T_n + rho_previous*U_n0)
B        = (1-alpha)*U_n0 + alpha*U_r0
Delta_E_alpha = A_account * (alpha-alpha_previous)
Delta_E_rho   = B * (rho-rho_previous)
```

两者之和严格等于该冻结快照下 S_B 的参数变化量；连续极限对应 A*alpha_dot+B*rho_dot。
`storage_difference_a` 另存论文定义的生效 rho 下 S_r-S_n；不得与结算用 A_account 混用。
alpha_dot、rho_dot 为实际跳变量除以 h，仅作为离散速率，不代表已平滑。

```text
P_B       = (1-alpha)*(a-alpha*b)
P_D       = beta*((1-alpha)*dp_n^T*D_0*dp_n + alpha*dp^T*D_0*dp)
P_recovery = max(-P_B,0) + max(-Delta_E_alpha/h,0) + max(-Delta_E_rho/h,0)
P_charge  = S_T*sigma*P_D + P_recovery
P_draw    = max(P_B,0) + max(Delta_E_alpha/h,0) + max(Delta_E_rho/h,0)
E_raw     = E_k + h*(P_charge-P_draw)
E_next    = min(E_upper, max(0,E_raw))
```

因正负分量均结算，未截断时净功率等价于
`S_T*sigma*P_D - P_B - Delta_E_alpha/h - Delta_E_rho/h`。
三个 draw 字段仍为正部分；`tank_recovery_power` 是负部分的回收总和，
`tank_charge_power` 为回收功率和阻尼充能之和。在满罐时回收可抵消同周期支出，
净充入超过上界的部分通过上界截断；阻尼充能开关仍按周期初能量判断。
这里延续使用有符号 P_B，不等同于 PDF 式(21) 中带条件的 `(1-alpha)*omega`；
不能把本实现称为逐项复现该式。离散参数跳变使用精确有限能量差，而非终值 A 乘差分。
能量允许低于正下界；下一周期以该真实保存值触发最高优先级的下界分支。
保存 E_raw 和 E_next-E_raw，区分数值截断与物理充能，不用置零动作伪称补足了已支出的能量。

## 零空间与理论范围

使用现有控制器的方法：J_bar=M^-1*J_p^T*(J_p*M^-1*J_p^T+mu^2*I)^-1，
N_v=I-J_bar*J_p，N_tau=N_v^T，刚度项 N_tau*K_ns*(q_start-q)，阻尼矩阵 N_tau*D_ns*N_v。
两侧使用各自的模型和状态；诊断任务泄漏 J_p*M^-1*tau_ns（三维）。
实际侧总力矩为 tau_a+(1-alpha)*tau_c+tau_ns，名义侧受 -alpha*tau_c 反馈。
tau_a/tau_v 分别使用实际/名义 J_p 与 gamma*rho*K_0*e-beta*D_0*dp。

以下内容作为理论核对边界保留，不据此增加未经授权的能量罐项：

- 移动参考功率 dp_des^T*F_o 不从能量罐扣除，不能直接据现有推导宣称全程仅接触端口无源。
- 零空间功率不进入本能量罐；PDF 储能尚未包含对应姿态控制分析。
- 只使用三维接触力，外部力矩功率不在该端口模型内。
- 一步越界、置零及硬件力矩限幅不等同于严格连续无源性的证明。
- 未测扰动耗散性仍是 PDF 假设，不是由传感器或投影自动保证。

## 参数与诊断使用约定

YAML 和 GrindingEnergyFlowParameters / ControllerParameters 同名对应；矩阵由3项或7项对角向量读取。
当前 K_0/D_0、PID、零空间、轨迹和接口保护数值取自现有 bidirectional，仅作为起始模板。
以下六个实验数值尚未选定，YAML 用 `.nan`、C++ 用 quiet_NaN 明确表示未设置：
rho_min、maximum_real_energy、compensation_energy_budget、spring_power_limit、motion_power_limit、beta_max。
参数读取器与核心 configure 均拒绝未填写值，不默默代入实验上限。
要求 0<rho_min<=1，E_max>0，E_comp_bar>=0，两个功率上界>=0，beta_max>=1，
0<E_lower<E_upper，E_lower<=E_initial<=E_upper，0<=sigma<=1，所有增益/限值有限且符合其符号要求。

GrindingDiagnostics 的算法字段与 ControlDiagnostics 同名同维度，额外包含消息时间、状态、输入力旋量、
硬件力矩、目标终点与轨迹状态。各项功率单位W，能量单位J。
nominal_q/dq 与 p_n/dp_n 都是本周期积分前值；积分后状态单列 nominal_q_next/dq_next。
diagnostics_valid=false 时算法字段不能解释为本周期有效结果；wrench 是所选外力源的原始六维输入，external_force 为基坐标系力。
`external_wrench_source=topic` 保持原来的传感器话题输入；`franka_state` 则直接取 FrankaState 的
`O_F_ext_hat_K`（由 `tau_ext_hat_filtered` 和雅可比估计，基坐标系表达）。该模式不订阅测力话题，
算法仍只使用 XYZ 力，力矩只用于诊断显示；非有限估计会触发原有的无效外力保护。
reference_input_power、零空间功率、上下界穿越和限幅状态均用于观察，不改变已确认控制策略。

## 独立构建与自动化验证

以下在工作空间根目录执行。产物放在 /tmp，避免复用旧机器路径的缓存。
先构建现有轨迹 API 的独立库，再构建本包；正常完整工作空间也可以使用旧包默认构建路径。

```bash
source /opt/ros/noetic/setup.bash
cmake -S src/variable_stiffness_controllers -B /tmp/grinding_dependencies_build \
  -DVARIABLE_STIFFNESS_TRAJECTORY_ONLY=ON \
  -DCMAKE_PREFIX_PATH="/opt/ros/noetic;$PWD/ruckig_install" \
  -DPYTHON_EXECUTABLE=/usr/bin/python3 \
  -DCATKIN_DEVEL_PREFIX=/tmp/grinding_dependencies_devel \
  -DCMAKE_INSTALL_PREFIX=/tmp/grinding_dependencies_install \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCATKIN_ENABLE_TESTING=OFF
cmake --build /tmp/grinding_dependencies_build --parallel 2
cmake -S src/grinding_experiment -B /tmp/grinding_experiment_build \
  -DCMAKE_PREFIX_PATH="/tmp/grinding_dependencies_devel;/opt/ros/noetic;$PWD/ruckig_install" \
  -DPYTHON_EXECUTABLE=/usr/bin/python3 \
  -DCATKIN_DEVEL_PREFIX=/tmp/grinding_experiment_devel \
  -DCMAKE_INSTALL_PREFIX=/tmp/grinding_experiment_install \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCATKIN_ENABLE_TESTING=ON
cmake --build /tmp/grinding_experiment_build --parallel 2
source /tmp/grinding_experiment_devel/setup.bash
export ROS_PACKAGE_PATH="$PWD/src:$ROS_PACKAGE_PATH"
ROS_HOME=/tmp/grinding_ros_home ROS_LOG_DIR=/tmp/grinding_ros_logs ROS_IP=127.0.0.1 \
  cmake --build /tmp/grinding_experiment_build --target run_tests_grinding_experiment
catkin_test_results /tmp/grinding_experiment_build/test_results
```

ROS 测试需要枚举本机网卡和使用本地端口，受限沙箱中可能需要额外权限；不会连接机械臂。
测试使用独立 Master，集成测试仅启动线性假硬件、controller_manager、实际控制插件和 CSV 记录器。
Qt 工具测试使用 offscreen 平台，不打开桌面窗口。
本机 ROS 同时安装了旧版 Ruckig 头文件；构建显式优先使用项目中 0.19.6 的头文件，避免与轨迹库发生 ABI 混用。
测试结果和操作边界见 VALIDATION.md。

## 假硬件联调

此入口要求构建时 CATKIN_ENABLE_TESTING=ON，仅用于软件链路验证，无 Franka/HPS 连接：

```bash
roslaunch grinding_experiment grinding_simulation.launch
```

默认控制器仅加载、不启动；list_controllers 在不同版本中可能显示 initialized 或 stopped。另一个终端启动：

```bash
rosservice call /controller_manager/switch_controller \
  "start_controllers: ['grinding_energy_flow_control']
stop_controllers: []
strictness: 2
start_asap: false
timeout: 5.0"
rosrun grinding_experiment grinding_target_gui.py
```

GUI 点击“读取当前位置”，修改 XYZ 和“XYZ各轴速度上限 [m/s]”后发送；只显示三维任务，
不提供姿态目标。速度设置与位置目标在同一条 `GrindingTarget` 消息中发送，
每次发送或重发目标时生效；输入范围由当前 YAML 的 `trajectory_max_velocity` 限制。
直线插值按 YAML 的加速度和 jerk 上限规划，实际末端速度不受轨迹速度硬约束。
默认拒绝超过0.1m的单次目标；无新鲜有效诊断时禁用发送。
模拟外力可以通过下列假硬件私有参数设置，单位N；它同时作用于线性模型并生成传感器消息：

```bash
rosparam set /grinding_fake_hardware/external_force '[1.0, 0.0, 0.0]'
rosparam set /grinding_fake_hardware/external_force '[0.0, 0.0, 0.0]'
```

## Panda Gazebo 接触仿真

此入口启动 Franka Gazebo 的 Panda 七关节模型；其 `FrankaHWSim` 提供模型、状态和力矩接口，
`controller_manager` 加载的类型仍是 `grinding_experiment/GrindingEnergyFlowControl`。
不启动 HPS 网络传感器，也不安装 Gazebo 末端六维传感器。橙色椭圆工具沿
`panda_link8` 的 +Z 轴伸出，碰撞形状使用光滑球面近似。
法兰帧 `panda_link8` 和工具前端帧 `panda_EE` 的 X/Y/Z 轴完全对齐；
工具前端相对法兰只沿 +Z 平移 0.115m，不做旋转。
`config/grinding_gazebo.yaml` 将 `external_wrench_source` 设为 `franka_state`；
`FrankaHWSim` 根据估计外部关节力矩计算 `O_F_ext_hat_K`，控制器取其 XYZ 力直接输入三维控制律。
此力是模型估计值，不等同于末端独立传感器的接触力测量。
短时无接触实跑仍观察到约 0.4N 的自由空间估计残余及能量罐下降；
改用 Franka 估计并未自动完成零点标定，详细数据见 `VALIDATION.md`。
初始姿态下法兰 +Z 朝向地面，初始 TCP 约为 `(0.307,0,0.475)m`。

蓝色物块长宽高为 `0.40×0.40×0.20m`，默认中心 `(0.55,0,0.10)m`；底面在
Gazebo 地面 `z=0`，顶面在 `z=0.20m`，位于机械臂基座正前方（+X）。
工具质量/惯量和几何尺寸均为仿真示意值，后续可按真实工具替换。

```bash
source /opt/ros/noetic/setup.bash
source /path/to/your/catkin_ws/devel/setup.bash
roslaunch grinding_experiment grinding_gazebo.launch
```

如果按上一节的 `/tmp/grinding_experiment_devel` 独立构建方式运行，先 source 该目录的 `setup.bash`。

该入口默认打开 Gazebo GUI、目标窗口和增益窗口，但控制器只加载，需确认仿真站稳后手动启动：

```bash
rosservice call /controller_manager/switch_controller \
  "{start_controllers: [grinding_energy_flow_control], stop_controllers: [], strictness: 2, start_asap: false, timeout: 5.0}"
```

启动后用 `rosservice call /controller_manager/list_controllers` 确认
`grinding_energy_flow_control` 状态为 `running`；尚未执行启动命令时状态为 `stopped`。
ROS 自带 `spawner` 在退出时会对所有已加载控制器发送停止请求，因此控制器仍处于
`stopped` 时可能出现 `Could not stop controller ... since it is not running`，
这是退出清理提示，不代表 Gazebo 或控制算法运行失败。

同一个 ROS master 上只启动一套本仿真。退出旧仿真时在 `roslaunch` 所在终端按 Ctrl+C；
若误按 Ctrl+Z 暂停了 `roslaunch`，先在该终端执行 `fg`，再按 Ctrl+C，等待
`rosmaster`、`gzserver` 和 `gzclient` 退出后再重新启动。否则旧服务和同名
`/gazebo`、`/gazebo_gui` 节点会与新启动冲突，可能出现 `gazebo-1 exit code 255`。

GUI 中“读取当前位置”读取的是工具前端 TCP，再改动 XYZ 并发送；建议先从 5–10mm 小步验证，
观察物块与工具间距和诊断的力值。初始 TCP 高于物块顶面约 0.275m，接触顶面需要
分多次下移并适当向 +X 进入物块上方；GUI 默认每次目标位移上限为 0.1m。
“XYZ各轴速度上限”默认取当前 Gazebo YAML 的对应上限，可在发送目标前调低；
运动途中发送的新目标或速度会暂存，当前直线段完成且参考速度降为零后执行最新命令；中间命令会被覆盖。
Gazebo 默认另开“Grinding 在线控制增益”窗口，可逐组编辑
`tracking_velocity_gain`、`tracking_position_gain`、`tracking_integral_gain`（J1–J7）以及
`task_stiffness`、`task_damping`（X/Y/Z）。每组填写后单击该组“应用这一组”，
请求只提交这组数值及窗口底部的渐变时间；窗口下方显示控制器诊断回报的实际生效值。
默认按 `tracking_gain_ramp_duration` 从当前值渐变，修改 GUI 输入框本身不生效。
可以用 `start_gain_gui:=false` 不打开此窗口，或在仿真启动后单独运行
`rosrun grinding_experiment grinding_gain_gui.py`。
这五组的动态配置服务为
`/grinding_energy_flow_control/tracking_gains/set_parameters`；旧的 tracking 增益接口继续兼容。
在线改变 `K_0` 会改变储能函数，当前能量罐没有单独计入这一增益变化，
因此这种仿真调参不能直接作为时变刚度下的无源性验证。
物块中心可用 `block_x`、`block_y`、`block_z` launch 参数调整；保持底面落地时令 `block_z=0.10`。
如在无桌面的服务器上运行，传入 `headless:=true start_target_gui:=false`。

Gazebo 启动时还会打开 PlotJuggler，加载 `config/grinding_plotjuggler.xml`。
PlotJuggler 的 ROS Topic Subscriber 第一次启动会弹出话题选择窗口；
确认已选中 `/grinding_plot/metrics` 后点 OK，即可开始实时绘图。
若关闭自动打开，可传入 `start_plotjuggler:=false`，后续手动执行：

```bash
rosrun plotjuggler plotjuggler --nosplash \
  --layout "$(rospack find grinding_experiment)/config/grinding_plotjuggler.xml" \
  --plugin_folders "$(rospack find plotjuggler_ros)/../../lib/plotjuggler_ros"
```

### Ubuntu 20.04 / ROS Noetic 更新 PlotJuggler

当前 ROS apt 包是 PlotJuggler 3.9.1。官方 4.x Linux 二进制包要求更新的系统，
其插件体系也不兼容这里的 ROS1 订阅插件。保留 Noetic 实时话题订阅时，
可在独立 catkin 工作空间构建最后的 3.x 版本 3.17.2，搭配最后支持 ROS1 的
`plotjuggler_ros` 2.2.1；保留系统 apt 版本，便于回退。

```bash
sudo apt update
sudo apt install -y git cmake qtbase5-dev libqt5svg5-dev libqt5websockets5-dev \
  libqt5serialport5-dev libqt5opengl5-dev libqt5x11extras5-dev \
  libprotoc-dev libzmq3-dev liblz4-dev libzstd-dev python3-dev
mkdir -p ~/plotjuggler_noetic_ws/src
git clone --branch 3.17.2 --depth 1 https://github.com/PlotJuggler/PlotJuggler.git \
  ~/plotjuggler_noetic_ws/src/PlotJuggler
git clone --branch 2.2.1 --depth 1 https://github.com/PlotJuggler/plotjuggler-ros-plugins.git \
  ~/plotjuggler_noetic_ws/src/plotjuggler-ros-plugins
source /opt/ros/noetic/setup.bash
source /tmp/grinding_experiment_devel/setup.bash
cd ~/plotjuggler_noetic_ws
rosdep install --from-paths src --ignore-src --rosdistro noetic -r -y
catkin_make -DPYTHON_EXECUTABLE=/usr/bin/python3 -DCMAKE_BUILD_TYPE=Release -j2
```

上述 `/tmp/grinding_experiment_devel` 是本项目独立构建产物；如使用标准 catkin
工作空间，改为 source 其 `devel/setup.bash`。每次新开终端，按下面顺序 source，
这样 `rosrun` 和本包的 Gazebo launch 会直接选用 3.17.2 程序及 2.2.1 ROS 插件：

```bash
source /opt/ros/noetic/setup.bash
source /tmp/grinding_experiment_devel/setup.bash
source ~/plotjuggler_noetic_ws/devel/setup.bash
export ROS_PACKAGE_PATH=/home/sun/stephensun/src:$ROS_PACKAGE_PATH
rosversion plotjuggler          # 应为 3.17.2
rosversion plotjuggler_ros      # 应为 2.2.1
roslaunch grinding_experiment grinding_gazebo.launch
```

启动文件会根据 `plotjuggler_ros` 位于 apt 的 `share/` 还是 catkin 的 `src/`
自动选插件目录；需要覆盖时可传入 `plotjuggler_plugin_dir:=/你的插件目录`。
若单独打开新程序，可在同一个终端执行：

```bash
rosrun plotjuggler plotjuggler --nosplash \
  --layout "$(rospack find grinding_experiment)/config/grinding_plotjuggler.xml" \
  --plugin_folders "$HOME/plotjuggler_noetic_ws/devel/lib/plotjuggler_ros"
```

布局分为“F_ext 六维力”、“控制参数 α β ρ γ”、“末端位置 p_n p_r p_des”、
“能量”和“功率”五页。各变量只显示一次，位置每个坐标轴固定为蓝色 `p_des`、
橙色 `p_n`、绿色 `p_r`。

| 图例符号 | ROS 字段 | 含义及坐标系 |
|---|---|---|
| `F_ext,x/y/z [N]` | `force_x/y/z` | 控制器接收的三轴力；Gazebo 为 Franka 基坐标系估计值，实机话题输入为 `panda_EE` 坐标系 |
| `M_ext,x/y/z [N·m]` | `torque_x/y/z` | 同一输入的三轴力矩；当前三维任务不使用力矩 |
| `α`、`β`、`ρ`、`γ` | `alpha`、`beta`、`rho`、`gamma` | 控制律中的四个无量纲参数 |
| `P_motion [W]` | `motion_power` | 使用本周期实际 β 后的计算运动功率；β 的触发比较量 `motion_power_at_beta_one` 仍在原始诊断中 |
| `P_tank [W]` | `tank_power` | 能量罐净功率 `tank_charge_power - tank_draw_power`；正值充能，负值放能 |
| `P_弹簧力 [W]` | `spring_power` | 实际 γ 作用后的有符号弹簧功率 `gamma × task_power_unscaled` |
| `E_tank [J]` | `tank_energy` | 本周期更新后的能量罐能量 |
| `p_des,x/y/z [m]` | `p_des_x/y/z` | 当前直线轨迹参考位置，`panda_link0` 坐标系；不是 GUI 的最终目标 |
| `p_n,x/y/z [m]` | `p_n_x/y/z` | 名义模型本周期积分前的末端位置，`panda_link0` 坐标系 |
| `p_r,x/y/z [m]` | `p_r_x/y/z` | 真实机械臂末端位置，即原始诊断字段 `p`，`panda_link0` 坐标系 |

Gazebo 模式下 `F_ext` 就是传给控制律的基坐标系估计外力；实机话题模式下 PlotJuggler
显示的是旋转前传感器读数，控制律内部再转到基坐标系。图例别名由 PlotJuggler 布局提供，ROS 话题字段保持不变；
修改布局后重新打开 PlotJuggler 即可看到新名称，无须重启控制器。
非实时 `grinding_plot_monitor.py` 仅转发有效且外力新鲜的诊断，最多50Hz；
六维输入取控制器实际接收的 `wrench`；Gazebo 模式为基坐标轴，实机话题模式为 `panda_EE` 坐标轴，位置始终在 `panda_link0` 坐标轴。
发生超时或控制计算无效时，曲线停止接收新点，原始 `diagnostics` 仍保留状态和原因。

`panda_EE` 在 URDF 和 Franka 模型中均设在工具前端（距法兰沿工具 +Z 轴0.115m）；
轨迹目标、雅可比及控制力均对应此点。Gazebo 模式不再发布
`/grinding_gazebo/ft_raw` 或 `/ft_sensor/wrench`；六维估计和七维关节外力矩分别保存在
`diagnostics.wrench`、`diagnostics.estimated_external_joint_torque`。现有算法只使用三维力。
Gazebo 专用数值在
`config/grinding_gazebo.yaml`，仅供此模型联调，不能用于实机。

## PlotJuggler 使用完整诊断话题显示指定变量

离线查看抖动相关的 CSV 变量，可在桌面终端直接运行（不连接机器人或 ROS）：

```bash
python3 src/grinding_experiment/scripts/plot_grinding_oscillation.py
python3 src/grinding_experiment/scripts/plot_grinding_oscillation.py /绝对路径/实验.csv --joints 5 6 7 --start 0 --end 3
python3 src/grinding_experiment/scripts/plot_grinding_oscillation.py --groups torques tracking status --save-dir /tmp/grinding_plots
```

默认读取 `~/.ros/grinding_logs` 中最近修改的 `grinding_*.csv`，打开多个图形窗口；
横轴为相对 CSV 首条记录的秒数。传入 `--save-dir` 时保存 PNG，不打开窗口。
曲线使用完整采样点；`diagnostics_valid=false` 或 `status!=0` 时隐藏算法字段，
真实关节状态、下发力矩及输入 wrench 仍显示。可用 `--help` 查看可选分组。
脚本需要 Python 的 pandas、numpy 和 matplotlib。

控制器本来就在 `/grinding_energy_flow_control/diagnostics` 发布完整的
`GrindingDiagnostics.msg`。另开一个终端运行下面命令，会将**同一消息类型和所有原始字段**
按默认 50Hz 转发到 `/grinding_plot/full`，同时打开仅显示上述指定变量的 PlotJuggler 布局：

```bash
source /opt/ros/noetic/setup.bash
source /tmp/grinding_experiment_devel/setup.bash
roslaunch grinding_experiment grinding_plot_full.launch
```

实机或仿真控制器启动后均可运行此命令；使用其他 catkin 工作空间时，将第二条 `source`
改为对应 `devel/setup.bash`。PlotJuggler 首次弹出 ROS 话题选择框时，选择
`/grinding_plot/full`。该话题仍保留所有诊断字段；预设布局仅绘制 23 条指定数值曲线。
转发节点也保留无效周期，图中无效周期的算法数值不可当作有效控制结果。

两个预设布局由同一变量清单生成；如果以后修改监控字段，运行：

```bash
python3 src/grinding_experiment/scripts/generate_plotjuggler_layouts.py
```

可通过 `publish_rate:=100.0` 调高转发频率；
原始 1kHz 诊断仍可直接订阅 `/grinding_energy_flow_control/diagnostics` 做短时细节分析。
不需要 GUI 时使用 `start_plotjuggler:=false`，只发布 `/grinding_plot/full`。

## 实机启动接口与实验顺序

生产入口保留六项.nan；不提供实验值时控制器加载失败并指出具体参数。
可直接填写生产 YAML，也可用 limits_file 指向一个只覆盖所需值的 YAML：

```yaml
grinding_energy_flow_control:
  rho_min: .nan
  maximum_real_energy: .nan
  compensation_energy_budget: .nan
  spring_power_limit: .nan
  motion_power_limit: .nan
  beta_max: .nan
```

这里的.nan仍是待人工填写标记，不是可运行值。不要把 grinding_simulation.yaml 当作实机实验参数。
填写后，支持以下启动接口；第一种启动器会将首次 Ctrl+C 转换为安全返回请求：

```bash
rosrun grinding_experiment safe_ctrl_c_launcher.py \
  robot_ip:=172.16.0.2 limits_file:=/absolute/path/to/experiment_limits.yaml
# 普通 launch 入口；直接 Ctrl+C 不会先执行返回：
roslaunch grinding_experiment grinding_energy_flow_control.launch \
  robot_ip:=172.16.0.2 limits_file:=/absolute/path/to/experiment_limits.yaml
```

默认 start_controller=false，先加载，再按上节 switch_controller 命令激活。
传感器节点直接包含现有 hps_ft_sensor.launch，支持 start_ft_sensor、ft_sensor_config；
在线参数窗口和目标窗口分别由 start_tracking_gain_gui、start_target_gui 开启。
为单独验证零力输入，可设置 start_ft_sensor:=false，并另行发布带 panda_EE 帧的250Hz零力消息。
控制器默认仍要求20ms内的新鲜外力，不会因为停用传感器节点而自动关闭外力检查。

实机阶段按以下顺序进行并分别保存数据，当前均待执行：

1. HPS 数据链路：核对帧、发布频率、安装变换、零点及环境对机器人的力方向。
2. 保持：先零力输入，激活时保持当前末端位置；检查 status、力矩限幅、名义状态和能量罐。
3. 轨迹：通过 GUI 发送小位移 XYZ；比较 p/p_n/p_des、速度、续接连续性和计算/下发力矩。
4. 外力与接触：接入实际 HPS 后记录响应，同时观察 alpha/rho/gamma/beta、各功率项和能量约束标记。
5. 调节参数与退出：验证 PID 渐变、积分复位及安全返回。物理接触峰值力和稳定性须依据实际实验评价。

## 话题、服务、记录与退出

| 接口 | 内容 |
|---|---|
| /ft_sensor/wrench | 实机 `topic` 模式的 WrenchStamped 输入；Gazebo `franka_state` 模式不使用 |
| /grinding_energy_flow_control/target_pose | PoseStamped，panda_link0中的XYZ；忽略姿态 |
| /grinding_energy_flow_control/target_motion | GrindingTarget，panda_link0中的XYZ与各轴速度上限，GUI 使用 |
| /grinding_energy_flow_control/diagnostics | GrindingDiagnostics，计算/执行状态及功率能量 |
| /grinding_energy_flow_control/tracking_gains | 动态参数：七关节 PID、渐变时间、一次性积分清零 |
| /grinding_energy_flow_control/request_safe_stop | Trigger，请求返回启动时关节位置 |
| /grinding_energy_flow_control/safe_stop_status | Trigger，success表示返回轨迹完成且位置/速度已稳定 |

PID 在线范围与原 bidirectional 一致：速度/位置增益0..500，积分增益0..200，渐变0.01..10秒。
实际生效值从诊断 tracking_*_gain 查看，拒绝非有限命令。停止后重新激活会重建初始目标并重置算法状态。
旧目标不会在重新启动时重放；运动途中只保留最新目标，并在当前线段结束后从终点开始下一线段。停止控制器不会等待该目标。

记录器默认每次激活创建新CSV，数组列从1编号，周期丢失通过cycle间断识别，publish_drops只统计实时发布锁失败。
日志目录由log_directory指定，生产默认 ~/.ros/grinding_logs，假硬件默认 /tmp/grinding_simulation_logs。
记录器故障只停止记录节点，不执行机器人停止。PlotJuggler 可订阅诊断话题观察全部字段。
外力超时/错误帧/未来时间戳、模型或算法失效时保持上一期望力矩（仍进行绝对限幅），不自动进入返回。
正常控制和返回均应用幅值及每周期变化限制；若切换前力矩已超出配置幅值，两种限制可能不能同时满足，此时幅值优先。

退出启动器会调用 request_safe_stop，等待 safe_stop_status 后关闭 roslaunch；默认等待20秒，第二次Ctrl+C请求立即退出。
控制器未运行、请求失败或超时则关闭启动的进程组。返回控制不依赖 HPS 或 Ruckig；
没有运行退出启动器时，也可手动调用两个Trigger服务，保持控制器运行直至返回完成后再停止。

## 核心实现与验证范围

`configure()` 检查六个必填实验参数、对角非负增益、能量上下界及恢复比例；
`initialize()` 捕获两个模型的共同初值。`setTrackingGains()` 和 `resetTrackingIntegral()`
由 Main 在实时线程调用；核心本身不提供并发访问同步。
真实和名义质量矩阵必须有限、对称、正定；提供器失败或抛出标准异常时返回无效模型状态。
控制周期须有限并满足 `0<h<=0.1s`。失败周期输出为无效状态和零计算力矩，跨周期状态和上次有效诊断不变；
它不负责决定硬件实际下发什么力矩。失败的重新初始化会停止后续计算，直到再次初始化成功。

名义积分使用下式，避免大阻尼下显式积分数值发散（模型均取积分前状态）：

```text
(M_n+h*(beta*J_n^T*D_0*J_n+B_ns))*dq_n_next
  = M_n*dq_n + h*(J_n^T*(F_ext+gamma*rho*K_0*e_dn)
                  -alpha*tau_c-C_n*dq_n+tau_ns,K)
q_n_next = q_n+h*dq_n_next
```

其中核心模型的 `coriolis` 字段已经是 `C_n*dq_n` 向量，不再次乘速度。
诊断中的名义任务/零空间力矩及其功率仍使用积分前速度；隐式积分中阻尼使用下一步速度。
这些诊断表示连续反馈块的快照，不冒充隐式离散步实际耗散的精确能量积分。
有限 rho_E 保留在 `rho_energy_candidate` 中；实际 rho 限制在 [rho_min, 1]。
最低刚度与能量上限不可同时满足时，`real_energy_constraint_satisfied` 为 false；
该限幅并不保证系统的能量约束或被动性。

算法测试覆盖：alpha 分支和反馈分配；K_T 的零/负功率分支；候选 rho=1；原式 rho_E 和零分母；
有限参数跳变的精确储能分解、逐项正部；gamma 弹簧功率限制；beta 饱和/回落及任务阻尼无法耗散的零空间功率；
能量罐阻尼回充、上下界穿越和负值置零；七关节 PID、积分限幅和重置；三维投影的四维零空间；
耦合惯量下任务泄漏、奇异任务、大阻尼隐式积分；失败周期原子提交和数千周期线性闭环收敛。



#实机实验启动:
1. 启动力传感器
cd ~/stephensun
source devel_grinding_current/setup.bash

roslaunch hps_ft_sensor hps_ft_sensor.launch
2. 启动机械臂并加载控制器
cd ~/stephensun
source devel_grinding_current/setup.bash
rosrun grinding_experiment safe_ctrl_c_launcher.py \
  robot_ip:=172.16.0.2 \
  load_gripper:=false \
  start_ft_sensor:=false \
  start_controller:=false \
  record_diagnostics:=true

启动控制器
cd ~/stephensun
source devel_grinding_current/setup.bash

rosservice call /controller_manager/switch_controller \
"start_controllers: ['grinding_energy_flow_control']
stop_controllers: []
strictness: 2
start_asap: false
timeout: 5.0"

3. 启动plotjuggler
cd ~/stephensun
source devel_grinding_current/setup.bash

roslaunch grinding_experiment grinding_plot_full.launch
4. 启动目标位置设定的可视化界面
cd ~/stephensun
source devel_grinding_current/setup.bash

rosrun grinding_experiment grinding_target_gui.py


可视化脚本：
cd ~/stephensun
python3 src/grinding_experiment/scripts/plot_grinding_oscillation.py
