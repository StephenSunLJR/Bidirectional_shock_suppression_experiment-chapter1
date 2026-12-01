#!/usr/bin/env python3
"""Generate the two PlotJuggler layouts from one selected-variable list."""

from pathlib import Path
from xml.dom import minidom
from xml.etree import ElementTree as ET


PACKAGE = Path(__file__).resolve().parents[1]
COLORS = ("#1f77b4", "#ff7f0e", "#2ca02c", "#d62728")

# (label, field in GrindingPlot, field in GrindingDiagnostics)
GROUPS = (
    ("F_ext 六维力", (
        (("F_ext,x [N]", "force_x", "wrench[0]"),
         ("F_ext,y [N]", "force_y", "wrench[1]"),
         ("F_ext,z [N]", "force_z", "wrench[2]")),
        (("M_ext,x [N·m]", "torque_x", "wrench[3]"),
         ("M_ext,y [N·m]", "torque_y", "wrench[4]"),
         ("M_ext,z [N·m]", "torque_z", "wrench[5]")),
    )),
    ("控制参数 α β ρ γ", (
        (("α", "alpha", "alpha"), ("ρ", "rho", "rho"),
         ("γ", "gamma", "gamma")),
        (("β", "beta", "beta"),),
    )),
    ("末端位置 p_n p_r p_des", tuple(
        ((f"p_des,{axis} [m]", f"p_des_{axis}", f"p_des[{index}]"),
         (f"p_n,{axis} [m]", f"p_n_{axis}", f"p_n[{index}]"),
         (f"p_r,{axis} [m]", f"p_r_{axis}", f"p[{index}]"))
        for index, axis in enumerate("xyz")
    )),
    ("能量", (
        (("E_tank [J]", "tank_energy", "tank_energy"),),
        (("E_real (ρ=1) [J]", "real_energy_at_rho_one", "real_energy_at_rho_one"),),
        (("E_real [J]", "real_energy", "real_energy"),),
    )),
    ("功率", (
        (("P_motion [W]", "motion_power", "motion_power"),),
        (("P_tank [W]", "tank_power", "tank_net_power"),),
        (("P_弹簧力 [W]", "spring_power", "spring_power"),),
    )),
)


def make_layout(topic, use_full_message, restore_streamer=True):
    root = ET.Element("root", version="3.9.1")
    widget = ET.SubElement(root, "tabbed_widget", parent="main_window", name="Main Window")
    for title, plots in GROUPS:
        tab = ET.SubElement(widget, "Tab", containers="1", tab_name=title)
        container = ET.SubElement(tab, "Container")
        splitter = ET.SubElement(container, "DockSplitter", count=str(len(plots)),
                                 orientation="-", sizes=";".join(
                                     [str(1.0 / len(plots))] * len(plots)))
        for series in plots:
            area = ET.SubElement(splitter, "DockArea", name="...")
            plot = ET.SubElement(area, "plot", style="Lines", mode="TimeSeries",
                                 flip_y="false", flip_x="false")
            ET.SubElement(plot, "range", left="0", right="60", bottom="-1", top="1")
            ET.SubElement(plot, "limitY")
            for index, (label, metric_field, diagnostic_field) in enumerate(series):
                field = diagnostic_field if use_full_message else metric_field
                curve = ET.SubElement(plot, "curve", name=topic + "/" + field,
                                      color=COLORS[index % len(COLORS)])
                transform = ET.SubElement(curve, "transform", name="Scale/Offset",
                                          alias=label)
                ET.SubElement(transform, "options", time_offset="0", value_offset="0",
                              value_scale="1")
    ET.SubElement(widget, "currentTabIndex", index="0")
    ET.SubElement(root, "use_relative_time_offset", enabled="1")
    plugins = ET.SubElement(root, "Plugins")
    plugin = ET.SubElement(plugins, "plugin", ID="ROS Topic Subscriber")
    ET.SubElement(plugin, "use_header_stamp", value="true")
    ET.SubElement(plugin, "discard_large_arrays", value="true")
    ET.SubElement(plugin, "max_array_size", value="100")
    ET.SubElement(plugin, "boolean_strings_to_number", value="true")
    ET.SubElement(plugin, "remove_suffix_from_strings", value="true")
    ET.SubElement(plugin, "selected_topics", value=topic)
    ET.SubElement(root, "previouslyLoaded_Datafiles")
    if restore_streamer:
        ET.SubElement(root, "previouslyLoaded_Streamer", name="ROS Topic Subscriber")
    ET.SubElement(root, "customMathEquations")
    ET.SubElement(root, "snippets")
    return minidom.parseString(ET.tostring(root, encoding="utf-8")).toprettyxml(
        indent="  ", encoding="utf-8")


def main():
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="check committed layouts")
    args = parser.parse_args()
    for filename, topic, use_full, restore_streamer in (
        ("grinding_plotjuggler.xml", "/grinding_plot/metrics", False, True),
        ("grinding_plotjuggler_full.xml", "/grinding_plot/full", True, True),
        ("grinding_plotjuggler_full_manual.xml", "/grinding_plot/full", True, False),
    ):
        path = PACKAGE / "config" / filename
        content = make_layout(topic, use_full, restore_streamer)
        if args.check:
            if not path.exists() or path.read_bytes() != content:
                parser.error(f"{path} is stale; regenerate both layouts")
        else:
            path.write_bytes(content)


if __name__ == "__main__":
    main()
