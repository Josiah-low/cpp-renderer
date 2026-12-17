#include "../core/color.h"
#include "../core/vec2.h"
#include "core/canvas.h"

#include <cmath>
#include <iostream>

void drawLine(Canvas &canvas, const Vec2 &P0, const Vec2 &P1,
              const Color &color);

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(100, 100);

  Color black(0, 0, 0);

  drawLine(canvas, Vec2(25, 50), Vec2(-25, -25), black);

  canvas.save("rasterizerOut.ppm");
}

void drawLine(Canvas &canvas, Vec2 &P0, Vec2 &P1, const Color &color) {
  if (P0.x <= P1.x) {
    swapVec2(P0, P1);
  }
  float m = (P1.y - P0.y) / (P1.x - P0.x);
  float y = P0.y;
  for (int x = P0.x; x <= P1.x; x++) {
    canvas.putPixel(x, std::round(y), color);
    y += m;
  }
}
