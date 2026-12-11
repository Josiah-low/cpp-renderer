#include "core/canvas.h" 
#include "core/color.h"
#include "core/vec3.h"
#include "core/sphere.h"
#include <cmath>

Color traceRay(const Vec3 v1, const Vec3 v2, float tMin, float tMax);
Sphere s1 = Sphere(2.0f,3.0f,5.0f,0.5f,1.0f,0.0f,0.0f);
Sphere s2 = Sphere(-1.0f,-1.0f,3.0f,1.0f,0.0f,1.0f,0.0f);
Sphere s3 = Sphere(2.0f,2.0f,8.0f,2.0f,0,0,1);
Sphere spheres[3] = {s1, s2, s3};

int main() {
    // std::ofstream out("out.ppm");
    // out << "P3\n256 256\n255\n";
    // for (int y = 0; y < 256; ++y)
    //     for (int x = 0; x < 256; ++x)
    //         out << x << ' ' << y << " 128\n";
    Canvas canvas(2, 2);
    canvas.putPixel(-1, 0, {255, 0, 0});
    canvas.putPixel(-1, -1, {0, 255, 0});
    canvas.putPixel(0, -1, {0, 0, 255}); 
    canvas.save("out.ppm");
}

// solves a quadratic equation in the form of ax^2 + bx + c = 0
const std::vector<float> solveQuadratic(float a, float b, float c, float d) {
    std::vector<float> roots;

    float discriminant = (b * b) - (4 * (a * c));
    
    if (discriminant < 0) {
        return roots;
    }
    
    float root1 = (-b + sqrtf(discriminant)) / (2 * a);
    float root2 = (-b - sqrtf(discriminant)) / (2 * a);

    if (discriminant == 0) {
        roots.push_back(root1);
        return roots;
    }

    // discriminant > 0, push both roots (smaller in front, larger behind)
    roots.push_back(std::min(root1, root2));
    roots.push_back(std::max(root1, root2));    
    return roots;
}

Color traceRay(const Vec3 v1, const Vec3 v2, float tMin, float tMax) {
    float tClosest = INFINITY;

}