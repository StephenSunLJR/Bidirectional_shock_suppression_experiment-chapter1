#!/usr/bin/env python3
"""Collect stationary EE-frame wrench samples and fit a static payload model.

This tool does not command the robot or apply any compensation.
"""
import argparse
import csv
import json
import math
import os
import sys
import threading
import time

import numpy as np

GRAVITY = 9.80665
FIELDS = (['pose_id', 'stamp', 'sample_count', 'max_joint_speed'] +
          ['r%d%d' % (i, j) for i in range(3) for j in range(3)] +
          ['fx', 'fy', 'fz', 'tx', 'ty', 'tz'] +
          ['std_fx', 'std_fy', 'std_fz', 'std_tx', 'std_ty', 'std_tz'])


def rotation(value):
    t = np.asarray(value, dtype=float).reshape(4, 4, order='F')
    r = t[:3, :3]
    if (not np.all(np.isfinite(t)) or not np.allclose(t[3], [0, 0, 0, 1], atol=1e-5)
            or not np.allclose(r.T @ r, np.eye(3), atol=1e-4) or np.linalg.det(r) < 0.999):
        raise ValueError('invalid Franka O_T_EE transform')
    return r


def skew(v):
    x, y, z = v
    return np.array([[0, -z, y], [z, 0, -x], [-y, x, 0]], dtype=float)


def fit_samples(rotations, wrench, max_condition=50.0):
    """Fit signed gravity coefficient and first moment; wrench is EE at EE origin."""
    rotations = np.asarray(rotations, dtype=float)
    wrench = np.asarray(wrench, dtype=float)
    n = len(rotations)
    if n < 6 or rotations.shape != (n, 3, 3) or wrench.shape != (n, 6):
        raise ValueError('at least six complete, distinct poses are required')
    if not np.isfinite(rotations).all() or not np.isfinite(wrench).all():
        raise ValueError('non-finite input')
    for r in rotations:
        if not np.allclose(r.T @ r, np.eye(3), atol=1e-4) or np.linalg.det(r) < 0.999:
            raise ValueError('invalid rotation in CSV')
    g = np.einsum('nji,j->ni', rotations, [0.0, 0.0, -GRAVITY])
    sv = np.linalg.svd(g - g.mean(axis=0), compute_uv=False)
    if sv[-1] <= 1e-8:
        raise ValueError('姿态覆盖不足：重力方向的三维变化不充分')
    condition = float(sv[0] / sv[-1])
    if condition > max_condition:
        raise ValueError('姿态覆盖不充分：重力方向条件数 %.1f > %.1f' % (condition, max_condition))
    af = np.zeros((3*n, 4)); at = np.zeros((3*n, 6))
    for i, gi in enumerate(g):
        af[3*i:3*i+3, 0] = gi
        af[3*i:3*i+3, 1:] = np.eye(3)
        at[3*i:3*i+3, :3] = -skew(gi)
        at[3*i:3*i+3, 3:] = np.eye(3)
    fsol, _, fr, _ = np.linalg.lstsq(af, wrench[:, :3].reshape(-1), rcond=None)
    tsol, _, tr, _ = np.linalg.lstsq(at, wrench[:, 3:].reshape(-1), rcond=None)
    if fr != 4 or tr != 6 or abs(fsol[0]) < 1e-6:
        raise ValueError('辨识矩阵退化或质量接近零，无法可靠计算重心')
    mass_signed = float(fsol[0])
    predicted = np.column_stack(((af @ fsol).reshape(n, 3), (at @ tsol).reshape(n, 3)))
    residual = wrench - predicted
    return {'mass_kg': abs(mass_signed), 'gravity_response_sign': int(np.sign(mass_signed)),
            'com_ee_m': (tsol[:3] / mass_signed).tolist(),
            'effective_force_bias_ee_N': fsol[1:].tolist(),
            'effective_torque_bias_ee_Nm': tsol[3:].tolist(),
            'gravity_direction_condition': condition,
            'gravity_direction_singular_values': sv.tolist(),
            'force_rmse_N': np.sqrt(np.mean(residual[:, :3]**2, axis=0)).tolist(),
            'torque_rmse_Nm': np.sqrt(np.mean(residual[:, 3:]**2, axis=0)).tolist(),
            'force_max_residual_N': float(np.max(np.linalg.norm(residual[:, :3], axis=1))),
            'torque_max_residual_Nm': float(np.max(np.linalg.norm(residual[:, 3:], axis=1))),
            'samples': n}, predicted


