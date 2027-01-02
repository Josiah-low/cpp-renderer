# C++ Raytracer and Rasterizer

A software renderer built from scratch in C++ without any external graphic libraries.
Made with guidance from *Computer Graphics from Scratch* by Gabriel Gambetta.

![Hero render](docs/images/raytracer/thumbnail.png)
![Hero render](docs/images/rasterizer/thumbnail.png)

## Features

<div align="center">

### **<u>Raytracer</u>**

</div>

- Scenes with multiple spheres, each with 3 color properties (ambient, diffuse, specular), shininess and reflectivity
- Ambient light, point lights and directional lights, all with adjustable color
- Attenuation reduces point light intensity with distance
- Phong illumination: ambient, diffuse and specular terms
- Hard shadows, using shadow-ray intersection tests
- Recursive reflections with a maximum recursion depth
- Adjustable viewport (width, height and distance from the camera) and canvas size
- Adjustable camera position and rotation

<div align="center">

### **<u>Rasterizer</u>**

</div>

- Canvas with multiple lines and/or triangles
- Contiguous solid-color lines drawn between any 2 specified points   
- Solid-color triangle wireframes
- Solid-color filled triangles
- Interpolated-color shaded triangles (using vertex colors)
- 3D mesh-to-canvas perspective projection and rendering
- 3D scene representation with instances of shared mesh data
- Instance transforms
- Camera transformas
- Clipping against viewing frustum

## Gallery
<div align="center">

### **<u>Raytracer</u>**

</div>

*Attenuation was added to make distance from point lights affect intensity. The scene below has 4 identical spheres in a row, with a single point light on the left. Notice how in the After photo, the leftmost sphere is the brightest. (This feature was not included in the book.)*
| Before | After |
| :---: | :---: |
| ![Before](docs/images/raytracer/withoutAttenuation.png) | ![After](docs/images/raytracer/withAttenuation.png) |

*Sphere material was changed from a single color property to 3 color properties: ambient, diffuse, and specular, to allow for more flexible materials, such as a red diffuse with a blue specular shown in the After photo below. (This feature was not included in the book.)*
| Before | After |
| :---: | :---: |
| ![Before](docs/images/raytracer/withoutSplitColor.png) | ![After](docs/images/raytracer/withSplitColor.png) |

*Same scene rendered from different camera positions and rotations.*
| 1 | 2 | 3 |
| :---: | :---: | :---: |
| ![1](docs/images/raytracer/rot3.png) | ![2](docs/images/raytracer/rot1.png) | ![3](docs/images/raytracer/rot2.png)

<div align="center">

### **<u>Rasterizer</u>**

</div>

*Progress pictures of the rasterizer's traingle rendering capabilities.*
| Straight lines | Wireframes | Filled triangles | Shaded triangles
| :---: | :---: | :---: | :---: |
| ![1](docs/images/rasterizer/drawLines.png) | ![2](docs/images/rasterizer/triangleWireframes.png) | ![3](docs/images/rasterizer/trianglesShaded.png) | ![4](docs/images/rasterizer/rainbowTriangle.png)

*Perspective projection.*
| 1 | 2 | 3 |
| :---: | :---: |  :---: |
![cubeProjection](docs/images/rasterizer/cubeProjection.png) | ![cubeProjection2](docs/images/rasterizer/cubeProjection2.png) | ![cubeProjection3](docs/images/rasterizer/cubeProjection3.png)

*Same scene rendered from different camera positions and rotations.*
| 1 | 2 | 3 |
| :---: | :---: | :---: |
| ![1](docs/images/rasterizer/sceneWithInstances.png) | ![2](docs/images/rasterizer/sceneWithInstances2.png) | ![3](docs/images/rasterizer/sceneWithInstances3.png)

*Scene clipping.*
| Edge clipping | Near clipping |
| :---: | :---: |
| ![edgeClipping](docs/images/rasterizer/edgeClipping.png) | ![2](docs/images/rasterizer/nearClipping.png) |
## Build and Run

**Requirements**

- C++20 compiler (developed with GCC 13 on Ubuntu 24.04 under WSL2)
- CMake 3.21 or newer
- Ninja (for build presets)

On Ubuntu or Debian:

