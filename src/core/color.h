#pragma once
#include <cmath>
#include <algorithm>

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
