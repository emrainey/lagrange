# Lagrange Point Simulation

A 3D OpenGL application that simulates the orbital motion of bodies and visualizes all five Lagrangian points ($L_1$ through $L_5$) in real time.

Originally created by Erik Rainey in 1999, this application has been modernized to use **GLFW** for windowing and input handling, and features a clean 3D orbital visualization.

---

## What the Simulation Does

The simulation displays a simplified three-body orbital system (e.g., Sun and Earth) and calculates the corresponding Lagrange points:
- **Massive Bodies**: The central star (yellow, representing the Sun) and the orbiting planet (blue, representing the Earth).
- **Lagrange Points ($L_1$ to $L_5$)**: Five points of gravitational/orbital equilibrium are computed dynamically:
  - **$L_1$**: Located between the two bodies at the Hill radius boundary.
  - **$L_2$**: Located on the far side of the planet.
  - **$L_3$**: Located on the opposite side of the star, slightly further out than the planet's orbital distance.
  - **$L_4$**: Located $60^\circ$ ahead of the planet in its orbit.
  - **$L_5$**: Located $60^\circ$ behind the planet in its orbit.
- **Third Body ($B_3$)**: A small third body (purple, representing a spacecraft or asteroid) is launched with random initial position and velocity. You can observe its complex orbital trajectory relative to the primary bodies and the Lagrange points. A red trail marks its historical path.
- **Orbital Period**: The planet takes exactly **2 minutes** to complete a full orbit around the star, paced dynamically regardless of your monitor's framerate.

---

## Interactive Controls

### Mouse Controls
- **Right-Click + Drag**: Orbits the camera around the system (rotates the view angle).
- **Scroll Wheel**: Zooms the camera in and out.

### Keyboard Controls
- **`w` / `s`**: Rotate view up / down.
- **`a` / `d`**: Rotate view left / right.
- **`q` / `e`**: Zoom camera out / in.
- **`f`**: Toggle planet movement (play / pause animation).
- **`h`**: Toggle the overlay **Help Menu**.
- **`r`**: Toggle screen text HUD and orbit paths.
- **`g`**: Reset the environment (re-randomizes the third body's starting position and velocity).
- **`m`**: Toggle **Motion Blur** rendering.
- **`,` / `.`**: Increase / decrease the motion blur frame accumulation rate.
- **`v`**: Toggle fullscreen mode.
- **`b`**: Toggle windowed mode.
- **`ESC`**: Exit the application.

---

## Build Instructions

### Dependencies
Ensure you have the following installed on your system:
- **CMake** (3.15 or newer)
- **GLFW 3**
- **libjpeg**
- A C compiler (e.g., clang or gcc)
- OpenGL & GLU libraries

On macOS, you can install the dependencies via Homebrew:
```bash
brew install cmake glfw jpeg
```

### Building the Project
1. Configure the build directory:
   ```bash
   cmake -B build -S .
   ```
2. Compile the application:
   ```bash
   cmake --build build
   ```
3. Run the executable:
   ```bash
   ./build/lagrange
   ```