```bash
sudo apt install build-essential cmake ninja-build
```

**Build and render**

```bash
git clone https://github.com/Josiah-low/cpp-renderer.git
cd cpp-renderer
./run.sh
```

`run.sh` configures and builds a Release build, then runs the raytracer. The image is written to `out.ppm` in the project root. 

**Viewing the output**

The renderer outputs PPM files. I recommend using either a PPM viewer extension for VS Code, or just opening them with GIMP.

**Debug build**

```bash
cmake --preset debug
cmake --build --preset debug
./build/debug/raytracer
```

The debug build keeps `assert`s enabled, along with AddressSanitizer and UBSan. The release build compiles asserts out.

## Project Structure

```
.
├── CMakeLists.txt             build configuration
├── CMakePresets.json          debug and release presets
├── run.sh                     configures, builds and runs a renderer
├── docs/images/               renders used for this README
└── src/
    ├── core/                  shared math and image code
    │   ├── camera.h           camera position and rotation, viewport, projection, clipping planes
    │   ├── canvas.h           pixel buffer, putPixel, PPM output
    │   ├── color.h            0-255 color type and operations
    │   ├── mat3.h             3x3 matrices and rotation
    │   ├── mat4.h             4x4 transformation matrices
    │   ├── vec2.h             2D vector and operations
    │   ├── vec3.h             3D vector and operations
    │   └── vec4.h             homogeneous coordinates
    ├── rasterizer/
    │   ├── main.cpp           builds the scene, renders and saves the image
    │   ├── rasterizer.h       declarations for drawing and rendering functions
    │   ├── rasterizer.cpp     interpolation, lines, triangles, instance and scene rendering
    │   ├── clipping.h         clipping planes and camera-space geometry types
    │   ├── clipping.cpp       bounding sphere tests and triangle clipping
    │   ├── rasterizerScene.h  demo meshes and instances
    │   ├── instance.h         shared mesh plus scale, rotation and translation
    │   ├── mesh.h             vertices, indexed triangles and bounding sphere
    │   ├── tri2D.h            triangle made of three 2D vertices
    │   └── vertex2D.h         2D position and color
    └── raytracer/
        ├── main.cpp           builds the scene and loops over pixels
        ├── raytracer.h        declarations for ray tracing
        ├── raytracer.cpp      intersection, lighting, shadows, reflections
        ├── scene.h            spheres, lights, ambient light, background
        ├── sphere.h           sphere geometry and material properties
        └── light.h            point and directional lights and their color contribution
```
## Design Decisions

<div align="center">

### **<u>Raytracer</u>**

</div>


### Spheres have 3 color properties (`ambientColor`, `diffuseColor`, `specularColor`) instead of one `color`
 
Instead of defining a sphere's material by one color like the book, a sphere has 3 color members, each for the different terms. This allows for more interesting materials and follows more closely with Phong's illumination equation: `I = Ka * Ia + sum over each light q ( fatt * Kd * max(0, dot(L, N)) * Iq + fatt * Ks * pow(max(0, dot(R, V)), n)) * Iq )`.

### Light color is three floats stored as a `Vec3`, not the 0-255 `Color` type
 
Surface colors are 0-255 integers (`Color`), but light colors are stored as a `Vec3` of non-negative floats. (The book treats intensity as a single number, so this extends it to per-channel color). This prevents the multiplication of 0-255 `Color` channel values, which would clamp nearly everything to white. Lights are instead summed first and applied to the surface color once, which also allows for colored lights rather than the single value intensity lights that Gabriel Gambetta's book implements. The cost is a conversion between the two types at the end of shading.
 
### Polymorphic point and directional lights, with ambient light as a plain `Vec3`
 
`PointLight` and `DirectionalLight` are child structs that extend `Light`, and both override the method `pointToSurfaceInfo()` that returns the direction and distance from a given point. Ambient light has no position or direction, so it has no meaningful answer to that method, so making it a child of `Light` would not be ideal. It is a single `Vec3` in the scene instead, and its effect on a point's color is computed directly inside traceRay(). This also prevents users from adding multiple ambient lights to the scene, since there should only be one, unlike point and directional lights. 
 
### Epsilons are in world units
 
