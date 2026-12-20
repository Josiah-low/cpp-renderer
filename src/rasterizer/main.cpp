#include "core/camera.h"
#include "core/canvas.h"
#include "core/vec3.h"
#include "rasterizer.h"
#include "rasterizer/tri2D.h"
#include "rasterizer/vertex3D.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(1024, 1024);
  Camera camera;

  Vec3 red(0.86f, 0.20f, 0.20f);
  Vec3 green(0.20f, 0.71f, 0.31f);
  Vec3 blue(0.24f, 0.35f, 0.86f);
  Vec3 black(0.0f, 0.0f, 0.0f);

  // Vertex3D v1(-2+2-0.5, -0.5-1+2.5, 5, black);
  // Vertex3D v2(-2+2-0.5, 0.5-1+2.5, 5, black);
  // Vertex3D v3(-1+2-0.5, 0.5-1+2.5, 5, black);
  // Vertex3D v4(-1+2-0.5, -0.5-1+2.5, 5, black);

  // Vertex3D v5(-2+2-0.5, -0.5-1+2.5, 6, black);
  // Vertex3D v6(-2+2-0.5, 0.5-1+2.5, 6, black);
  // Vertex3D v7(-1+2-0.5, 0.5-1+2.5, 6, black);
  // Vertex3D v8(-1+2-0.5, -0.5-1+2.5, 6, black);

  // // front face
  // drawLine(canvas, camera.project(canvas, v1), camera.project(canvas, v2),
  // blue); drawLine(canvas, camera.project(canvas, v2), camera.project(canvas,
  // v3), blue); drawLine(canvas, camera.project(canvas, v3),
  // camera.project(canvas, v4), blue); drawLine(canvas, camera.project(canvas,
  // v4), camera.project(canvas, v1), blue);

  // // back face
  // drawLine(canvas, camera.project(canvas, v5), camera.project(canvas, v6),
  // red); drawLine(canvas, camera.project(canvas, v6), camera.project(canvas,
  // v7), red); drawLine(canvas, camera.project(canvas, v7),
  // camera.project(canvas, v8), red); drawLine(canvas, camera.project(canvas,
  // v8), camera.project(canvas, v5), red);

  // // edges b/w faces
  // drawLine(canvas, camera.project(canvas, v1), camera.project(canvas, v5),
  // green); drawLine(canvas, camera.project(canvas, v2), camera.project(canvas,
  // v6), green); drawLine(canvas, camera.project(canvas, v3),
  // camera.project(canvas, v7), green); drawLine(canvas, camera.project(canvas,
  // v4), camera.project(canvas, v8), green);

  Tri2D triRed(-420.0f, -300.0f, Vec3(1.00f, 0.28f, 0.34f), 60.0f, -380.0f,
               Vec3(0.45f, 0.08f, 0.28f), -150.0f, 200.0f,
               Vec3(1.00f, 0.65f, 0.25f));

  Tri2D triGreen(-100.0f, -330.0f, Vec3(0.18f, 0.90f, 0.55f), 430.0f, -250.0f,
                 Vec3(0.04f, 0.32f, 0.38f), 180.0f, 350.0f,
                 Vec3(0.65f, 0.95f, 0.30f));

  Tri2D triBlue(-300.0f, 100.0f, Vec3(0.15f, 0.65f, 1.00f), 350.0f, 60.0f,
                Vec3(0.12f, 0.08f, 0.45f), -20.0f, 440.0f,
                Vec3(0.55f, 0.30f, 0.95f));

  drawShadedTriangle(canvas, triRed);
  drawWireframeTriangle(canvas, triRed, black);
  drawShadedTriangle(canvas, triGreen);
  drawWireframeTriangle(canvas, triGreen, black);
  drawShadedTriangle(canvas, triBlue);
  drawWireframeTriangle(canvas, triBlue, black);

  // Vec3 red(1.0f, 0.0f, 0.0f);
  // Vec3 green(0.0f, 1.0f, 0.0f);
  // Vec3 blue(0.0f, 0.0f, 1.0f);
  // Vec3 black(0.0f, 0.0f, 0.0f);

  // Tri2D testTri(-420.0f, -300.0f, red, 420.0f, -380.0f, green, 0.0f, 420.0f,
  //               blue);
  // drawShadedTriangle(canvas, testTri);
  // drawWireframeTriangle(canvas, testTri, black);

  canvas.save("testing.ppm");
}
