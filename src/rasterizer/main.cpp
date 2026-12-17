#include "../core/color.h"
#include "../core/vec2.h"
#include "core/canvas.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

std::vector<float> interpolate(float i0, float i1, float d0, float d1);
void drawLine(Canvas &canvas, Vec2 P0, Vec2 P1, const Color &color);

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(100, 100);

  Color black(0, 0, 0);

  drawLine(canvas, Vec2(25, -45), Vec2(30, 40), black);
  drawLine(canvas, Vec2(-30, -5), Vec2(40, 10), black);
  drawLine(canvas, Vec2(-30, -30), Vec2(30, 30), black);

  canvas.save("rasterizerOut.ppm");
}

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

// don't pass points by value, if not will possibly mutate them. And need to
// possibly mutate the arguments due to swapVec2()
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
