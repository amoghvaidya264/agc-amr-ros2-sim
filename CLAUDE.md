# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Overview

This is a ROS 2 (Jazzy) colcon workspace for `agc_robot`, a differential-drive
mobile robot (base + two continuous-drive wheels + fixed caster). The
workspace currently contains two packages:

- `src/agc_robot` — ament_cmake package holding the robot's URDF description
  and launch files. No C++ source is implemented yet (`src/` and `include/`
  are empty); the CMakeLists only builds/installs `launch` and `urdf`.
- `src/agc_robot_py` — ament_python package scaffold (generated via
  `ros2 pkg create`, not yet customized). It has no nodes or entry points
  registered in `setup.py` yet — only the default lint tests exist.

There is no README in this repo; this file plus the package.xml/CMakeLists
files are the source of truth for structure.

## Environment

- ROS distro: **Jazzy**, installed at `/opt/ros/jazzy` (source
  `/opt/ros/jazzy/setup.bash` before running any `ros2`/`colcon` command if
  not already sourced by `~/.bashrc`).
- Devcontainer (`.devcontainer/devcontainer.json`) targets
  `arm64v8/ros:jazzy-perception` and installs on top of it: `nav2-bringup`,
  `nav2-msgs`, `slam-toolbox`, `robot-localization`, `twist-mux`, `xacro`,
  `joint-state-publisher`, `ros-gz`. These indicate the intended direction of
  the project (navigation stack + Gazebo simulation) even though the
  corresponding launch/config files don't exist yet.
- Simulation uses **Gazebo (gz sim)** via `ros_gz_sim`, not classic Gazebo.

## Common commands

Build (run from `/root/ros2_ws`):
```bash
colcon build
```

Build a single package only:
```bash
colcon build --packages-select agc_robot
colcon build --packages-select agc_robot_py
```

Source the workspace after building (required before `ros2 launch`/`ros2 run`
pick up new changes):
```bash
source install/setup.bash
```

Run tests (agc_robot_py has flake8/pep257/copyright lint tests under
`test/`; agc_robot has ament_lint_auto/cpplint via CMake):
```bash
colcon test
colcon test-result --verbose
```

Run tests for a single package:
```bash
colcon test --packages-select agc_robot_py
```

Run a single test file directly with pytest (from the package dir):
```bash
cd src/agc_robot_py
python3 -m pytest test/test_flake8.py -v
```

Launch robot state/joint publishers with RViz-style display setup:
```bash
ros2 launch agc_robot display.launch.py
```

Launch the Gazebo simulation (spawns `agc_robot.urdf` into an empty world):
```bash
ros2 launch agc_robot sim.launch.py
```

## Architecture notes

- `agc_robot/urdf/agc_robot.urdf` is the robot description
  (base_footprint → base_link → wheels/caster, with visual/collision/inertial
  for each link), used by both `display.launch.py` and `sim.launch.py`.
- `sim.launch.py` hardcodes the URDF path as
  `~/ros2_ws/src/agc_robot/urdf/agc_robot.urdf` rather than resolving it via
  `get_package_share_directory` (unlike `display.launch.py`, which does use
  the installed share directory). Keep this in mind if the workspace is ever
  checked out to a path other than `~/ros2_ws`.
- `agc_robot_py` has no nodes yet — when adding Python nodes, register their
  entry points in `src/agc_robot_py/setup.py` under `console_scripts` so
  `ros2 run agc_robot_py <node>` works after a build.

## "start all" command

When the user says **"start all"**, launch the full simulation stack in the
background — do not run it in the foreground with a timeout, since it's a
long-lived process:

```bash
nohup bash -c "source /opt/ros/jazzy/setup.bash && source /root/ros2_ws/install/setup.bash && ros2 launch agc_robot sim.launch.py" > /tmp/sim.log 2>&1 &
```

Confirm it came up by checking both of these:
```bash
ss -ltn | grep 8765
ros2 topic list | grep /scan
```

To stop it, kill the launch process (find it via `pgrep -f sim.launch.py`
or similar, then `kill` it) rather than killing the whole shell.

## Process cleanup (updated 2026-07-07)
Kill ALL sim processes (parameter_bridge escapes the old 3-pattern kill):
pkill -9 -f "gz sim"; pkill -9 -f "foxglove_bridge"; pkill -9 -f "ros2"; pkill -9 -f "parameter_bridge"
Verify with: ps aux | grep -E "gz|ros2|bridge" | grep -v grep

## Launch files — IMPORTANT
- start_all alias runs sim.launch.py (start_all.launch.py is unused)
- sim.launch.py loads world: /root/ros2_ws/src/agc_robot/worlds/warehouse.sdf
- warehouse.sdf loads gz-sim-sensors-system plugin — REQUIRED for lidar.
  Default/empty worlds do NOT load it and /scan stays silent.
- Bridge must relay all 4 topics: /scan, /cmd_vel, /odom, /tf

## SLAM workflow
1. start_all (one terminal, foreground)
2. New terminal: ros2 launch slam_toolbox online_async_launch.py use_sim_time:=true
3. Drive: ros2 topic pub --rate 10 /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.15}, angular: {z: 0.25}}"
4. Foxglove: set Fixed frame to "map" (refresh browser after stack restarts)
5. Save map: ros2 run nav2_map_server map_saver_cli -f ~/ros2_ws/maps/warehouse_map

## Saved maps
~/ros2_ws/maps/warehouse_map.pgm + .yaml (460x468 @ 0.05 m/pix) — ready for Nav2