def load_csv(path):
    with open(path, newline='') as fh:
        reader = csv.DictReader(fh)
        if not set(FIELDS).issubset(reader.fieldnames or []):
            raise ValueError('CSV 字段不完整，请使用本工具采集')
        rows = list(reader)
    r = np.array([[float(row['r%d%d' % (i,j)]) for i in range(3) for j in range(3)] for row in rows]).reshape(-1,3,3)
    w = np.array([[float(row[k]) for k in ('fx','fy','fz','tx','ty','tz')] for row in rows])
    return r, w


def fit_command(args):
    r, w = load_csv(args.csv)
    result, _ = fit_samples(r, w, args.max_condition)
    loo_force, loo_torque = [], []
    for i in range(len(r)):
        mask = np.arange(len(r)) != i
        try:
            one, _ = fit_samples(r[mask], w[mask], args.max_condition)
        except ValueError:
            raise ValueError('留一验证失败：去掉一个姿态后姿态覆盖不足，请增加采样姿态')
        g = r[i].T @ np.array([0., 0., -GRAVITY])
        m = one['gravity_response_sign'] * one['mass_kg']
        pred_f = np.array(one['effective_force_bias_ee_N']) + m*g
        pred_t = np.array(one['effective_torque_bias_ee_Nm']) + np.cross(m*np.array(one['com_ee_m']), g)
        loo_force.append(np.linalg.norm(w[i,:3] - pred_f))
        loo_torque.append(np.linalg.norm(w[i,3:] - pred_t))
    result['leave_one_out_force_max_N'] = float(max(loo_force))
    result['leave_one_out_torque_max_Nm'] = float(max(loo_torque))
    result['quality_pass'] = bool(max(loo_force) <= args.max_force_error and max(loo_torque) <= args.max_torque_error)
    if (args.ee_to_sensor_translation is None) != (args.ee_to_sensor_rpy is None):
        raise ValueError('必须同时提供传感器平移和 RPY，才能换算到传感器坐标系')
    if args.ee_to_sensor_translation is not None:
        roll, pitch, yaw = args.ee_to_sensor_rpy
        cr,sr = math.cos(roll),math.sin(roll); cp,sp = math.cos(pitch),math.sin(pitch); cy,sy = math.cos(yaw),math.sin(yaw)
        rx=np.array([[1,0,0],[0,cr,-sr],[0,sr,cr]])
        ry=np.array([[cp,0,sp],[0,1,0],[-sp,0,cp]])
        rz=np.array([[cy,-sy,0],[sy,cy,0],[0,0,1]])
        r_es=rz @ ry @ rx
        result['com_sensor_m'] = (r_es.T @ (np.array(result['com_ee_m']) - np.array(args.ee_to_sensor_translation))).tolist()
        result['com_sensor_note'] = 'sensor-frame COM depends on supplied and physically verified EE-to-sensor transform'
    result['measurement_frame'] = 'panda_EE; torque about EE origin' 
    result['bias_note'] = 'effective offset after existing SDK zero, bias, scaling and filtering; not raw electronics bias'
    result['warning'] = 'static identification only; no compensation is applied; validate axes, gravity sign and held-out poses before use'
    print(json.dumps(result, indent=2, ensure_ascii=False))
    if args.output:
        with open(os.path.expanduser(args.output), 'x') as fh:
            json.dump(result, fh, indent=2, ensure_ascii=False); fh.write('\n')
    if not result['quality_pass']:
        print('留一验证误差超限：结果仅供排查，不应投入补偿。', file=sys.stderr)
        return 2
    return 0


