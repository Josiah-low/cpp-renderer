#include "vec3.h"
#include "color.h"
#include <cassert>

struct Sphere {

    Vec3 centre;
    float radius;
    Color color;

    Sphere(const Vec3& centre, float radius, const Color& color)
        : centre(centre), radius(radius), color(color) {
            assert(radius > 0.0f);
        }

    Sphere(float x, float y, float z, float radius, const Color& color)
        : centre(Vec3(x, y, z)), radius(radius), color(color) {
            assert(radius > 0.0f);
        }

    Sphere(float x, float y, float z, float radius, float r, float g, float b)
        : centre(Vec3(x, y, z)), radius(radius), color(Color(r, g, b)) {
            assert(radius > 0.0f);
        }        

    Sphere(const Vec3& centre, float radius, float r, float g, float b)
        : centre(centre), radius(radius), color(Color(r, g, b)) {
            assert(radius > 0.0f);
        }        
        
};