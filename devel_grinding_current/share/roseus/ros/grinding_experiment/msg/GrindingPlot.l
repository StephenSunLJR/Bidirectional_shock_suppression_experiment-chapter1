;; Auto-generated. Do not edit!


(when (boundp 'grinding_experiment::GrindingPlot)
  (if (not (find-package "GRINDING_EXPERIMENT"))
    (make-package "GRINDING_EXPERIMENT"))
  (shadow 'GrindingPlot (find-package "GRINDING_EXPERIMENT")))
(unless (find-package "GRINDING_EXPERIMENT::GRINDINGPLOT")
  (make-package "GRINDING_EXPERIMENT::GRINDINGPLOT"))

(in-package "ROS")
;;//! \htmlinclude GrindingPlot.msg.html
(if (not (find-package "STD_MSGS"))
  (ros::roseus-add-msgs "std_msgs"))


(defclass grinding_experiment::GrindingPlot
  :super ros::object
  :slots (_header _force_x _force_y _force_z _torque_x _torque_y _torque_z _alpha _beta _motion_power _tank_power _spring_power _rho _gamma _p_des_x _p_des_y _p_des_z _p_n_x _p_n_y _p_n_z _p_r_x _p_r_y _p_r_z _tank_energy _real_energy_at_rho_one _real_energy ))

(defmethod grinding_experiment::GrindingPlot
  (:init
   (&key
    ((:header __header) (instance std_msgs::Header :init))
    ((:force_x __force_x) 0.0)
    ((:force_y __force_y) 0.0)
    ((:force_z __force_z) 0.0)
    ((:torque_x __torque_x) 0.0)
    ((:torque_y __torque_y) 0.0)
    ((:torque_z __torque_z) 0.0)
    ((:alpha __alpha) 0.0)
    ((:beta __beta) 0.0)
    ((:motion_power __motion_power) 0.0)
    ((:tank_power __tank_power) 0.0)
    ((:spring_power __spring_power) 0.0)
    ((:rho __rho) 0.0)
    ((:gamma __gamma) 0.0)
    ((:p_des_x __p_des_x) 0.0)
    ((:p_des_y __p_des_y) 0.0)
    ((:p_des_z __p_des_z) 0.0)
    ((:p_n_x __p_n_x) 0.0)
    ((:p_n_y __p_n_y) 0.0)
    ((:p_n_z __p_n_z) 0.0)
    ((:p_r_x __p_r_x) 0.0)
    ((:p_r_y __p_r_y) 0.0)
    ((:p_r_z __p_r_z) 0.0)
    ((:tank_energy __tank_energy) 0.0)
    ((:real_energy_at_rho_one __real_energy_at_rho_one) 0.0)
    ((:real_energy __real_energy) 0.0)
    )
   (send-super :init)
   (setq _header __header)
   (setq _force_x (float __force_x))
   (setq _force_y (float __force_y))
   (setq _force_z (float __force_z))
   (setq _torque_x (float __torque_x))
   (setq _torque_y (float __torque_y))
   (setq _torque_z (float __torque_z))
   (setq _alpha (float __alpha))
   (setq _beta (float __beta))
   (setq _motion_power (float __motion_power))
   (setq _tank_power (float __tank_power))
   (setq _spring_power (float __spring_power))
   (setq _rho (float __rho))
   (setq _gamma (float __gamma))
   (setq _p_des_x (float __p_des_x))
   (setq _p_des_y (float __p_des_y))
   (setq _p_des_z (float __p_des_z))
   (setq _p_n_x (float __p_n_x))
   (setq _p_n_y (float __p_n_y))
   (setq _p_n_z (float __p_n_z))
   (setq _p_r_x (float __p_r_x))
   (setq _p_r_y (float __p_r_y))
   (setq _p_r_z (float __p_r_z))
   (setq _tank_energy (float __tank_energy))
   (setq _real_energy_at_rho_one (float __real_energy_at_rho_one))
   (setq _real_energy (float __real_energy))
   self)
  (:header
   (&rest __header)
   (if (keywordp (car __header))
       (send* _header __header)
     (progn
       (if __header (setq _header (car __header)))
       _header)))
  (:force_x
   (&optional __force_x)
   (if __force_x (setq _force_x __force_x)) _force_x)
  (:force_y
   (&optional __force_y)
   (if __force_y (setq _force_y __force_y)) _force_y)
  (:force_z
   (&optional __force_z)
   (if __force_z (setq _force_z __force_z)) _force_z)
  (:torque_x
   (&optional __torque_x)
   (if __torque_x (setq _torque_x __torque_x)) _torque_x)
  (:torque_y
   (&optional __torque_y)
   (if __torque_y (setq _torque_y __torque_y)) _torque_y)
  (:torque_z
   (&optional __torque_z)
   (if __torque_z (setq _torque_z __torque_z)) _torque_z)
  (:alpha
   (&optional __alpha)
   (if __alpha (setq _alpha __alpha)) _alpha)
  (:beta
   (&optional __beta)
   (if __beta (setq _beta __beta)) _beta)
  (:motion_power
   (&optional __motion_power)
   (if __motion_power (setq _motion_power __motion_power)) _motion_power)
  (:tank_power
   (&optional __tank_power)
   (if __tank_power (setq _tank_power __tank_power)) _tank_power)
  (:spring_power
   (&optional __spring_power)
   (if __spring_power (setq _spring_power __spring_power)) _spring_power)
  (:rho
   (&optional __rho)
   (if __rho (setq _rho __rho)) _rho)
  (:gamma
   (&optional __gamma)
   (if __gamma (setq _gamma __gamma)) _gamma)
  (:p_des_x
   (&optional __p_des_x)
   (if __p_des_x (setq _p_des_x __p_des_x)) _p_des_x)
  (:p_des_y
   (&optional __p_des_y)
   (if __p_des_y (setq _p_des_y __p_des_y)) _p_des_y)
  (:p_des_z
   (&optional __p_des_z)
   (if __p_des_z (setq _p_des_z __p_des_z)) _p_des_z)
  (:p_n_x
   (&optional __p_n_x)
   (if __p_n_x (setq _p_n_x __p_n_x)) _p_n_x)
  (:p_n_y
   (&optional __p_n_y)
   (if __p_n_y (setq _p_n_y __p_n_y)) _p_n_y)
  (:p_n_z
   (&optional __p_n_z)
   (if __p_n_z (setq _p_n_z __p_n_z)) _p_n_z)
  (:p_r_x
   (&optional __p_r_x)
   (if __p_r_x (setq _p_r_x __p_r_x)) _p_r_x)
  (:p_r_y
   (&optional __p_r_y)
   (if __p_r_y (setq _p_r_y __p_r_y)) _p_r_y)
  (:p_r_z
   (&optional __p_r_z)
   (if __p_r_z (setq _p_r_z __p_r_z)) _p_r_z)
  (:tank_energy
   (&optional __tank_energy)
   (if __tank_energy (setq _tank_energy __tank_energy)) _tank_energy)
  (:real_energy_at_rho_one
   (&optional __real_energy_at_rho_one)
   (if __real_energy_at_rho_one (setq _real_energy_at_rho_one __real_energy_at_rho_one)) _real_energy_at_rho_one)
  (:real_energy
   (&optional __real_energy)
   (if __real_energy (setq _real_energy __real_energy)) _real_energy)
  (:serialization-length
   ()
   (+
    ;; std_msgs/Header _header
    (send _header :serialization-length)
    ;; float64 _force_x
    8
    ;; float64 _force_y
    8
    ;; float64 _force_z
    8
    ;; float64 _torque_x
    8
    ;; float64 _torque_y
    8
    ;; float64 _torque_z
    8
    ;; float64 _alpha
    8
    ;; float64 _beta
    8
    ;; float64 _motion_power
    8
    ;; float64 _tank_power
    8
    ;; float64 _spring_power
    8
    ;; float64 _rho
    8
    ;; float64 _gamma
    8
    ;; float64 _p_des_x
    8
    ;; float64 _p_des_y
    8
    ;; float64 _p_des_z
    8
    ;; float64 _p_n_x
    8
    ;; float64 _p_n_y
    8
    ;; float64 _p_n_z
    8
    ;; float64 _p_r_x
    8
    ;; float64 _p_r_y
    8
    ;; float64 _p_r_z
    8
    ;; float64 _tank_energy
    8
    ;; float64 _real_energy_at_rho_one
    8
    ;; float64 _real_energy
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; std_msgs/Header _header
       (send _header :serialize s)
     ;; float64 _force_x
       (sys::poke _force_x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _force_y
       (sys::poke _force_y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _force_z
       (sys::poke _force_z (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _torque_x
       (sys::poke _torque_x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _torque_y
       (sys::poke _torque_y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _torque_z
       (sys::poke _torque_z (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _alpha
       (sys::poke _alpha (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _beta
       (sys::poke _beta (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _motion_power
       (sys::poke _motion_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_power
       (sys::poke _tank_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _spring_power
       (sys::poke _spring_power (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _rho
       (sys::poke _rho (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _gamma
       (sys::poke _gamma (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _p_des_x
       (sys::poke _p_des_x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _p_des_y
       (sys::poke _p_des_y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _p_des_z
       (sys::poke _p_des_z (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _p_n_x
       (sys::poke _p_n_x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _p_n_y
       (sys::poke _p_n_y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _p_n_z
       (sys::poke _p_n_z (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _p_r_x
       (sys::poke _p_r_x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _p_r_y
       (sys::poke _p_r_y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _p_r_z
       (sys::poke _p_r_z (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _tank_energy
       (sys::poke _tank_energy (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _real_energy_at_rho_one
       (sys::poke _real_energy_at_rho_one (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _real_energy
       (sys::poke _real_energy (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; std_msgs/Header _header
     (send _header :deserialize buf ptr-) (incf ptr- (send _header :serialization-length))
   ;; float64 _force_x
     (setq _force_x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _force_y
     (setq _force_y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _force_z
     (setq _force_z (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _torque_x
     (setq _torque_x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _torque_y
     (setq _torque_y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _torque_z
     (setq _torque_z (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _alpha
     (setq _alpha (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _beta
     (setq _beta (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _motion_power
     (setq _motion_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_power
     (setq _tank_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _spring_power
     (setq _spring_power (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _rho
     (setq _rho (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _gamma
     (setq _gamma (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _p_des_x
     (setq _p_des_x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _p_des_y
     (setq _p_des_y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _p_des_z
     (setq _p_des_z (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _p_n_x
     (setq _p_n_x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _p_n_y
     (setq _p_n_y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _p_n_z
     (setq _p_n_z (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _p_r_x
     (setq _p_r_x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _p_r_y
     (setq _p_r_y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _p_r_z
     (setq _p_r_z (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _tank_energy
     (setq _tank_energy (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _real_energy_at_rho_one
     (setq _real_energy_at_rho_one (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _real_energy
     (setq _real_energy (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(setf (get grinding_experiment::GrindingPlot :md5sum-) "6d83d402c9639de335242e99da698ccf")
(setf (get grinding_experiment::GrindingPlot :datatype-) "grinding_experiment/GrindingPlot")
(setf (get grinding_experiment::GrindingPlot :definition-)
      "# PlotJuggler-friendly, decimated copy of valid controller diagnostics.
# Positions use panda_link0 axes, m. Wrench coordinates follow the configured
# input source: HPS in panda_EE, Franka estimate in panda_link0.
std_msgs/Header header
float64 force_x
float64 force_y
float64 force_z
float64 torque_x
float64 torque_y
float64 torque_z
float64 alpha
float64 beta
float64 motion_power
float64 tank_power
float64 spring_power
float64 rho
float64 gamma
float64 p_des_x
float64 p_des_y
float64 p_des_z
float64 p_n_x
float64 p_n_y
float64 p_n_z
float64 p_r_x
float64 p_r_y
float64 p_r_z
float64 tank_energy
float64 real_energy_at_rho_one
float64 real_energy

================================================================================
MSG: std_msgs/Header
# Standard metadata for higher-level stamped data types.
# This is generally used to communicate timestamped data 
# in a particular coordinate frame.
# 
# sequence ID: consecutively increasing ID 
uint32 seq
#Two-integer timestamp that is expressed as:
# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')
# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')
# time-handling sugar is provided by the client library
time stamp
#Frame this data is associated with
string frame_id

")



(provide :grinding_experiment/GrindingPlot "6d83d402c9639de335242e99da698ccf")


