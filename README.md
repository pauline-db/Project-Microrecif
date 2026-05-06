# Microrécif
**Authors:** Pauline De Baets & Lina Ben Sayah

**Date:** April 2024

Microrécif is a C++ simulation project developed for the EPFL *Projet Orienté Programmation * course.  
The project models a small reef ecosystem composed of algae, corals, and scavengers, with a graphical interface allowing the user to load, display, and step through the evolution of the simulation.

The program focuses on object-oriented design, file parsing, graphical rendering, collision detection, and simulation updates.

## Project Overview

The simulation represents a simplified micro-reef environment containing three main types of organisms:

- **Algae**, which can be generated during the simulation
- **Corals**, represented by a base and a set of connected segments
- **Scavengers**, which move toward dead corals and consume them

The program can load an initial ecosystem from a text file, check the validity of the input data, display the organisms graphically, and update the simulation over time.

## Features

- Object-oriented C++ architecture
- GTKmm graphical interface
- Loading of simulation files from the command line or from the GUI
- Step-by-step simulation mode
- Automatic simulation updates using a timer
- Drawing of algae, corals, scavengers, and coral segments
- Collision detection between coral segments
- Collision detection with world boundaries
- Algae generation option
- Coral growth and segment creation
- Scavenger movement, consumption, and reproduction behavior
- Input validation when reading files

## Main Classes

The project is structured around the following main classes:

- `S2d`: represents 2D positions and vectors
- `Segment`: represents a coral segment and its endpoint
- `Organisme`: base class for shared organism attributes
- `Algue`: represents algae entities
- `Corail`: represents corals and stores their segments
- `Scavenger`: represents scavenger organisms
- `Simulation`: manages the state and evolution of the ecosystem
- `MyArea`: GTKmm drawing area used to render the simulation
- `Fenetre`: main application window, buttons, timer, and user interaction

## Simulation Logic

The `Simulation` class stores the active organisms in dynamic containers and handles the main operations of the program:

- reading and validating input files
- creating the initial ecosystem
- drawing all organisms
- updating the simulation state
- creating algae when enabled
- removing dead organisms
- checking collisions between coral segments

Collision detection is performed when new coral segments are added. The program checks for collisions within the same coral, between adjacent and non-adjacent segments, and between the new segment and segments from other corals.

