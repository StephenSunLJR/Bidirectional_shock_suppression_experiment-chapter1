#!/usr/bin/env python3
"""Plot selected oscillation diagnostics from one grinding experiment CSV."""
import argparse
import sys
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

LOG_DIR = Path.home() / '.ros' / 'grinding_logs'
GROUPS = ('joints', 'torques', 'tracking', 'nominal', 'task', 'force', 'adaptive', 'status')


def arguments():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('csv', nargs='?', type=Path, help='CSV path; default: newest grinding log')
    parser.add_argument('--groups', nargs='+', choices=GROUPS, default=list(GROUPS),
                        help='plot only these groups (default: all)')
    parser.add_argument('--joints', nargs='+', type=int, default=list(range(1, 8)),
                        help='joint numbers 1..7 (default: all)')
    parser.add_argument('--start', type=float, default=0.0, help='start time in seconds from first record')
    parser.add_argument('--end', type=float, help='end time in seconds from first record')
    parser.add_argument('--save-dir', type=Path, help='save PNG files here instead of displaying windows')
    return parser.parse_args()


def choose_file(path):
    if path is not None:
        return path.expanduser()
    files = list(LOG_DIR.glob('grinding_*.csv'))
    if not files:
        raise ValueError(f'No grinding CSV found in {LOG_DIR}')
    return max(files, key=lambda p: p.stat().st_mtime)


def load_data(path, start, end):
    if not np.isfinite(start) or start < 0 or (end is not None and (not np.isfinite(end) or end <= start)):
        raise ValueError('Require 0 <= --start < --end')
    wanted = {'stamp_sec', 'stamp_nsec', 'status', 'algorithm_status', 'diagnostics_valid',
              'torque_limited', 'alpha', 'rho', 'gamma', 'beta'}
    prefixes = ('q_', 'dq_', 'calculated_torque_', 'commanded_torque_',
                'tracking_velocity_error_', 'compensation_torque_', 'nominal_q_',
                'nominal_dq_', 'auxiliary_torque_', 'p_des_minus_p_', 'dp_',
                'external_force_', 'wrench_')
    data = pd.read_csv(path, usecols=lambda c: c in wanted or c.startswith(prefixes), low_memory=False)
    if data.empty:
        raise ValueError('CSV is empty')
    required = wanted | {f'{prefix}{i}' for prefix, count in (
        ('q_', 7), ('dq_', 7), ('calculated_torque_', 7), ('commanded_torque_', 7),
        ('tracking_velocity_error_', 7), ('compensation_torque_', 7),
        ('nominal_q_', 7), ('nominal_dq_', 7), ('auxiliary_torque_', 7),
        ('p_des_minus_p_', 3), ('dp_', 3), ('external_force_', 3), ('wrench_', 6))
        for i in range(1, count + 1)}
    missing = sorted(required - set(data.columns))
    if missing:
        raise ValueError('Missing columns: ' + ', '.join(missing))
    data['time'] = ((data.stamp_sec - data.stamp_sec.iloc[0]).astype(float) +
                    (data.stamp_nsec - data.stamp_nsec.iloc[0]).astype(float) * 1e-9)
    valid = data.diagnostics_valid.astype(str).str.lower().isin(('true', '1')) & (data.status == 0)
    data['valid'] = valid
    select = data.time >= start
    if end is not None:
        select &= data.time <= end
    data = data.loc[select].copy()
    if data.empty:
        raise ValueError('No records in requested time range')
    return data


def axes_grid(count, title):
    fig, axs = plt.subplots(count, 1, sharex=True, squeeze=False,
                            figsize=(13, min(14, 2.0 * count + 1)), constrained_layout=True)
    fig.suptitle(title)
    for ax in axs[:, 0]:
        ax.grid(True, alpha=.25)
    axs[-1, 0].set_xlabel('Time from first CSV record (s)')
    return fig, axs[:, 0]


def series(ax, d, name, label, *, valid_only=True, **kwargs):
    value = pd.to_numeric(d[name], errors='coerce')
    if valid_only:
        value = value.where(d.valid)
    ax.plot(d.time, value, label=label, linewidth=.8, **kwargs)


def finish(ax, unit):
    ax.set_ylabel(unit)
    ax.legend(loc='upper right', fontsize='small', ncol=3)