The book's pseudocode traces shadow rays along an unnormalized direction vector to a point light, with `tMax = 1`. Here, shadow rays and reflected rays use unit-length directions, so their `tMin` values are real distances, and a point light's shadow `tMax` is its actual distance from the point. This ensures that the specified epsilons for shadow rays and reflected rays are independent of the length of their direction vectors, allowing for more predictable intersection testing behavior. Camera rays are not normalized, so `t = 1` there intersects the viewport plane.

### Reflections blend instead of add
 
The final pixel color is `(1 - r) * localColor + r * reflectedColor` (with 0 <= `r` <= 1), so a reflective surface won't be brighter than its inputs. Recursion stops at a maximum depth or when a surface's `r` = 0.
 
### Scene is passed by `const` reference
 
Spheres, lights, ambient light and the background color live in one `Scene` struct instead of global variables, so that tracing functions all read from the same unmodified scene and have no hidden dependencies.

### Point lights have attenuation, unlike directional or ambient lights
 
Surface points further from a point light receive lower intensity. Directional lights do not take into account attenuation (and hence have a constant attenuation factor of 1), since they model light coming from an infinitely far source. Ambient lights also do not attenuate, since they are applied uniformly at every point.

### Camera transform order with `setPosition()` and `setRotation()`

Rotation is applied around the world origin before translation. Rotating first ensures the camera rotates locally in place rather than orbiting the world origin.

### `setRotation()` takes a rotation axis vector and an angle in degrees

Axis-angle representation in degrees for `setRotation()` is more intuitive to read and write than quaternions, rotation matrices, or radians. I considered using Euler angles instead but decided it was better to avoid gimbal lock issues.

### Shadow ray intersection tests use `hasIntersection()` instead of `closestIntersection()`

While both functions perform similar calculations, hasIntersection() returns a boolean immediately upon detecting the first valid intersection rather than iterating through every object in the scene. This allows the function to exit early and significantly reduces the number of solveQuadratic() calls required for shadow rays, improving average rendering performance. (This feature was suggested in the book as a performance optimization.)

<div align="center">

### **<u>Rasterizer</u>**

</div>

### `interpolate<T>()` is generic with a placeholder `d_type` type for its dependent variable parameters

`interpolate<T>()` uses `float` type for its independent variable parameters, but a placeholder type `d_type` for its dependent ones because it is used for both interpolation of coordinates (`float`s) and interpolation of colors (represented by `Vec3`s). Both operations use the same underlying logic and hence `interpolate<T>()` is made generic for more flexibility.

### Per-vertex colors instead of one color per triangle

The book gives each triangle a single base color and interpolates a brightness value (`h`) across it. Here, each `Vertex2D` carries its own position and color, and a `Tri2D` is three `Vertex2D`s. `drawShadedTriangle` interpolates the colors along the edges and across each scanline, which the book points out is possible for any per-vertex member. Vertex colors are stored as `Vec3` fractions between 0 and 1 and converted to 0-255 once at drawing time.

Solid fills with `drawFilledTrangle()` reuse the same scanline code with the vertex colors ignored, taking a color argument instead. The cost is that geometry-only uses of a triangle, such as wireframes, carry colors they don't use. Keeping the vertex as the unit that carries attributes also makes it easier to add depth and texture coordinates later.

### Vertex colors are float `Vec3` fractions, not the 0-255 `Color` type

`Vertex2D` stores its color as a `Vec3` with each channel a float between 0 and 1. `Color` (integer 0-255 channels) is used only for the final pixel when `putPixel()` is called. This reduces rounding errors that would otherwise accumulate during SCA. Each color is converted by `vec3ToColor`, which scales by 255, rounds to the nearest integer (truncating would make every channel slightly dark) and clamps. The tradeoff is that the project has two color representations, and because `Vec3` is also used for positions, the compiler can't differentiate one use for the other. In hindsight, I should have done the same for the raytracer by storing sphere colors as `Vec3`s instead of `Color`s, then converting only when a pixel is drawn, but that could be done in a future improvement. 

### Meshes use a shared vertex list and indexed triangles

