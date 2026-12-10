#pragma once
#include <iostream>
#include <cassert>
#include <cmath>

struct Vec3 {

    float x;
    float y;
    float z;

    Vec3(float x, float y, float z) {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    float& operator[](int index) {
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

    // read-only
    float operator[](int index) const {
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

    // negates channels
    Vec3 operator-() const {
        return Vec3(-this->x, -this->y, -this->z);
    }

    float length() const;

    void normalize() {
        float len = this->length();
        // stops 0 division (cannot normalize 0 vectors)
        assert(len > 0);
        this->x = this->x / len;
        this->y = this->y / len;
        this->z = this->z / len;
    }

    Vec3 cross(const Vec3 other) const {
        float x = this->y * other.z - this->z * other.y;
        float y = this->z * other.x - this->x * other.z;
        float z = this->x * other.y - this->y * other.x;
        return Vec3(x, y, z);
    }

};

inline Vec3 operator+(const Vec3 v1, const Vec3 v2) {
    return Vec3(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z); 
}

inline Vec3 operator-(const Vec3 v1, const Vec3 v2) {
    return Vec3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z); 
}

// multiplies channels pairwise
inline Vec3 operator*(const Vec3 v1, const Vec3 v2) {
    return Vec3(v1.x * v2.x, v1.y * v2.y, v1.z * v2.z); 
}

// divides channels pairwise
inline Vec3 operator/(const Vec3 v1, const Vec3 v2) {
    return Vec3(v1.x / v2.x, v1.y / v2.y, v1.z / v2.z); 
}

inline float dot(const Vec3 v1, const Vec3 v2) {
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

inline float Vec3::length() const {
    return sqrtf(dot(*this, *this));
}