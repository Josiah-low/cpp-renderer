#pragma once

#include "core/color.h"

#include <cmath>
#include <fstream>
#include <vector>

struct Canvas {

  int w;
  int h;
  int minX, maxX;
  int minY, maxY;

  // stores color to be rendered for each pixel
  std::vector<Color> pixels;

  // stores 1/z value of point closest to viewport plane for each
  // pixel. all initialised to 0 (z = inf at first, and 1/inf = 0)
  std::vector<float> depthBuffer;

  Canvas(int w, int h) {
    this->w = w;
    this->h = h;

    this->minX = -w / 2;
    this->maxX = (w / 2) - 1;
    this->minY = -h / 2;
    this->maxY = (h / 2) - 1;

    int numPixels = w * h;

    Color white(255, 255, 255);

    pixels.reserve(numPixels);
    depthBuffer.reserve(numPixels);

    for (int i = 0; i < numPixels; i++) {
      pixels.push_back(white);
      depthBuffer.push_back(0.0f);
    }
  }

  void putPixel(int x, int y, const Color &color) {
    int col = (w / 2) + x;
    int row = (h / 2) - 1 - y;
    // pixel off screen
    bool outOfRange = (col < 0) || (col >= w) || (row < 0) || (row >= h);
    // only place pixel if it's not off screen
    if (!outOfRange) {
      pixels.at(row * w + col) = color;
    }
  }

  void save(const char *path) const {
    std::ofstream out(path);
    out << "P3\n" << w << ' ' << h << "\n255\n";
    for (Color p : pixels) {
      out << p.r << ' ' << p.g << ' ' << p.b << '\n';
    }
  }
};