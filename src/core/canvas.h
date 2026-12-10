#pragma once
#include <algorithm>
#include <cmath>
#include <fstream>
#include <vector>

struct Color {

  int r;
  int g;
  int b;

  Color(int r, int g, int b) {
    // clamp channels below 0 or above 255
    this->r = std::clamp(r, 0, 255);
    this->g = std::clamp(g, 0, 255);
    this->b = std::clamp(b, 0, 255);
  }

};

inline Color operator+(const Color p1, const Color p2) {
  return Color(p1.r + p2.r, p1.g + p2.g, p1.b + p2.b);
}

inline Color operator-(const Color p1, const Color p2) {
  return Color(p1.r - p2.r, p1.g - p2.g, p1.b - p2.b);
}

// multiplies channels pairwise
inline Color operator*(const Color p1, const Color p2) {
  return Color(p1.r * p2.r, p1.g * p2.g, p1.b * p2.b);
}

// returns new Color scaled by factor, leaving target Color unchanged
inline Color operator*(float factor, Color p) {
  return Color(factor * p.r, factor * p.g, factor * p.b);
}

// returns new Color scaled by factor, leaving target Color unchanged
inline Color operator*(Color p, float factor) {
    return factor * p;
}

struct Canvas {

  int w;
  int h;
  std::vector<Color> pixels;

  Canvas(int w, int h) {
    this->w = w;
    this->h = h;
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
};