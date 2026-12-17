#include "../core/camera.h"
#include "../core/canvas.h"
#include "../core/color.h"
#include "../core/vec3.h"
#include "raytracer.h"
#include "scene.h"

#include <cmath>
#include <iostream>

int main() {
  std::cout << "Running raytracer" << std::endl;

  Scene scene = buildDemoScene();
  Camera camera;
  camera.setPosition(2.0f, 0.0f, 15.0f);
  camera.setRotation(0.0f, 1.0f, 0.0f, 190.0f);
  Canvas canvas(1024, 1024);

  for (int y = canvas.minY; y <= canvas.maxY; y++) {
    for (int x = canvas.minX; x <= canvas.maxX; x++) {
      Vec3 pixelCoordsRelativeToCameraPosition =
          camera.canvasToViewport(canvas, x, y);
      Color pixelColor =
          traceRay(scene, camera.position, pixelCoordsRelativeToCameraPosition,
                   CAMERA_RAY_T_MIN, INFINITY, RECURSION_MAX_DEPTH);
      canvas.putPixel(x, y, pixelColor);
    }
  }

  canvas.save("3.ppm");
}