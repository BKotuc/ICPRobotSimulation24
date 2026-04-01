# Documentation
# Basic 2D simulation of mobile robots using Qt and C++

## Authors:
- Patrik Frustok (xfrust00)
- Branislav Kotuc (xkotuc02)

## Date: 
- 2024-05-04

## Description:
This project is a Qt C++ application for simulating movement of robots within an arena. It provides a graphical interface for visualizing robots, obstacles, and their interactions as well as controls for the simulation and the program as a whole.

The simulation allows users to add, remove, obstacles and robots, as well as control a speficic robot by clicking on it or just observe their autonomous movements and interactions with obstacles and other robots.
Clicking the `Edit Robot` button will bring out a window where you can change the robot's parameters from the defaults. There is also a `Pause` button for pausing the simulation and a slider for to change the speed of the simulation.
The simulation area size can also be changed using the provided button `Set Arena Size`. Importing and exporting different simulations are done using their corresponding buttons `Import JSON` and `Export JSON`.

## Functionality:
1. Complete:
   - Visualization of robots and obstacles within an arena.
   - Adding and removing robots and obstacles.
   - Editing robot's parameters.
   - Pausing and resuming the simulation
   - Changing the simulation speed
   - Autonomous movement of robots with collision detection.
   - Control of individual robot's movement using a joystick and some buttons.
   - Basic user interface for interaction.

2. Not Implemented:
   - Advanced collision detection algorithms.

## Usage:
- `make` = makes the program

- `make run` = makes and runs the program

- `make clean` = cleans the files created by making the program

- `make pack` = creates a zip archive of the project

- `make doxygen` = creates the doxygen documentation

## Notes:
- Please refer to the source code comments for detailed explanations of each component and its functionality.