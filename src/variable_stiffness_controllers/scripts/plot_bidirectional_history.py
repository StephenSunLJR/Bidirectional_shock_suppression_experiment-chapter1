#!/usr/bin/env python3
"""Visualize recorded Bidirectional controller CSV files without ROS or a robot."""
import argparse
import os
from pathlib import Path
import sys

import numpy as np
import pandas as pd

# Each entry is (plot title, unit, [(legend, CSV column), ...]).
def axes(prefix, count, labels):
    return [(labels[i], f'{prefix}_{i+1}') for i in range(count)]

PAGES = {
    'Position': [
        (f'Position {a.upper()}', 'm', [('desired', f'p_des_{i}'), ('nominal', f'p_n_{i}'), ('real', f'p_{i}')])
        for i, a in enumerate('xyz', 1)],
    'Wrench': [('Force in input frame', 'N', axes('wrench', 3, ['Fx', 'Fy', 'Fz'])),
               ('Moment at EE origin in input frame', 'N m', [(a, f'wrench_{i+4}') for i, a in enumerate(['Mx', 'My', 'Mz'])])],
    'Energy and alpha': [('Tank energy', 'J', [('tank', 'tank_energy')]),
        ('Stored energy estimates', 'J', [('nominal', 'nominal_storage'), ('real estimate', 'estimated_real_storage')]),
        ('Alpha', '', [('alpha', 'alpha'), ('alpha raw', 'alpha_raw')])],
    'Power': [('Tank power', 'W', [('tank', 'tank_power')]),
        ('External error power', 'W', [('external error', 'external_error_power')]),
        ('Compensation error power', 'W', [('compensation error', 'compensation_error_power')])],
    'Tracking errors': [('Position error nominal - real', 'm', axes('cartesian_tracking_error', 3, ['x', 'y', 'z'])),
        ('Orientation error nominal - real', 'rad', [(a, f'cartesian_tracking_error_{i+4}') for i, a in enumerate(['x', 'y', 'z'])]),
        ('Linear velocity error', 'm/s', axes('cartesian_tracking_velocity_error', 3, ['x', 'y', 'z'])),
        ('Angular velocity error', 'rad/s', [(a, f'cartesian_tracking_velocity_error_{i+4}') for i, a in enumerate(['x', 'y', 'z'])])],
    'Compensation': [('Compensation force in base axes', 'N', axes('cartesian_compensation_wrench', 3, ['Fx', 'Fy', 'Fz'])),
        ('Compensation moment in base axes', 'N m', [(a, f'cartesian_compensation_wrench_{i+4}') for i, a in enumerate(['Mx', 'My', 'Mz'])]),
        ('Position error integral', 'm s', axes('cartesian_tracking_integral', 3, ['x', 'y', 'z'])),
        ('Orientation error integral', 'rad s', [(a, f'cartesian_tracking_integral_{i+4}') for i, a in enumerate(['x', 'y', 'z'])])],
    'Joints': [('Joint velocities', 'rad/s', axes('dq', 7, [f'J{i}' for i in range(1, 8)])),
        ('Commanded torques', 'N m', axes('commanded_torque', 7, [f'J{i}' for i in range(1, 8)])),
        ('Real nullspace torques', 'N m', axes('nullspace_torque', 7, [f'J{i}' for i in range(1, 8)]))],
    'Status': [('Controller status (0 = OK)', '', [('status', 'status')]),
        ('Wrench status', '', [('valid', 'wrench_valid'), ('fresh', 'wrench_fresh'), ('diagnostics valid', 'diagnostics_valid')]),
        ('Wrench age', 's', [('age', 'wrench_age')]),
        ('Publisher drops (cumulative)', 'count', [('drops', 'publish_drops')])],
}


def latest_log():
    base = Path(os.path.expanduser(os.environ.get('ROS_HOME', '~/.ros'))) / 'bidirectional_logs'
    files = list(base.glob('bidirectional_*.csv'))
    if not files:
        raise FileNotFoundError(f'No bidirectional_*.csv files found in {base}')
    return max(files, key=lambda p: p.stat().st_mtime)


def load_data(path, start, end, stride):
    available = pd.read_csv(path, nrows=0).columns
    required = {'stamp_sec', 'stamp_nsec'}
    if not required.issubset(available):
        raise ValueError('CSV must have stamp_sec and stamp_nsec columns')
    wanted = required | {'wrench_valid', 'wrench_fresh'}
    wanted |= {field for page in PAGES.values() for _, _, lines in page for _, field in lines}
    cols = [col for col in available if col in wanted]
    parts, origin, n_seen = [], None, 0
    for chunk in pd.read_csv(path, usecols=cols, chunksize=50000, low_memory=False):
        if chunk.empty:
            continue
        sec = pd.to_numeric(chunk.stamp_sec, errors='coerce').to_numpy(dtype=float)
        ns = pd.to_numeric(chunk.stamp_nsec, errors='coerce').to_numpy(dtype=float)
        if origin is None:
            origin = (sec[0], ns[0])
        # Subtract before conversion to avoid losing nanosecond precision in epoch seconds.
        t = (sec - origin[0]) + (ns - origin[1]) * 1e-9
        keep = np.isfinite(t) & (t >= start)
        if end is not None:
            keep &= t <= end
        if stride > 1:
            keep &= (np.arange(len(chunk)) + n_seen) % stride == 0
        n_seen += len(chunk)
        chunk = chunk.loc[keep].copy()
        chunk['elapsed_s'] = t[keep]
        if len(chunk):
            parts.append(chunk)
    if not parts:
        raise ValueError('No samples in the requested time range')
    data = pd.concat(parts, ignore_index=True)
    for col in cols:
        if col in ('wrench_valid', 'wrench_fresh', 'diagnostics_valid') and col in data:
            data[col] = data[col].astype(str).str.strip().str.lower().map({'true': 1., 'false': 0., '1': 1., '0': 0.})
        else:
            data[col] = pd.to_numeric(data[col], errors='coerce')
    return data


