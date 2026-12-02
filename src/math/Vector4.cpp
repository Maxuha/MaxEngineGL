//
// Created by zykov on 4/9/2026.
//

#include "Vector4.h"

Vector4::Vector4() {
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 0.0f;
}

float Vector4::DotProduct(const Vector4 &v1, const Vector4 &v2) {
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z + v1.w * v2.w;
}

Vector4 Vector4::operator*(const float value) const {
    return Vector4(x * value, y * value, z * value, w * value);
}

Vector4 Vector4::operator+(const Vector4 &vector4) const {
    return Vector4(x + vector4.x, y + vector4.y, z + vector4.z, w + vector4.w);
}

Vector4 Vector4::operator-(const Vector4 &vector4) const {
    return Vector4(x - vector4.x, y - vector4.y, z - vector4.z, w - vector4.w);
}

Vector4 Vector4::operator/(const float k) const {
    return Vector4(x / k, y / k, z / k, w / k);
}

float Vector4::Length() {
    return std::sqrt(x * x + y * y + z * z + w * w);
}

Vector4 Vector4::Normalize() {
    if (const float length = Length(); length != 0.0f) {
        x /= length;
        y /= length;
        z /= length;
        w /= length;
    }

    return *this;
}

std::ostream & operator<<(std::ostream &os, const Vector4 &vector) {
    os << "(" << vector.x << ";" << vector.y << ";" << vector.z << ";" << vector.w << ")";
    return os;
}
