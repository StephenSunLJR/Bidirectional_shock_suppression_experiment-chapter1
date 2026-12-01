// Auto-generated. Do not edit!

// (in-package grinding_experiment.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;
let std_msgs = _finder('std_msgs');

//-----------------------------------------------------------

class GrindingPlot {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.header = null;
      this.force_x = null;
      this.force_y = null;
      this.force_z = null;
      this.torque_x = null;
      this.torque_y = null;
      this.torque_z = null;
      this.alpha = null;
      this.beta = null;
      this.motion_power = null;
      this.tank_power = null;
      this.spring_power = null;
      this.rho = null;
      this.gamma = null;
      this.p_des_x = null;
      this.p_des_y = null;
      this.p_des_z = null;
      this.p_n_x = null;
      this.p_n_y = null;
      this.p_n_z = null;
      this.p_r_x = null;
      this.p_r_y = null;
      this.p_r_z = null;
      this.tank_energy = null;
      this.real_energy_at_rho_one = null;
      this.real_energy = null;
    }
    else {
      if (initObj.hasOwnProperty('header')) {
        this.header = initObj.header
      }
      else {
        this.header = new std_msgs.msg.Header();
      }
      if (initObj.hasOwnProperty('force_x')) {
        this.force_x = initObj.force_x
      }
      else {
        this.force_x = 0.0;
      }
      if (initObj.hasOwnProperty('force_y')) {
        this.force_y = initObj.force_y
      }
      else {
        this.force_y = 0.0;
      }
      if (initObj.hasOwnProperty('force_z')) {
        this.force_z = initObj.force_z
      }
      else {
        this.force_z = 0.0;
      }
      if (initObj.hasOwnProperty('torque_x')) {
        this.torque_x = initObj.torque_x
      }
      else {
        this.torque_x = 0.0;
      }
      if (initObj.hasOwnProperty('torque_y')) {
        this.torque_y = initObj.torque_y
      }
      else {
        this.torque_y = 0.0;
      }
      if (initObj.hasOwnProperty('torque_z')) {
        this.torque_z = initObj.torque_z
      }
      else {
        this.torque_z = 0.0;
      }
      if (initObj.hasOwnProperty('alpha')) {
        this.alpha = initObj.alpha
      }
      else {
        this.alpha = 0.0;
      }
      if (initObj.hasOwnProperty('beta')) {
        this.beta = initObj.beta
      }
      else {
        this.beta = 0.0;
      }
      if (initObj.hasOwnProperty('motion_power')) {
        this.motion_power = initObj.motion_power
      }
      else {
        this.motion_power = 0.0;
      }
      if (initObj.hasOwnProperty('tank_power')) {
        this.tank_power = initObj.tank_power
      }
      else {
        this.tank_power = 0.0;
      }
      if (initObj.hasOwnProperty('spring_power')) {
        this.spring_power = initObj.spring_power
      }
      else {
        this.spring_power = 0.0;
      }
      if (initObj.hasOwnProperty('rho')) {
        this.rho = initObj.rho
      }
      else {
        this.rho = 0.0;
      }
      if (initObj.hasOwnProperty('gamma')) {
        this.gamma = initObj.gamma
      }
      else {
        this.gamma = 0.0;
      }
      if (initObj.hasOwnProperty('p_des_x')) {
        this.p_des_x = initObj.p_des_x
      }
      else {
        this.p_des_x = 0.0;
      }
      if (initObj.hasOwnProperty('p_des_y')) {
        this.p_des_y = initObj.p_des_y
      }
      else {
        this.p_des_y = 0.0;
      }
      if (initObj.hasOwnProperty('p_des_z')) {
        this.p_des_z = initObj.p_des_z
      }
      else {
        this.p_des_z = 0.0;
      }
      if (initObj.hasOwnProperty('p_n_x')) {
        this.p_n_x = initObj.p_n_x
      }
      else {
        this.p_n_x = 0.0;
      }
      if (initObj.hasOwnProperty('p_n_y')) {
        this.p_n_y = initObj.p_n_y
      }
      else {
        this.p_n_y = 0.0;
      }
      if (initObj.hasOwnProperty('p_n_z')) {
        this.p_n_z = initObj.p_n_z
      }
      else {
        this.p_n_z = 0.0;
      }
      if (initObj.hasOwnProperty('p_r_x')) {
        this.p_r_x = initObj.p_r_x
      }
      else {
        this.p_r_x = 0.0;
      }
      if (initObj.hasOwnProperty('p_r_y')) {
        this.p_r_y = initObj.p_r_y
      }
      else {
        this.p_r_y = 0.0;
      }
      if (initObj.hasOwnProperty('p_r_z')) {
        this.p_r_z = initObj.p_r_z
      }
      else {
        this.p_r_z = 0.0;
      }
      if (initObj.hasOwnProperty('tank_energy')) {
        this.tank_energy = initObj.tank_energy
      }
      else {
        this.tank_energy = 0.0;
      }
      if (initObj.hasOwnProperty('real_energy_at_rho_one')) {
        this.real_energy_at_rho_one = initObj.real_energy_at_rho_one
      }
      else {
        this.real_energy_at_rho_one = 0.0;
      }
      if (initObj.hasOwnProperty('real_energy')) {
        this.real_energy = initObj.real_energy
      }
      else {
        this.real_energy = 0.0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type GrindingPlot
    // Serialize message field [header]
    bufferOffset = std_msgs.msg.Header.serialize(obj.header, buffer, bufferOffset);
    // Serialize message field [force_x]
    bufferOffset = _serializer.float64(obj.force_x, buffer, bufferOffset);
    // Serialize message field [force_y]
    bufferOffset = _serializer.float64(obj.force_y, buffer, bufferOffset);
    // Serialize message field [force_z]
    bufferOffset = _serializer.float64(obj.force_z, buffer, bufferOffset);
    // Serialize message field [torque_x]
    bufferOffset = _serializer.float64(obj.torque_x, buffer, bufferOffset);
    // Serialize message field [torque_y]
    bufferOffset = _serializer.float64(obj.torque_y, buffer, bufferOffset);
    // Serialize message field [torque_z]
    bufferOffset = _serializer.float64(obj.torque_z, buffer, bufferOffset);
    // Serialize message field [alpha]
    bufferOffset = _serializer.float64(obj.alpha, buffer, bufferOffset);
    // Serialize message field [beta]
    bufferOffset = _serializer.float64(obj.beta, buffer, bufferOffset);
    // Serialize message field [motion_power]
    bufferOffset = _serializer.float64(obj.motion_power, buffer, bufferOffset);
    // Serialize message field [tank_power]
    bufferOffset = _serializer.float64(obj.tank_power, buffer, bufferOffset);
    // Serialize message field [spring_power]
    bufferOffset = _serializer.float64(obj.spring_power, buffer, bufferOffset);
    // Serialize message field [rho]
    bufferOffset = _serializer.float64(obj.rho, buffer, bufferOffset);
    // Serialize message field [gamma]
    bufferOffset = _serializer.float64(obj.gamma, buffer, bufferOffset);
    // Serialize message field [p_des_x]
    bufferOffset = _serializer.float64(obj.p_des_x, buffer, bufferOffset);
    // Serialize message field [p_des_y]
    bufferOffset = _serializer.float64(obj.p_des_y, buffer, bufferOffset);
    // Serialize message field [p_des_z]
    bufferOffset = _serializer.float64(obj.p_des_z, buffer, bufferOffset);
    // Serialize message field [p_n_x]
    bufferOffset = _serializer.float64(obj.p_n_x, buffer, bufferOffset);
    // Serialize message field [p_n_y]
    bufferOffset = _serializer.float64(obj.p_n_y, buffer, bufferOffset);
    // Serialize message field [p_n_z]
    bufferOffset = _serializer.float64(obj.p_n_z, buffer, bufferOffset);
    // Serialize message field [p_r_x]
    bufferOffset = _serializer.float64(obj.p_r_x, buffer, bufferOffset);
    // Serialize message field [p_r_y]
    bufferOffset = _serializer.float64(obj.p_r_y, buffer, bufferOffset);
    // Serialize message field [p_r_z]
    bufferOffset = _serializer.float64(obj.p_r_z, buffer, bufferOffset);
    // Serialize message field [tank_energy]
    bufferOffset = _serializer.float64(obj.tank_energy, buffer, bufferOffset);
    // Serialize message field [real_energy_at_rho_one]
    bufferOffset = _serializer.float64(obj.real_energy_at_rho_one, buffer, bufferOffset);
    // Serialize message field [real_energy]
    bufferOffset = _serializer.float64(obj.real_energy, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type GrindingPlot
    let len;
    let data = new GrindingPlot(null);
    // Deserialize message field [header]
    data.header = std_msgs.msg.Header.deserialize(buffer, bufferOffset);
    // Deserialize message field [force_x]
    data.force_x = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [force_y]
    data.force_y = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [force_z]
    data.force_z = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [torque_x]
    data.torque_x = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [torque_y]
    data.torque_y = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [torque_z]
    data.torque_z = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [alpha]
    data.alpha = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [beta]
    data.beta = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [motion_power]
    data.motion_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_power]
    data.tank_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [spring_power]
    data.spring_power = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [rho]
    data.rho = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [gamma]
    data.gamma = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [p_des_x]
    data.p_des_x = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [p_des_y]
    data.p_des_y = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [p_des_z]
    data.p_des_z = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [p_n_x]
    data.p_n_x = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [p_n_y]
    data.p_n_y = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [p_n_z]
    data.p_n_z = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [p_r_x]
    data.p_r_x = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [p_r_y]
    data.p_r_y = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [p_r_z]
    data.p_r_z = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [tank_energy]
    data.tank_energy = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [real_energy_at_rho_one]
    data.real_energy_at_rho_one = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [real_energy]
    data.real_energy = _deserializer.float64(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += std_msgs.msg.Header.getMessageSize(object.header);
    return length + 200;
  }

  static datatype() {
    // Returns string type for a message object
    return 'grinding_experiment/GrindingPlot';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '6d83d402c9639de335242e99da698ccf';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    # PlotJuggler-friendly, decimated copy of valid controller diagnostics.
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
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new GrindingPlot(null);
    if (msg.header !== undefined) {
      resolved.header = std_msgs.msg.Header.Resolve(msg.header)
    }
    else {
      resolved.header = new std_msgs.msg.Header()
    }

    if (msg.force_x !== undefined) {
      resolved.force_x = msg.force_x;
    }
    else {
      resolved.force_x = 0.0
    }

    if (msg.force_y !== undefined) {
      resolved.force_y = msg.force_y;
    }
    else {
      resolved.force_y = 0.0
    }

    if (msg.force_z !== undefined) {
      resolved.force_z = msg.force_z;
    }
    else {
      resolved.force_z = 0.0
    }

    if (msg.torque_x !== undefined) {
      resolved.torque_x = msg.torque_x;
    }
    else {
      resolved.torque_x = 0.0
    }

    if (msg.torque_y !== undefined) {
      resolved.torque_y = msg.torque_y;
    }
    else {
      resolved.torque_y = 0.0
    }

    if (msg.torque_z !== undefined) {
      resolved.torque_z = msg.torque_z;
    }
    else {
      resolved.torque_z = 0.0
    }

    if (msg.alpha !== undefined) {
      resolved.alpha = msg.alpha;
    }
    else {
      resolved.alpha = 0.0
    }

    if (msg.beta !== undefined) {
      resolved.beta = msg.beta;
    }
    else {
      resolved.beta = 0.0
    }

    if (msg.motion_power !== undefined) {
      resolved.motion_power = msg.motion_power;
    }
    else {
      resolved.motion_power = 0.0
    }

    if (msg.tank_power !== undefined) {
      resolved.tank_power = msg.tank_power;
    }
    else {
      resolved.tank_power = 0.0
    }

    if (msg.spring_power !== undefined) {
      resolved.spring_power = msg.spring_power;
    }
    else {
      resolved.spring_power = 0.0
    }

    if (msg.rho !== undefined) {
      resolved.rho = msg.rho;
    }
    else {
      resolved.rho = 0.0
    }

    if (msg.gamma !== undefined) {
      resolved.gamma = msg.gamma;
    }
    else {
      resolved.gamma = 0.0
    }

    if (msg.p_des_x !== undefined) {
      resolved.p_des_x = msg.p_des_x;
    }
    else {
      resolved.p_des_x = 0.0
    }

    if (msg.p_des_y !== undefined) {
      resolved.p_des_y = msg.p_des_y;
    }
    else {
      resolved.p_des_y = 0.0
    }

    if (msg.p_des_z !== undefined) {
      resolved.p_des_z = msg.p_des_z;
    }
    else {
      resolved.p_des_z = 0.0
    }

    if (msg.p_n_x !== undefined) {
      resolved.p_n_x = msg.p_n_x;
    }
    else {
      resolved.p_n_x = 0.0
    }

    if (msg.p_n_y !== undefined) {
      resolved.p_n_y = msg.p_n_y;
    }
    else {
      resolved.p_n_y = 0.0
    }

    if (msg.p_n_z !== undefined) {
      resolved.p_n_z = msg.p_n_z;
    }
    else {
      resolved.p_n_z = 0.0
    }

    if (msg.p_r_x !== undefined) {
      resolved.p_r_x = msg.p_r_x;
    }
    else {
      resolved.p_r_x = 0.0
    }

    if (msg.p_r_y !== undefined) {
      resolved.p_r_y = msg.p_r_y;
    }
    else {
      resolved.p_r_y = 0.0
    }

    if (msg.p_r_z !== undefined) {
      resolved.p_r_z = msg.p_r_z;
    }
    else {
      resolved.p_r_z = 0.0
    }

    if (msg.tank_energy !== undefined) {
      resolved.tank_energy = msg.tank_energy;
    }
    else {
      resolved.tank_energy = 0.0
    }

    if (msg.real_energy_at_rho_one !== undefined) {
      resolved.real_energy_at_rho_one = msg.real_energy_at_rho_one;
    }
    else {
      resolved.real_energy_at_rho_one = 0.0
    }

    if (msg.real_energy !== undefined) {
      resolved.real_energy = msg.real_energy;
    }
    else {
      resolved.real_energy = 0.0
    }

    return resolved;
    }
};

module.exports = GrindingPlot;
