#include "../core/color.h"
#include "../core/vec2.h"
#include "core/canvas.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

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

// don't pass points by value, if not will possibly mutate them. And need to
// possibly mutate the arguments due to swapVec2()
void drawLine(Canvas &canvas, Vec2 P0, Vec2 P1, const Color &color) {
  float dx = P1.x - P0.x;
  float dy = P1.y - P0.y;
  if (std::abs(dx) > std::abs(dy)) {
    // line is more horizontal than vertical
    if (P0.x > P1.x) {
      swapVec2(P0, P1);
    }
    float m = (P1.y - P0.y) / (P1.x - P0.x);
    float y = P0.y;
    for (int x = P0.x; x <= P1.x; x++) {
      canvas.putPixel(x, std::round(y), color);
      y += m;
    }
  } else {
    // line is more vertical than horizontal
    if (P0.y > P1.y) {
      swapVec2(P0, P1);
    }
    float m = (P1.x - P0.x) / (P1.y - P0.y);
    float x = P0.x;
    for (int y = P0.y; y <= P1.y; y++) {
      canvas.putPixel(std::round(x), y, color);
      x += m;
    }
  }
}
