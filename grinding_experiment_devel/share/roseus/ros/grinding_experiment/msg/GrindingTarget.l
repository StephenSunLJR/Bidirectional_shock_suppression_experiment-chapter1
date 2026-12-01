;; Auto-generated. Do not edit!


(when (boundp 'grinding_experiment::GrindingTarget)
  (if (not (find-package "GRINDING_EXPERIMENT"))
    (make-package "GRINDING_EXPERIMENT"))
  (shadow 'GrindingTarget (find-package "GRINDING_EXPERIMENT")))
(unless (find-package "GRINDING_EXPERIMENT::GRINDINGTARGET")
  (make-package "GRINDING_EXPERIMENT::GRINDINGTARGET"))

(in-package "ROS")
;;//! \htmlinclude GrindingTarget.msg.html
(if (not (find-package "GEOMETRY_MSGS"))
  (ros::roseus-add-msgs "geometry_msgs"))
(if (not (find-package "STD_MSGS"))
  (ros::roseus-add-msgs "std_msgs"))


(defclass grinding_experiment::GrindingTarget
  :super ros::object
  :slots (_header _position _max_speed ))

(defmethod grinding_experiment::GrindingTarget
  (:init
   (&key
    ((:header __header) (instance std_msgs::Header :init))
    ((:position __position) (instance geometry_msgs::Point :init))
    ((:max_speed __max_speed) 0.0)
    )
   (send-super :init)
   (setq _header __header)
   (setq _position __position)
   (setq _max_speed (float __max_speed))
   self)
  (:header
   (&rest __header)
   (if (keywordp (car __header))
       (send* _header __header)
     (progn
       (if __header (setq _header (car __header)))
       _header)))
  (:position
   (&rest __position)
   (if (keywordp (car __position))
       (send* _position __position)
     (progn
       (if __position (setq _position (car __position)))
       _position)))
  (:max_speed
   (&optional __max_speed)
   (if __max_speed (setq _max_speed __max_speed)) _max_speed)
  (:serialization-length
   ()
   (+
    ;; std_msgs/Header _header
    (send _header :serialization-length)
    ;; geometry_msgs/Point _position
    (send _position :serialization-length)
    ;; float64 _max_speed
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; std_msgs/Header _header
       (send _header :serialize s)
     ;; geometry_msgs/Point _position
       (send _position :serialize s)
     ;; float64 _max_speed
       (sys::poke _max_speed (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; std_msgs/Header _header
     (send _header :deserialize buf ptr-) (incf ptr- (send _header :serialization-length))
   ;; geometry_msgs/Point _position
     (send _position :deserialize buf ptr-) (incf ptr- (send _position :serialization-length))
   ;; float64 _max_speed
     (setq _max_speed (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(setf (get grinding_experiment::GrindingTarget :md5sum-) "d3fa1750d764f5c15a1a39736b6aa756")
(setf (get grinding_experiment::GrindingTarget :datatype-) "grinding_experiment/GrindingTarget")
(setf (get grinding_experiment::GrindingTarget :definition-)
      "# One atomic XYZ goal and Cartesian per-axis speed cap for the target GUI.
std_msgs/Header header
geometry_msgs/Point position
float64 max_speed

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

================================================================================
MSG: geometry_msgs/Point
# This contains the position of a point in free space
float64 x
float64 y
float64 z

")



(provide :grinding_experiment/GrindingTarget "d3fa1750d764f5c15a1a39736b6aa756")


