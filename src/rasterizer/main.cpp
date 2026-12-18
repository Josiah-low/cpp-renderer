#include "../core/color.h"
#include "../core/vec2.h"
#include "core/canvas.h"
#include "rasterizer/tri2D.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

std::vector<float> interpolate(float i0, float i1, float d0, float d1);

void drawLine(Canvas &canvas, Vec2 P0, Vec2 P1, const Color &color);

void drawTri2D(Canvas &canvas, const Tri2D &tri, const Color &color);

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(100, 100);

  Color black(0, 0, 0);

  //   drawLine(canvas, Vec2(25, -45), Vec2(30, 40), black);
  //   drawLine(canvas, Vec2(-30, -5), Vec2(40, 10), black);
  //   drawLine(canvas, Vec2(-30, -30), Vec2(30, 30), black);

  drawTri2D(canvas, Tri2D(0.0f, 0.0f, 5.0f, 5.0f, 0.0f, -10.0f), black);
  canvas.save("testing.ppm");
}

// i = indept var, d = dept var. Dept var is chosen to be the one that changes
// more than indept var. e.g. if dy > dx, then i = y and d = x.
// i0 <= i1.
std::vector<float> interpolate(float i0, float i1, float d0, float d1) {
  std::vector<float> results;
  if (i0 == i1) {
    results.push_back(d0);
  } else {
    float m = (d1 - d0) / (i1 - i0);
    float d = d0;
    for (int i = i0; i <= i1; i++) {
      results.push_back(d);
      d += m;
    }
  }
  return results;
}

// don't pass points by reference, if not will possibly mutate the original
// arguments passed. And need to possibly mutate the arguments due to
// swapVec2().
void drawLine(Canvas &canvas, Vec2 P0, Vec2 P1, const Color &color) {
  if (std::abs(P1.x - P0.x) > std::abs(P1.y - P0.y)) {
    // line is more horizontal than vertical
    if (P0.x > P1.x) {
      // make sure P0 is to the left of P1
      swapVec2(P0, P1);
    }
    std::vector<float> ys = interpolate(P0.x, P1.x, P0.y, P1.y);
    for (int x = P0.x; x <= P1.x; x++) {
      canvas.putPixel(x, std::round(ys.at(x - P0.x)), color);
    }
  } else {
    // line is more vertical than horizontal
    if (P0.y > P1.y) {
      // make sure P0 is below P1
      swapVec2(P0, P1);
    }
    std::vector<float> xs = interpolate(P0.y, P1.y, P0.x, P1.x);
    for (int y = P0.y; y <= P1.y; y++) {
      canvas.putPixel(std::round(xs.at(y - P0.y)), y, color);
    }
  }
}

void drawTri2DWireframe(Canvas &canvas, const Tri2D &tri, const Color &color) {
  drawLine(canvas, tri.P0, tri.P1, color);
  drawLine(canvas, tri.P1, tri.P2, color);
  drawLine(canvas, tri.P2, tri.P0, color);
}