def collect_command(args):
    import rospy
    from geometry_msgs.msg import WrenchStamped
    from franka_msgs.msg import FrankaState
    rospy.init_node('hps_gravity_identification', anonymous=True)
    lock = threading.Lock(); shared = {'state': None, 'samples': [], 'active': False, 'last_stamp': None}
    def state_cb(msg):
        with lock: shared['state'] = msg
    def wrench_cb(msg):
        with lock:
            state = shared['state']
            if not shared['active'] or state is None or msg.header.frame_id != args.frame: return
            ts = msg.header.stamp.to_sec(); st = state.header.stamp.to_sec()
            if not ts or not st or abs(ts-st) > args.max_sync or shared['last_stamp'] == ts: return
            try:
                r = rotation(state.O_T_EE)
                dq = np.asarray(state.dq, dtype=float)
                wt = msg.wrench
                w = np.array([wt.force.x,wt.force.y,wt.force.z,wt.torque.x,wt.torque.y,wt.torque.z])
                if not np.isfinite(w).all() or not np.isfinite(dq).all(): return
                shared['samples'].append((ts,r,w,float(np.max(np.abs(dq)))))
                shared['last_stamp'] = ts
            except (ValueError, TypeError): return
    rospy.Subscriber(args.state_topic, FrankaState, state_cb, queue_size=1, tcp_nodelay=True)
    rospy.Subscriber(args.wrench_topic, WrenchStamped, wrench_cb, queue_size=10, tcp_nodelay=True)
    path = os.path.expanduser(args.csv)
    with open(path, 'x', newline='') as fh:
        writer = csv.DictWriter(fh, fieldnames=FIELDS); writer.writeheader(); fh.flush()
        print('只采集数据，不控制机器人。保持工具装配不变且无接触；采集期间不要重启或清零传感器。')
        print('手动将机器人移到一个姿态并静止，在此按 Enter 采集，输入 q 结束。')
        print('姿态与力话题:', args.state_topic, args.wrench_topic, '期望力话题坐标系:', args.frame)
        pose = 0
        while not rospy.is_shutdown():
            try: cmd = input('姿态 %d > ' % (pose+1)).strip().lower()
            except EOFError: break
            if cmd in ('q', 'quit'): break
            with lock: shared.update(samples=[], active=True, last_stamp=None)
            deadline = time.monotonic() + args.duration
            while time.monotonic() < deadline and not rospy.is_shutdown(): time.sleep(.02)
            with lock: shared['active'] = False; samples = list(shared['samples'])
            if len(samples) < max(20, int(args.duration*30)):
                print('拒绝：同步样本不足（%d），请检查话题、frame_id 和时间戳。' % len(samples)); continue
            ts, rr, ww, speeds = zip(*samples); rr=np.asarray(rr); ww=np.asarray(ww)
            max_speed=max(speeds)
            rel = np.einsum('ij,njk->nik', rr[0].T, rr)
            angles = np.arccos(np.clip((np.trace(rel,axis1=1,axis2=2)-1)/2,-1,1))
            if max_speed > args.max_joint_speed or np.max(angles) > args.max_rotation:
                print('拒绝：采样期间机器人未静止（最大关节速度 %.4f rad/s，姿态变化 %.4f rad）。' % (max_speed, max(angles))); continue
            u, _, vh = np.linalg.svd(np.mean(rr,axis=0)); avg=u@np.diag([1,1,np.linalg.det(u@vh)])@vh
            mean=np.mean(ww,axis=0); std=np.std(ww,axis=0); pose+=1
            row={'pose_id':pose, 'stamp':float(np.mean(ts)), 'sample_count':len(samples), 'max_joint_speed':max_speed}
            row.update({'r%d%d' % (i,j):avg[i,j] for i in range(3) for j in range(3)})
            row.update(dict(zip(['fx','fy','fz','tx','ty','tz'],mean)))
            row.update(dict(zip(['std_fx','std_fy','std_fz','std_tx','std_ty','std_tz'],std)))
            writer.writerow(row); fh.flush()
            print('已记录 %d：%d 个样本，力均值 %s N，力标准差 %s N' % (pose,len(samples),np.round(mean[:3],4),np.round(std[:3],4)))
    print('已保存:',path,'；有效姿态数:',pose)
    return 0


def main():
    p=argparse.ArgumentParser(description=__doc__); sub=p.add_subparsers(dest='command',required=True)
    c=sub.add_parser('collect',help='人工多姿态静态采集'); c.add_argument('--csv',required=True)
    c.add_argument('--wrench-topic',default='/ft_sensor/wrench');c.add_argument('--state-topic',default='/franka_state_controller/franka_states')
    c.add_argument('--frame',default='panda_EE');c.add_argument('--duration',type=float,default=2.0)
    c.add_argument('--max-sync',type=float,default=.02);c.add_argument('--max-joint-speed',type=float,default=.01);c.add_argument('--max-rotation',type=float,default=.01)
    f=sub.add_parser('fit',help='离线拟合并进行留一验证');f.add_argument('--csv',required=True);f.add_argument('--output')
    f.add_argument('--max-condition',type=float,default=50.);f.add_argument('--max-force-error',type=float,default=.3);f.add_argument('--max-torque-error',type=float,default=.03)
    f.add_argument('--ee-to-sensor-translation',type=float,nargs=3,metavar=('X','Y','Z'))
    f.add_argument('--ee-to-sensor-rpy',type=float,nargs=3,metavar=('ROLL','PITCH','YAW'))
    args=p.parse_args()
    try:
        if args.command=='collect':
            if min(args.duration,args.max_sync,args.max_joint_speed,args.max_rotation)<=0: raise ValueError('采样参数必须为正')
            return collect_command(args)
        if min(args.max_condition,args.max_force_error,args.max_torque_error)<=0: raise ValueError('判定参数必须为正')
        return fit_command(args)
    except (ValueError, OSError, KeyError) as exc:
        print('错误:', exc, file=sys.stderr); return 1

if __name__=='__main__': sys.exit(main())
