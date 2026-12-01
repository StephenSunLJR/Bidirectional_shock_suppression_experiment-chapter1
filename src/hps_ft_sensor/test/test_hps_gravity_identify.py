#!/usr/bin/env python3
import importlib.util
import pathlib
import unittest
import numpy as np
spec=importlib.util.spec_from_file_location('gravity',pathlib.Path(__file__).resolve().parents[1]/'scripts'/'hps_gravity_identify.py')
grav=importlib.util.module_from_spec(spec);spec.loader.exec_module(grav)

def samples(sign=1):
    rng=np.random.RandomState(31); rr=[]; ww=[]
    for _ in range(14):
        q,_=np.linalg.qr(rng.randn(3,3))
        if np.linalg.det(q)<0:q[:,0]*=-1
        g=q.T@np.array([0.,0.,-grav.GRAVITY]); m=sign*1.42; c=np.array([.035,-.024,.09])
        rr.append(q);ww.append(np.r_[m*g+np.array([.3,-.1,.2]),np.cross(m*c,g)+np.array([.02,-.03,.04])])
    return np.array(rr),np.array(ww)

class GravityTests(unittest.TestCase):
    def test_recovers_mass_com_bias_for_both_sign_conventions(self):
        for sign in (1,-1):
            r,w=samples(sign);result,pred=grav.fit_samples(r,w)
            self.assertAlmostEqual(result['mass_kg'],1.42,places=10)
            self.assertEqual(result['gravity_response_sign'],sign)
            np.testing.assert_allclose(result['com_ee_m'],[.035,-.024,.09],atol=1e-10)
            np.testing.assert_allclose(result['effective_force_bias_ee_N'],[.3,-.1,.2],atol=1e-10)
            np.testing.assert_allclose(result['effective_torque_bias_ee_Nm'],[.02,-.03,.04],atol=1e-10)
            np.testing.assert_allclose(w,pred,atol=1e-10)
    def test_rejects_unobservable_rotations(self):
        r,w=samples();r[:]=np.eye(3)
        with self.assertRaises(ValueError):grav.fit_samples(r,w)
    def test_rejects_bad_rotation_and_nan(self):
        r,w=samples();r[0,0,0]=5
        with self.assertRaises(ValueError):grav.fit_samples(r,w)
        r,w=samples();w[0,0]=np.nan
        with self.assertRaises(ValueError):grav.fit_samples(r,w)
    def test_franka_column_major_transform(self):
        r,_=samples();t=np.eye(4);t[:3,:3]=r[0];t[:3,3]=[.4,.2,.6]
        np.testing.assert_allclose(grav.rotation(t.flatten(order='F')),r[0])

if __name__=='__main__':unittest.main()
