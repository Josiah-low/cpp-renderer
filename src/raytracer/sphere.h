#pragma once
#include "../core/vec3.h"
#include "../core/color.h"
#include <cassert>

inline constexpr float MATTE = -1.0f;

struct Sphere {

    Vec3 centre;
    float radius;
    Color color;

    // MATTE if non-specular
    float shininess = MATTE;
    
    Sphere(const Vec3& centre, float radius, const Color& color, float shininess)
        : centre(centre), radius(radius), color(color), shininess((shininess)) {
            assert(radius > 0.0f);
            assert(shininess > 0.0f || shininess == -1.0f);
        }

    Sphere(float x, float y, float z, float radius, const Color& color, float shininess)
        : Sphere(Vec3(x, y, z), radius, color, shininess) {}

    Sphere(float x, float y, float z, float radius, int r, int g, int b, float shininess)
        : Sphere(Vec3(x, y, z), radius, Color(r, g, b), shininess) {}

    Sphere(const Vec3& centre, float radius, int r, int g, int b, float shininess)
        : Sphere(centre, radius, Color(r, g, b), shininess) {}

};