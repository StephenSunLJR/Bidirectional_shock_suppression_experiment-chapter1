#!/usr/bin/env python3
"""Generate the Bidirectional PlotJuggler layout from one variable list."""
import argparse
from pathlib import Path
from xml.dom import minidom
from xml.etree import ElementTree as ET

PACKAGE = Path(__file__).resolve().parents[1]
TOPIC = '/bidirectional_plot/metrics'
COLORS = ('#1f77b4', '#ff7f0e', '#2ca02c')

def components(field, labels, unit, offset=0):
    return tuple((f'{label} [{unit}]', f'{field}[{i + offset}]')
                 for i, label in enumerate(labels))

GROUPS = (
    ('输入力传感器六维力', (
        tuple((f'F_{a} [N]', f'force_{a}') for a in 'xyz'),
        tuple((f'M_{a} [N·m]', f'torque_{a}') for a in 'xyz'))),
    ('控制参数 α', ((('α', 'alpha'), ('α_raw', 'alpha_raw')),)),
    ('末端位置 p_n p_r p_des', tuple(
        ((f'p_des,{a} [m]', f'p_des_{a}'), (f'p_n,{a} [m]', f'p_n_{a}'),
         (f'p_r,{a} [m]', f'p_r_{a}')) for a in 'xyz')),
    ('能量', ((('E_tank [J]', 'tank_energy'),),
            (('名义储能 [J]', 'nominal_storage'),),
            (('估计真实侧储能 [J]', 'estimated_real_storage'),))),
    ('功率', ((('P_tank [W]', 'tank_power'),),
            (('外力误差功率 [W]', 'external_error_power'),),
            (('补偿误差功率 [W]', 'compensation_error_power'),))),
    ('笛卡尔跟踪误差', (components('cartesian_tracking_error', ('x', 'y', 'z'), 'm'),
                    components('cartesian_tracking_error', ('rx', 'ry', 'rz'), 'rad', 3))),
    ('笛卡尔速度误差', (components('cartesian_tracking_velocity_error', ('vx', 'vy', 'vz'), 'm/s'),
                    components('cartesian_tracking_velocity_error', ('wx', 'wy', 'wz'), 'rad/s', 3))),
    ('笛卡尔积分', (components('cartesian_tracking_integral', ('x', 'y', 'z'), 'm·s'),
                  components('cartesian_tracking_integral', ('rx', 'ry', 'rz'), 'rad·s', 3))),
    ('笛卡尔补偿力', (components('cartesian_compensation_wrench', ('Fx', 'Fy', 'Fz'), 'N'),
                   components('cartesian_compensation_wrench', ('Mx', 'My', 'Mz'), 'N·m', 3))),
)

def make_layout():
    root = ET.Element('root', version='3.9.1')
    widget = ET.SubElement(root, 'tabbed_widget', parent='main_window', name='Main Window')
    for title, plots in GROUPS:
        tab = ET.SubElement(widget, 'Tab', containers='1', tab_name=title)
        container = ET.SubElement(tab, 'Container')
        splitter = ET.SubElement(container, 'DockSplitter', count=str(len(plots)), orientation='-',
                                 sizes=';'.join([str(1.0 / len(plots))] * len(plots)))
        for series in plots:
            area = ET.SubElement(splitter, 'DockArea', name='...')
            plot = ET.SubElement(area, 'plot', style='Lines', mode='TimeSeries', flip_y='false', flip_x='false')
            ET.SubElement(plot, 'range', left='0', right='60', bottom='-1', top='1')
            ET.SubElement(plot, 'limitY')
            for i, (label, field) in enumerate(series):
                curve = ET.SubElement(plot, 'curve', name=TOPIC + '/' + field, color=COLORS[i % len(COLORS)])
                transform = ET.SubElement(curve, 'transform', name='Scale/Offset', alias=label)
                ET.SubElement(transform, 'options', time_offset='0', value_offset='0', value_scale='1')
    ET.SubElement(widget, 'currentTabIndex', index='0')
    ET.SubElement(root, 'use_relative_time_offset', enabled='1')
    plugins = ET.SubElement(root, 'Plugins')
    plugin = ET.SubElement(plugins, 'plugin', ID='ROS Topic Subscriber')
    for key, value in (('use_header_stamp', 'true'), ('discard_large_arrays', 'true'),
                       ('max_array_size', '100'), ('boolean_strings_to_number', 'true'),
                       ('remove_suffix_from_strings', 'true'), ('selected_topics', TOPIC)):
        ET.SubElement(plugin, key, value=value)
    ET.SubElement(root, 'previouslyLoaded_Datafiles')
    ET.SubElement(root, 'previouslyLoaded_Streamer', name='ROS Topic Subscriber')
    ET.SubElement(root, 'customMathEquations')
    ET.SubElement(root, 'snippets')
    return minidom.parseString(ET.tostring(root, encoding='utf-8')).toprettyxml(indent='  ', encoding='utf-8')

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    path = PACKAGE / 'config/bidirectional_plotjuggler.xml'
    content = make_layout()
    if args.check:
        if not path.exists() or path.read_bytes() != content:
            parser.error(f'{path} is stale; regenerate the layout')
    else:
        path.write_bytes(content)

if __name__ == '__main__':
    main()
