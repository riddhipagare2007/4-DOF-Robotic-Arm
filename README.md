# 🤖 4-DOF Autonomous Robotic Arm for Pick-and-Place

A four-degree-of-freedom robotic manipulator developed as a second-year B.Tech Robotics and AI mini-project at MIT ADT University, Pune.

The project combines robotic kinematics, actuator torque calculations, mechanical CAD modelling, motion simulation and embedded control to develop a functional pick-and-place robotic system.

## 📸 Project Overview

The robotic arm was designed, modelled and physically fabricated to demonstrate fundamental principles of robotic manipulation and automation.

**Key engineering contributions:**
- Forward and inverse kinematics calculations.
- Joint torque calculations for actuator selection.
- Complete 3D assembly modelling in SolidWorks.
- Basic Motion simulation for movement validation.
- Physical fabrication using 3 mm MDF.
- Arduino-based servo control and pick-and-place sequences.

## ⚙️ Technical Specifications

| Parameter | Description |
|---|---|
| Robot type | Articulated robotic manipulator |
| Degrees of freedom | 4 |
| Controller | Arduino Uno |
| Actuators | 4 SG90 servo motors |
| Mechanical structure | 3 mm MDF |
| CAD software | SolidWorks |
| Control programming | Arduino C/C++ |
| Application | Pick-and-place automation |

## 🧠 1. Robotics and Kinematics

Forward and inverse kinematics were studied and implemented to understand the relationship between joint configurations and end-effector positioning.

**Forward Kinematics**

Calculates the end-effector position and orientation using the joint parameters.

**Inverse Kinematics**

Determines suitable joint angles for a desired end-effector position within the robot's reachable workspace.

## ⚡ 2. Joint Torque Calculations

Joint torque calculations were performed using link geometry, link weights and target payload considerations.

The calculations helped evaluate actuator requirements and select suitable servo motors.

## 🖥️ 3. CAD Modelling and Simulation

The complete robotic arm assembly was modelled using SolidWorks.

A Basic Motion study was performed to:
- Visualise joint movement.
- Study the motion of the assembled structure.
- Check workspace clearance.
- Understand the manipulator's movement.

## 🔩 4. Fabrication and Hardware Implementation

The physical structure was fabricated using 3 mm MDF.

An Arduino Uno was used as the controller, with servo motors providing joint actuation.

The control program was developed to execute the robotic arm's pick-and-place movements.

## 📂 Repository Contents

| File | Description |
|---|---|
| `pick_and_place_4dof.ino` | Arduino control program |
| `Theoretical Calculations 4-DOF Pick-and-Place Arm (SG90 Servo Kit).docx` | Theoretical engineering calculations |
| `solidworks.png` | SolidWorks assembly image |
| `simulation.mp4` | Motion simulation demonstration |
| `WhatsApp Video 2026-11-21 at 19.32.15.mp4` | Physical prototype demonstration |

## 🛠️ Tools and Technologies

- Arduino Uno
- SG90 Servo Motors
- C/C++ (Arduino)
- SolidWorks
- Robotic Kinematics
- Mechanical Design
- Actuator Torque Calculations

## 🎯 Learning Outcomes

Through this project, I gained practical experience in:

- Understanding robotic manipulator configurations.
- Applying forward and inverse kinematics.
- Evaluating joint torque requirements.
- Selecting actuators for robotic applications.
- CAD assembly and motion simulation.
- Integrating mechanical structures with embedded control.

## 🔮 Future Improvements

Potential extensions to the current system include:

- Integration with ROS 2.
- Interactive robotic arm control interface.
- Workspace visualisation.
- Improved trajectory planning.
- Computer vision-based object detection.
- Autonomous object sorting.

## 👩‍💻 Author

**Riddhi Pagare**

B.Tech – Robotics and Artificial Intelligence  
MIT ADT University, Pune

[GitHub](https://github.com/riddhipagare2007) | [LinkedIn](https://www.linkedin.com/in/riddhi-pagare-759028368/)

---

*An engineering mini-project exploring robotic manipulation, kinematics, mechanical design and embedded control.*
