#include "../core/color.h"
#include "../core/vec2.h"
#include "core/canvas.h"

#include <cmath>
#include <iostream>
#include <utility>

void drawLine(Canvas &canvas, const Vec2 &P0, const Vec2 &P1,
              const Color &color);

void swapVec2(Vec2 &P0, Vec2 &P1);

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(100, 100);

  Color black(0, 0, 0);

//   drawLine(canvas, Vec2(25, 50), Vec2(-25, -25), black);

    Vec2 P0 = Vec2(25, 50);
    Vec2 P1 = Vec2(-25, -25);
    std::cout << "Before swap" << std::endl;
    std::cout << "P0: " << P0.x << ' ' << P0.y << std::endl;
    std::cout << "P1: " << P1.x << ' ' << P1.y << std::endl;

    swapVec2(P0, P1);
    std::cout << "After swap" << std::endl;
    std::cout << "P0: " << P0.x << ' ' << P0.y << std::endl;
    std::cout << "P1: " << P1.x << ' ' << P1.y << std::endl;

  canvas.save("rasterizerOut.ppm");
}

void swapVec2(Vec2 &P0, Vec2 &P1) {
  Vec2 temp = P0;
  P0 = P1;
  P1 = temp;
}

void drawLine(Canvas &canvas, const Vec2 &P0, const Vec2 &P1,
              const Color &color) {
  if (P0.x <= P1.x) {
  }
  float m = (P1.y - P0.y) / (P1.x - P0.x);
  float y = P0.y;
  for (int x = P0.x; x <= P1.x; x++) {
    canvas.putPixel(x, std::round(y), color);
    y += m;
  }
}
