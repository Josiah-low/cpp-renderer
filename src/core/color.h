#pragma once

#include "core/vec3.h"
#include <algorithm>
#include <cmath>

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

inline Color operator+(const Color &p1, const Color &p2) {
  return Color(p1.r + p2.r, p1.g + p2.g, p1.b + p2.b);
}

inline Color operator-(const Color &p1, const Color &p2) {
  return Color(p1.r - p2.r, p1.g - p2.g, p1.b - p2.b);
}

// multiplies channels pairwise
inline Color operator*(const Color &p1, const Color &p2) {
  return Color(p1.r * p2.r, p1.g * p2.g, p1.b * p2.b);
}

// helper method that turns a float into an int in [0, 255] with rounding
inline int toChannel(float value) {
  return static_cast<int>(std::lround(std::clamp(value, 0.0f, 255.0f)));
}

// returns new Color scaled by factor, leaving target Color unchanged
inline Color operator*(float factor, const Color &p) {
  return Color(toChannel(factor * p.r), toChannel(factor * p.g),
               toChannel(factor * p.b));
}

// returns new Color scaled by factor, leaving target Color unchanged
inline Color operator*(const Color &p, float factor) { return factor * p; }

// scales Color channelwise with a vector
inline Color operator*(const Color &p, const Vec3 &v) {
  return Color(toChannel(p.r * v.x), toChannel(p.g * v.y),
               toChannel(p.b * v.z));
}

// scales Color channelwise with a vector
inline Color operator*(const Vec3 &v, const Color &p) { return p * v; }

// converts Vec3 with 0-1 xyz values into Color with 0-255 RGB channels
inline Color vec3ToColor(const Vec3 &v) {
  return Color(std::lround(v.x * 255), std::lround(v.y * 255),
               std::lround(v.z * 255));
}