def figure_for(page, data, filename):
    from matplotlib.figure import Figure
    specs = PAGES[page]
    fig = Figure(figsize=(12, max(5, 2.1 * len(specs))), constrained_layout=True)
    x = data['elapsed_s'].to_numpy()
    for index, (title, unit, lines) in enumerate(specs):
        ax = fig.add_subplot(len(specs), 1, index + 1)
        for label, field in lines:
            if field not in data:
                continue
            y = data[field].to_numpy(dtype=float).copy()
            if field.startswith('wrench_') and field[7:].isdigit():
                # An invalid or stale wrench is not a fresh force measurement.
                for flag in ('wrench_valid', 'wrench_fresh'):
                    if flag in data:
                        y[data[flag].to_numpy() != 1.] = np.nan
            ax.plot(x, y, linewidth=0.8, label=label)
        if ax.lines:
            ax.legend(loc='upper right', ncol=min(len(ax.lines), 4), fontsize='small')
        else:
            ax.text(.5, .5, 'Fields not present in this CSV', ha='center', transform=ax.transAxes)
        ax.set_title(title, fontsize=10)
        ax.set_ylabel(unit)
        ax.grid(True, alpha=.3)
    ax.set_xlabel('Time since first CSV sample [s]')
    fig.suptitle(f'{page} — {filename}', fontsize=11)
    return fig


def show_gui(data, path):
    import tkinter as tk
    from tkinter import ttk
    from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg, NavigationToolbar2Tk
    root = tk.Tk()
    root.title('Bidirectional history — ' + path.name)
    root.geometry('1250x900')
    notebook = ttk.Notebook(root)
    notebook.pack(fill='both', expand=True)
    frames = {}
    for page in PAGES:
        frame = ttk.Frame(notebook)
        notebook.add(frame, text=page)
        frames[str(frame)] = (page, frame)
    built = set()
    def select(_=None):
        tab = notebook.select()
        if tab in built or tab not in frames:
            return
        page, frame = frames[tab]
        fig = figure_for(page, data, path.name)
        canvas = FigureCanvasTkAgg(fig, master=frame)
        toolbar = NavigationToolbar2Tk(canvas, frame, pack_toolbar=False)
        toolbar.update()
        toolbar.pack(side='bottom', fill='x')
        canvas.get_tk_widget().pack(side='top', fill='both', expand=True)
        canvas.draw()
        frame.canvas, frame.figure = canvas, fig
        built.add(tab)
    notebook.bind('<<NotebookTabChanged>>', select)
    select()
    root.mainloop()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('csv', nargs='?', help='CSV path; default: most recently modified Bidirectional log')
    parser.add_argument('--start', type=float, default=0., help='start time relative to the first CSV row, in seconds')
    parser.add_argument('--end', type=float, help='end time relative to the first CSV row, in seconds')
    parser.add_argument('--stride', type=int, default=1, help='plot every Nth CSV row (default: 1; can miss peaks)')
    parser.add_argument('--save-dir', type=Path, help='save PNGs to directory without opening a GUI')
    args = parser.parse_args()
    if args.start < 0 or (args.end is not None and args.end < args.start) or args.stride < 1:
        parser.error('Require start >= 0, end >= start, and stride >= 1')
    try:
        path = Path(args.csv).expanduser() if args.csv else latest_log()
        print(f'CSV: {path}', flush=True)
        data = load_data(path, args.start, args.end, args.stride)
        print(f'Loaded {len(data)} rows; time {data.elapsed_s.iloc[0]:.3f}–{data.elapsed_s.iloc[-1]:.3f} s', flush=True)
        if {'wrench_valid', 'wrench_fresh'}.issubset(data.columns):
            print(f'Fresh wrench rows: {int(((data.wrench_valid == 1) & (data.wrench_fresh == 1)).sum())}', flush=True)
        if args.save_dir:
            import matplotlib
            matplotlib.use('Agg')
            args.save_dir.mkdir(parents=True, exist_ok=True)
            for page in PAGES:
                fig = figure_for(page, data, path.name)
                output = args.save_dir / (page.lower().replace(' ', '_') + '.png')
                fig.savefig(output, dpi=140)
                fig.clear()
            print(f'Saved plots to {args.save_dir}')
        else:
            show_gui(data, path)
    except (FileNotFoundError, ValueError, OSError, ImportError) as exc:
        parser.exit(1, f'Error: {exc}\n')

if __name__ == '__main__':
    main()