A `Mesh` stores vertex positions once, and each triangle holds three indices into that list plus a single color, following the book. A cube is 8 vertices and 12 triangles, and each vertex is transformed and projected once and then reused by every triangle that references it, instead of 36 times. At draw time, each triangle builds three `Vertex2D`s from the projected positions and its own color, so the same scanline code can interpolate per-corner attributes.

Since vertices hold only a position, a shared corner can't have a different color on each face, so color lives on the triangle instead of the vertex.

### `Instance` transforms are applied in a fixed order: scale, rotate, translate

Each `Instance` transforms its `mesh`'s vertices by scaling first, then rotating, then translating, which is the order the book uses. Scaling first ensures the stretch happens along the mesh's own axes. Applying it after a rotation would stretch along the world axes and shear the shape. Translation comes last so the rotation happens while the object is still centered on its own origin, so it pivots in place instead of orbiting the world origin.

### Vertex coordinates are converted to homogeneous coordinates before transformation to canvas coordinates at draw time

Following the book, each vertex's position is converted to homogeneous coordinates when it needs to be rendered at draw time. This allows for the transformation matrices (`ModelMatrix`, `ProjectionMatrix`, and `CameraMatrix`) to be represented by 4x4 matrices, so they can easily be chain-multiplied to the vertex's position vector to obtain its final canvas position.

### Instance holds a `std::shared_ptr<const Mesh>`

Many instances can share one mesh, so the vertex and triangle data is stored once on the heap instead of once per instance. The pointer is to const so an instance can't modify shared data and change every other instance. I chose a `std::shared_ptr<const Mesh>` instead of a raw pointer to the `Mesh`, so that a `Mesh` stays alive as long as any instance uses it, without the scene having to manually manage `Mesh` lifetimes.

### Clipping returns `CameraSpaceGeometry` instead of an `Instance`

An `Instance` refers to a mesh in local space, along with the transforms that place it in world space. Clipping happens in camera space, so returning the result as an `Instance` would either break that assumption or require transforming the clipped vertices back to local space. Returning a separate `CameraSpaceGeometry` type avoids both downsides.

### All bounding sphere tests run before any triangle clipping

The book tests the bounding sphere and clips triangles one plane at a time. Here the sphere is first tested against all five planes. If it is fully outside any one of them, the instance must be outside the viewing frustum and is hence rejected before its vertices are transformed or any triangle is clipped. Otherwise, triangles are clipped only against the planes the sphere intersects.

### `BoundingSphere` belongs to `Mesh` instead of `Instance`

Each `Mesh` computes its bounding sphere once, on construction, and all instances sharing that mesh reuse it. At clipping time, the centre is transformed into camera space by the same matrix as the vertices, and the radius is multiplied by its instance's largest absolute scale factor. This avoids per-instance bounding sphere recomputation, which is a linear-time operation with respect to the instance's number of vertices. 

### Clipping planes are obtained from the camera's viewport

The book's clipping planes assume a 90° FOV to keep the math simple. Here, `Camera::getClippingPlanes()` computes the side plane normals using cross products of vectors from the camera to the viewport's edges. The planes therefore follow the viewport's width, height and distance, and stay correct whenever the FOV changes.

## Performance
**Work in progress**

## Status and Roadmap
 
**Done (raytracer):**
 
- [X] Attenuate point lights with distance (distance does not currently affect light intensities)
- [X] Split single color property into ambient, diffuse and specular material properties
- [X] Camera rotation
 
**Potential stretch goals:** more primitives (planes, triangles), transparency and refraction, texture mapping, a BVH for faster intersection testing, implementation for loading .obj objects, smooth shading.

**Now (rasterizer):** 
- [X] Draw lines
- [X] Draw triangle wireframes
- [X] Draw solid-colored triangles
- [X] Draw triangles with interpolated colors
- [X] Implement perspective projection
- [X] Draw 3D triangles
- [X] Create 3D scenes
- [X] Mesh instancing
- [X] Camera transforms
- [X] Clipping
- [ ] Hidden surface removal 
- [ ] Flat shading
- [ ] Gouraud shading
- [ ] Phong shading
- [ ] Texture mapping
- [ ] Bilinear filtering
- [ ] Mipmapping

## Credits

- [*Computer Graphics from Scratch*](https://gabrielgambetta.com/computer-graphics-from-scratch/) by Gabriel Gambetta