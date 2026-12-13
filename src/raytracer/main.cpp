#include "../core/canvas.h"
#include "../core/color.h"
#include "../core/vec3.h"
#include "camera.h"
#include "raytracer.h"
#include "scene.h"

#include <cmath>

// build demo scene with 6 spheres, 2 directional lights, 1 point light, and
// default ambient light and background color

int main() {
  Scene scene = buildDemoScene();
  Camera camera;
  // camera.position = Vec3(-0.5f, -0.5f, 1.5f); // testing if changing camera position works
  // camera.viewportW = 2.0f;
  // camera.viewportD = 0.5f;
  // Canvas canvas(2048, 1024);
  Canvas canvas(512, 512);

  for (int y = canvas.minY; y <= canvas.maxY; y++) {
    for (int x = canvas.minX; x <= canvas.maxX; x++) {
      Vec3 pixelCoordsInWorldSpace = camera.canvasToViewport(canvas, x, y);
      Color pixelColor =
          traceRay(scene, camera.position, pixelCoordsInWorldSpace, CAMERA_RAY_T_MIN,
                   INFINITY, RECURSION_MAX_DEPTH);
      canvas.putPixel(x, y, pixelColor);
    }
  }

  canvas.save("out.ppm");
}