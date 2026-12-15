#include "../core/canvas.h"
#include "../core/color.h"
#include "../core/vec3.h"
#include "camera.h"
#include "core/mat3.h"
#include "raytracer.h"
#include "scene.h"

#include <cmath>

int main() {
  Scene scene = buildDemoScene();
  Camera camera;
  // camera.position = Vec3(-0.5f, -0.5f, 1.5f); // testing if changing camera
  // position works
  Canvas canvas(1024, 1024);

  Mat3 cameraRotationMatrix = getRotationMat3(0.0f, 0.0f, 1.0f, 90.0f);

  for (int y = canvas.minY; y <= canvas.maxY; y++) {
    for (int x = canvas.minX; x <= canvas.maxX; x++) {
      Vec3 pixelCoordsInWorldSpace =
          cameraRotationMatrix * camera.canvasToViewport(canvas, x, y);
      Color pixelColor =
          traceRay(scene, camera.position, pixelCoordsInWorldSpace,
                   CAMERA_RAY_T_MIN, INFINITY, RECURSION_MAX_DEPTH);
      canvas.putPixel(x, y, pixelColor);
    }
  }

  canvas.save("testRotation.ppm");
}