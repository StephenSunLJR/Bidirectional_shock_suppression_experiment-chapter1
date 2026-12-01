; Auto-generated. Do not edit!


(cl:in-package grinding_experiment-msg)


;//! \htmlinclude GrindingTarget.msg.html

(cl:defclass <GrindingTarget> (roslisp-msg-protocol:ros-message)
  ((header
    :reader header
    :initarg :header
    :type std_msgs-msg:Header
    :initform (cl:make-instance 'std_msgs-msg:Header))
   (position
    :reader position
    :initarg :position
    :type geometry_msgs-msg:Point
    :initform (cl:make-instance 'geometry_msgs-msg:Point))
   (max_speed
    :reader max_speed
    :initarg :max_speed
    :type cl:float
    :initform 0.0))
)

(cl:defclass GrindingTarget (<GrindingTarget>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <GrindingTarget>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'GrindingTarget)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name grinding_experiment-msg:<GrindingTarget> is deprecated: use grinding_experiment-msg:GrindingTarget instead.")))

(cl:ensure-generic-function 'header-val :lambda-list '(m))
(cl:defmethod header-val ((m <GrindingTarget>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader grinding_experiment-msg:header-val is deprecated.  Use grinding_experiment-msg:header instead.")
  (header m))

(cl:ensure-generic-function 'position-val :lambda-list '(m))
(cl:defmethod position-val ((m <GrindingTarget>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader grinding_experiment-msg:position-val is deprecated.  Use grinding_experiment-msg:position instead.")
  (position m))

(cl:ensure-generic-function 'max_speed-val :lambda-list '(m))
(cl:defmethod max_speed-val ((m <GrindingTarget>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader grinding_experiment-msg:max_speed-val is deprecated.  Use grinding_experiment-msg:max_speed instead.")
  (max_speed m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <GrindingTarget>) ostream)
  "Serializes a message object of type '<GrindingTarget>"
  (roslisp-msg-protocol:serialize (cl:slot-value msg 'header) ostream)
  (roslisp-msg-protocol:serialize (cl:slot-value msg 'position) ostream)
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'max_speed))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <GrindingTarget>) istream)
  "Deserializes a message object of type '<GrindingTarget>"
  (roslisp-msg-protocol:deserialize (cl:slot-value msg 'header) istream)
  (roslisp-msg-protocol:deserialize (cl:slot-value msg 'position) istream)
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'max_speed) (roslisp-utils:decode-double-float-bits bits)))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<GrindingTarget>)))
  "Returns string type for a message object of type '<GrindingTarget>"
  "grinding_experiment/GrindingTarget")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'GrindingTarget)))
  "Returns string type for a message object of type 'GrindingTarget"
  "grinding_experiment/GrindingTarget")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<GrindingTarget>)))
  "Returns md5sum for a message object of type '<GrindingTarget>"
  "d3fa1750d764f5c15a1a39736b6aa756")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'GrindingTarget)))
  "Returns md5sum for a message object of type 'GrindingTarget"
  "d3fa1750d764f5c15a1a39736b6aa756")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<GrindingTarget>)))
  "Returns full string definition for message of type '<GrindingTarget>"
  (cl:format cl:nil "# One atomic XYZ goal and Cartesian per-axis speed cap for the target GUI.~%std_msgs/Header header~%geometry_msgs/Point position~%float64 max_speed~%~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: geometry_msgs/Point~%# This contains the position of a point in free space~%float64 x~%float64 y~%float64 z~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'GrindingTarget)))
  "Returns full string definition for message of type 'GrindingTarget"
  (cl:format cl:nil "# One atomic XYZ goal and Cartesian per-axis speed cap for the target GUI.~%std_msgs/Header header~%geometry_msgs/Point position~%float64 max_speed~%~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: geometry_msgs/Point~%# This contains the position of a point in free space~%float64 x~%float64 y~%float64 z~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <GrindingTarget>))
  (cl:+ 0
     (roslisp-msg-protocol:serialization-length (cl:slot-value msg 'header))
     (roslisp-msg-protocol:serialization-length (cl:slot-value msg 'position))
     8
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <GrindingTarget>))
  "Converts a ROS message object to a list"
  (cl:list 'GrindingTarget
    (cl:cons ':header (header msg))
    (cl:cons ':position (position msg))
    (cl:cons ':max_speed (max_speed msg))
))
