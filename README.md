# Circle Rasterization using C++

## Project Overview

This project implements circle rasterization on a 20 × 20 grid using C++, OpenGL, and GLUT.

The user can draw a circle by clicking and dragging the mouse. After releasing the mouse button, the application identifies the nearest grid points along the circle's circumference and highlights them.

The application also displays the original circle along with inner and outer circles representing the selected grid points.

## Features

- Displays a 20 × 20 grid.
- Supports mouse-based circle drawing.
- Maintains the actual mouse position as the circle centre without snapping it to the grid.
- Samples the circle circumference at fixed 5-pixel intervals.
- Selects the nearest grid points to the sampled circumference.
- Highlights selected points in blue and unselected points in gray.
- Displays the original circle in thick blue and inner/outer circles in thin red.
- Clears previous selections when a new circle is started.

## Algorithm

1. Capture the mouse position when the left button is pressed and use it as the circle centre.
2. Calculate the radius based on mouse movement.
3. After the mouse button is released, calculate the circumference and determine the number of sample points using a fixed 5-pixel spacing.
4. Generate sample positions along the circumference.
5. Calculate the squared distance between each sample position and all 400 grid points.
6. Select the grid point or points with the minimum squared distance.
7. Calculate the minimum and maximum distances of the selected grid points from the original centre to determine the inner and outer radii.
8. Display the final result using OpenGL.

## Technologies Used

- C++
- OpenGL
- GLUT
- Visual Studio

## Project Structure

```text
Circle-Rasterization/
│
├── Assignment.sln
├── Assignment.vcxproj
├── Assignment.vcxproj.filters
├── main.cpp
├── Canvas.cpp
├── Canvas.h
├── MyCanvas.cpp
├── MyCanvas.h
├── glut.h
├── glut32.lib
├── glut32.dll
└── README.md
```

## Build and Execution

1. Install Visual Studio with the C++ Desktop Development workload.
2. Open `Assignment.sln` in Visual Studio.
3. Select the Win32 platform and Debug or Release configuration.
4. Build the project using **Build Solution**.
5. Run the application using **Start Without Debugging**.

The supplied GLUT runtime library (`glut32.dll`) must be accessible when running the application.

## Controls

| Input | Operation |
|---|---|
| Left mouse button + drag | Draw a circle |
| Left mouse button release | Calculate and display selected grid points |
| New mouse click | Clear the previous selection and start a new circle |
| ESC | Exit the application |

## Limitations

- The circumference is sampled at fixed 5-pixel intervals, so point selection is approximate.
- The grid resolution is fixed at 20 × 20.
- The rasterized representation may not perfectly match the original circle.

## Author

**Akash K**

C++ Software Engineering Assignment – Articulus Surgical
