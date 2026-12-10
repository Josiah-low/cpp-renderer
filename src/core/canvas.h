#pragma once
#include "color.h"
#include "vec3.h"
#include <cmath>
#include <fstream>
#include <vector>

struct Canvas {

  int w;
  int h;
  int minX, maxX;
  int minY, maxY;
  std::vector<Color> pixels;

  Canvas(int w, int h) {
    this->w = w;
    this->h = h;

    this->minX = -w / 2;
    this->maxX = (w / 2) - 1;
    this->minY = -h / 2;
    this->maxY = (h / 2) - 1;

    int numPixels = w * h;

    Color white(255, 255, 255);

    for (int i = 0; i < numPixels; i++) {
      pixels.push_back(white);
    }
  }

  void putPixel(int x, int y, const Color color) {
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

  // returns the position vector of the specified canvas pixel in 3D space (on the viewport)
  Vec3 toViewport(float x, float y) {
    // viewport parameters defined here, for now it's a 1x1 square that is 1
    // unit directly in front of the camera
    float vW = 1.0f;
    float vH = 1.0f;
    float d = 1.0f;

    return Vec3(x * (vW / this->w), y * (vH / this->h), d);
  }

};