def create_plots(d, joints, groups):
    figures = {}
    if 'joints' in groups:
        fig, axs = axes_grid(2, 'Joint position and velocity')
        for j in joints:
            # q and dq are hardware fields and remain current when diagnostics are invalid.
            series(axs[0], d, f'q_{j}', f'q{j}', valid_only=False)
            series(axs[1], d, f'dq_{j}', f'dq{j}', valid_only=False)
        finish(axs[0], 'rad'); finish(axs[1], 'rad/s'); figures['joints'] = fig
    if 'torques' in groups:
        fig, axs = axes_grid(len(joints), 'Calculated and commanded torque')
        for ax, j in zip(axs, joints):
            series(ax, d, f'calculated_torque_{j}', 'calculated')
            series(ax, d, f'commanded_torque_{j}', 'commanded', valid_only=False)
            finish(ax, f'J{j} Nm')
        figures['torques'] = fig
    if 'tracking' in groups:
        fig, axs = axes_grid(len(joints), 'Tracking velocity error and compensation torque')
        for ax, j in zip(axs, joints):
            series(ax, d, f'tracking_velocity_error_{j}', 'velocity error (rad/s)')
            ax2 = ax.twinx()
            series(ax2, d, f'compensation_torque_{j}', 'compensation (Nm)', color='tab:orange')
            ax.set_ylabel(f'J{j} rad/s'); ax2.set_ylabel('Nm')
            lines = ax.lines + ax2.lines
            ax.legend(lines, [line.get_label() for line in lines], fontsize='small', loc='upper right')
        figures['tracking'] = fig
    if 'nominal' in groups:
        fig, axs = axes_grid(len(joints), 'Actual and nominal joint position')
        for ax, j in zip(axs, joints):
            series(ax, d, f'q_{j}', 'actual', valid_only=False)
            series(ax, d, f'nominal_q_{j}', 'nominal')
            finish(ax, f'J{j} rad')
        figures['nominal_position'] = fig
        fig, axs = axes_grid(len(joints), 'Actual and nominal joint velocity')
        for ax, j in zip(axs, joints):
            series(ax, d, f'dq_{j}', 'actual', valid_only=False)
            series(ax, d, f'nominal_dq_{j}', 'nominal')
            finish(ax, f'J{j} rad/s')
        figures['nominal'] = fig
    if 'task' in groups:
        fig, axs = axes_grid(3, 'Auxiliary torque, position error and velocity')
        for j in joints:
            series(axs[0], d, f'auxiliary_torque_{j}', f'J{j}')
        for i, name in enumerate('XYZ', 1):
            series(axs[1], d, f'p_des_minus_p_{i}', name)
            series(axs[2], d, f'dp_{i}', name)
        for ax, unit in zip(axs, ('Nm', 'm', 'm/s')): finish(ax, unit)
        figures['task'] = fig
    if 'force' in groups:
        fig, axs = axes_grid(3, 'External force and input wrench')
        for i, name in enumerate('XYZ', 1):
            series(axs[0], d, f'external_force_{i}', name)
            series(axs[1], d, f'wrench_{i}', name, valid_only=False)
            series(axs[2], d, f'wrench_{i+3}', name, valid_only=False)
        for ax, unit in zip(axs, ('Base N', 'Input N', 'Input Nm')): finish(ax, unit)
        figures['force'] = fig
    if 'adaptive' in groups:
        fig, axs = axes_grid(4, 'Adaptive parameters')
        for ax, name in zip(axs, ('alpha', 'rho', 'gamma', 'beta')):
            series(ax, d, name, name); finish(ax, name)
        figures['adaptive'] = fig
    if 'status' in groups:
        fig, axs = axes_grid(4, 'Status and validity (0 = OK for status codes)')
        for ax, name in zip(axs, ('status', 'algorithm_status', 'diagnostics_valid', 'torque_limited')):
            vals = d[name].astype(str).str.lower().map({'true': 1, 'false': 0}) if name in ('diagnostics_valid', 'torque_limited') else d[name]
            ax.step(d.time, vals, where='post', label=name, linewidth=.8); finish(ax, name)
        figures['status'] = fig
    return figures


def main():
    args = arguments()
    if len(set(args.joints)) != len(args.joints) or any(j not in range(1, 8) for j in args.joints):
        raise ValueError('--joints must contain unique joint numbers from 1 to 7')
    path = choose_file(args.csv)
    print(f'CSV: {path}')
    data = load_data(path, args.start, args.end)
    print(f'Records: {len(data)}, valid control records: {data.valid.sum()}')
    print('Algorithm data are hidden in invalid or non-OK cycles; hardware fields remain visible.')
    figures = create_plots(data, args.joints, args.groups)
    if args.save_dir:
        args.save_dir.mkdir(parents=True, exist_ok=True)
        for name, fig in figures.items():
            output = args.save_dir / f'{path.stem}_{name}.png'
            fig.savefig(output, dpi=140)
            print(f'Saved: {output}')
            plt.close(fig)
    else:
        plt.show()


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, pd.errors.ParserError) as error:
        print(f'Error: {error}', file=sys.stderr)
        sys.exit(1)
