# Rail Dash: Freight Frenzy

**Rail Dash: Freight Frenzy** is a 3D arcade railway logistics and routing game built from the ground up with **C++20** and **OpenGL**. Players pilot an articulated freight train across a multi-elevation landscape of plains, rivers, and mountain passes, steering through branching track junctions to fulfill timed cargo orders before the clock expires.

Built on the **UPB-Graphics (GFX) Framework**, the project emphasizes procedural 3D geometry generation, batched mesh rendering, quaternion-based keyframe interpolation, and custom Phong-style surface lighting.

## Core Systems

### 1. Freight Order & Station Loop

Gameplay revolves around picking up randomized freight manifests and collecting resources in strict order under a countdown timer:

* **Order Activation**: Passing adjacent to the **Main Station** initiates a 60-second round (`TIME_PER_ROUND = 60.f`) and generates a sequence of 5 required deliveries (`RESOURCES_PER_ROUND = 5`) drawn from **Wood**, **Gold**, and **Ruby**.
* **Resource Stations & Cooldowns**: Each resource hub is represented by a distinct geometric landmark -- a **Wood** cylinder, a **Gold** cuboid, and a **Ruby** sphere. Once collected in the required order, a station becomes temporarily unavailable for a 5-second cooldown (`RESOURCES_COOLDOWN = 5.f`).
* **Visual Urgency & Round End**: As round time decreases, the **Main Station** (a cone landmark) shifts progressively toward red via shader-driven color interpolation. Completing all 5 deliveries resets the timer for the next order; letting the timer reach zero ends the run with `GAME OVER!`.

### 2. Grid-Based Track Navigation & Terrain

Levels are loaded from structured `.txt` definitions (`RAIL_DASH_FREIGHT_FRENZY_LEVEL`) into a `Level` backed by `Array2D` grids (`60 x 60` tiles in the default map) and a `(rows + 1) x (columns + 1)` corner elevation heightmap:

| Component | Technical Logic |
| --- | --- |
| **Terrain Heightmap** | Each tile derives its center, `forward`, `right`, and `up` basis vectors and Euler orientation from its four corner elevations, allowing tracks and train units to tilt smoothly across slopes. |
| **Bitmask Rail Topology** | Tracks use 4-bit `RailOrientation` flags (`NORTH`, `SOUTH`, `EAST`, `WEST`) to represent straight lines, 90-degree curves, 3-way T-junctions, and 4-way intersections. |
| **Terrain-Specific Tracks** | `GRASS` tiles render standard rails with crossties, `WATER` tiles generate truss-style bridges (`BridgeSegment`), and `MOUNTAIN` tiles render stepped tracks (`MountainSegment`). |
| **Junction Steering** | At intersections, the train evaluates valid outgoing rail connections (excluding the entry side) and follows the player's desired turn (`LEFT`, `RIGHT`, or `STRAIGHT`). |

### 3. Articulated Train & Keyframe Interpolation

The train (`TrainUnit`) consists of a `Locomotive` (platform, cab, cylindrical engine, front tip, and 16 wheels -- 8 per side) followed by an articulated cargo `Wagon` (platform, cargo hold, and 4 wheels).

* **Keyframe Blending**: Movement between adjacent tile centers uses linear position interpolation (`glm::mix`) and spherical linear quaternion interpolation (`glm::slerp`) via `Rotation::mix`.
* **Trailing Wagon Offset**: The `Wagon` follows the `Locomotive` by interpolating between `previousState` and `currentState` with a `-0.15` progress offset (`getWagonInterpolationState`), keeping it naturally aligned around curves and over hills.
* **Wheel Kinematics**: Wheel axles rotate continuously in proportion to travel distance (`trainSpeed * deltaTimeSeconds / WHEEL_RADIUS`).

## Technical Deep Dive

### Procedural 3D Mesh Generation

Instead of importing external 3D model files, Rail Dash: Freight Frenzy synthesizes all world and train geometry at startup through `Shape3D` and `BasicShape` primitives (`slantedRectangle`, `cuboid`, `cylinder`, `cone`, `sphere`):

* `Shape3D::applyTransform` transforms both vertex positions and surface normals in place.
* `Shape3D::merge` consolidates transformed sub-meshes into unified vertex and index buffers, batching all `grass`, `water`, `mountain`, and `rails` tiles into single meshes for minimal draw calls.

### Custom Shader & Lighting Pipeline

