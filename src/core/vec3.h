#include <iostream>
#include <cassert>
#include <cmath>

struct Vec3;
float dot(Vec3 v1, Vec3 v2);

struct Vec3 {

    float x;
    float y;
    float z;

    Vec3(float x, float y, float z) {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    Vec3 operator+(Vec3 other) const {
        return Vec3(this->x + other.x, this->y + other.y, this->z + other.z); 
    }

    Vec3 operator-(Vec3 other) const {
        return Vec3(this->x - other.x, this->y - other.y, this->z - other.z); 
    }

    // multiplies channels pairwise
    Vec3 operator*(Vec3 other) const {
        return Vec3(this->x * other.x, this->y * other.y, this->z * other.z);       
    }

    // divides channels pairwise
    Vec3 operator/(Vec3 other) const {
        return Vec3(this->x / other.x, this->y / other.y, this->z / other.z);       
    }

    float operator[](int index) {
        assert(index >= 0 && index < 3);
        switch(index) {
            case 0:
                return this->x;
            case 1:
                return this->y;
            default:
                return this->z;
            }
    }

    float length() const {
        float dotProd = dot(*this, *this);
        return sqrtf(dotProd);
    }

};

inline float dot(Vec3 v1, Vec3 v2) {
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}