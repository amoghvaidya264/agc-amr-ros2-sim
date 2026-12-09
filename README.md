# Portal Dynamics AMR — ROS2 Simulation

Simulation of an autonomous mobile robot (AMR) for factory material handling, built with ROS2 Jazzy and Gazebo Harmonic. This is the software side of Portal Dynamics' AMR-150, a differential-drive robot with a lift module for moving pallets in small and mid-size factories in India.

## Demo
https://github.com/user-attachments/assets/8a2099f3-5ecf-42bf-bbdd-05298062c67d

## What's here

| Part | Location |
|---|---|
| Robot model (URDF): differential drive, 2 wheels, caster, 2D lidar | `src/agc_robot/urdf/agc_robot.urdf` |
| Gazebo warehouse world with walls and pillars | `src/agc_robot/worlds/warehouse.sdf` |
| Launch files (simulation, display, full stack) | `src/agc_robot/launch/` |
| SLAM map of the warehouse, made with SLAM Toolbox | `maps/warehouse_map.pgm`, `.yaml` |
| Nav2 configuration | `src/agc_robot/config/nav2_params.yaml` |
| Dev container (ROS2 Jazzy, arm64) | `.devcontainer/` |

## Stack

ROS2 Jazzy · Gazebo Harmonic (headless) · SLAM Toolbox · Nav2 · Foxglove Studio · Docker dev container on Apple Silicon

## How to run

1. Open this folder in VS Code and choose **Reopen in Container**.
2. Build: `colcon build --symlink-install && source install/setup.bash`
3. Launch the simulation: `ros2 launch agc_robot sim.launch.py`
4. Open Foxglove Studio, connect to `ws://localhost:8765`, and set the fixed frame to `map`.

## Status

- [x] Robot URDF with lidar, running in Gazebo
- [x] SLAM map of the warehouse world
- [ ] Nav2 autonomous navigation (in progress)
- [ ] Dual lidar (front and back) with scan merging
- [ ] Import the full SolidWorks AMR-150 model (chassis + lift module)

## Hardware design

The AMR-150 mechanical design (900×650×300 mm chassis, scissor lift module, 300–500 kg payload target) was done in SolidWorks. Drawings are available on request.

## Author

Amogh Vaidya, Founder, Portal Dynamics · B.Tech Mechanical (Robotics & Automation), MIT-ADT University, Pune