World entities (except `grass`, which uses `VertexColor`) are rendered with `WorldShader` (`RailDashScene.VS.glsl` and `RailDashScene.FS.glsl`):

* **Surface Shading**: Combines ambient illumination (`0.55f`), directional diffuse lighting, and specular highlights (`reflect(-L, N)`) parameterized by per-entity `LightingData` (`kd`, `ks`, `shininess`) presets for grass, rock, aluminium, and water.
* **Dynamic Timer Feedback**: Uniforms `change_color_over_time` and `change_color_progress` tint the Main Station toward red as the round countdown expires.
* **HUD Rendering**: On-screen prompts, countdown timer, and color-coded delivery checklists are rendered with `gfxc::TextRenderer` using `Hack-Bold.ttf`.

### Third-Person Orbital Camera

A custom `Camera` tracks the locomotive in third-person perspective (`distanceFromTarget = 5.f`, vertical FOV $\pi / 3$), supporting smooth mouse-driven yaw rotation and clamped pitch inspection while gameplay is active.

## Screenshot

![Rail Dash: Freight Frenzy Gameplay](images/screenshot.png)

## Controls

| Action | Key / Input |
| --- | --- |
| **Start / Resume Game** | `Space` |
| **Pause Game** | `P` |
| **Steer Left at Junction** | `A` (Hold) |
| **Steer Right at Junction** | `D` (Hold) |
| **Orbit Camera** | `Mouse Move` |
| **Exit Application** | `ESC` |

## Building from Source

Rail Dash: Freight Frenzy uses **CMake** (3.16 or newer) and a **C++20** compiler with **OpenGL** (3.3 core profile or newer).

1. **Install Dependencies**:
   * **Linux**: Run the script matching your distribution in `tools/` as superuser (`deps-ubuntu.sh`, `deps-fedora.sh`, or `deps-arch.sh`).
   * **macOS**: Install Homebrew and run `./tools/deps-macos.sh`.
   * **Windows**: All required libraries are bundled in `deps/`.
2. **Build**:
```bash
mkdir build && cd build
cmake ..
cmake --build .
```
3. **Run**: Execute the compiled binary from the build directory:
```bash
./bin/Debug/RailDash
```
   On Windows, run `.\bin\Debug\RailDash.exe` (or open the generated `.sln` in Visual Studio).

## Project Structure

```text
RailDash/
├── assets/                     # Shaders, levels, and Hack-Bold UI font
│   ├── fonts/                  # Hack-Bold UI font
│   ├── levels/                 # Level definitions (level.txt, small_level_example.txt)
│   └── shaders/                # Framework shaders and custom RailDashScene shaders
├── docs/                       # Framework user and developer documentation
├── images/                     # Screenshots and visual media
├── infra/                      # CMake build utilities
├── src/
│   ├── lab_m1/                 # Custom game implementation
│   │   └── RailDashScene/
│   │       ├── level/          # Level parser, terrain heightmap, and track routing
│   │       ├── shapes/         # Procedural Shape3D, BasicShape, Rails, and TrainPart
│   │       ├── train/          # TrainUnit, Locomotive, Wagon, and Wheel entities
│   │       ├── Camera.*        # Third-person orbital camera
│   │       ├── Entity.*        # Transformable render entity and LightingData
│   │       ├── RailDashScene.* # Main game loop, order logic, and HUD rendering
│   │       └── ...             # Array2D and Transform3D math helpers
│   ├── core/                   # OpenGL GPU, buffer, window, and texture managers
│   ├── components/             # Base scene, input, and text rendering subsystems
│   ├── utils/                  # Math and OpenGL helper utilities
│   └── main.cpp                # Application entry point
└── tools/                      # Cross-platform dependency setup scripts
```

## Licensing & Acknowledgements

* **License**: This project is licensed under the **MIT License**; see [LICENSE.md](LICENSE.md) for details and [LEGAL.txt](LEGAL.txt) for third-party library notices.
* **Attribution**: All game source code located under `src/lab_m1/RailDashScene` (procedural 3D geometry, terrain and track navigation, train interpolation, shaders, and freight gameplay loop) was developed by Cristian-Ioan-George Chira.
* **Framework**: Built on the **UPB-Graphics** framework ([GitHub](https://github.com/UPB-Graphics/gfx-framework)).
* **Context**: Inspired by the **Elements of Computer Graphics** coursework at the *National University of Science and Technology Politehnica Bucharest* ([EGC Labs](https://ocw.cs.pub.ro/courses/egc)).
