# Project Title
Gravity-Sim (unfinished)

## Description 
A simple gravity simulator for experimentation. This program was built for learning purposes in a Computer Graphics course. It simulates gravity using an O(n²) algorithm and implements a simple collision model in which bodies merge upon contact.

## Celestial Bodies
- Dust (meteors)
- Planets
- Stars

## Installation
Run `make build` in the terminal and execute the resulting binary.

## Controls

### Mouse
- Left click — place an object
- Scroll wheel — zoom in/out (free camera disabled)

### Keyboard
- 1 — select "dust"
- 2 — select "planet" 
- 3 — select "star"

- O — place an object in orbit relative to the most massive body
- C — clear all objects from the scene
- R — cycle through objects (follow mode)
- F — toggle free camera
- Space — reset view to the center (0, 0, 0) (free camera disabled)

#### Camera controls (free camera disabled)
- W — rotate camera up
- S — rotate camera down
- A — rotate camera left
- D — rotate camera right

#### Camera controls (free camera enabled)
- W — move forward
- S — move backward
- A — move left
- D — move right

### Special Keys (free camera enabled)
- Up Arrow — look up
- Down Arrow — look down
- Left Arrow — look left
- Right Arrow — look right
