//
// Created by zykov on 3/15/2026.
//

#include <cmath>

Vector3::Vector3() {
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
}

Vector3::Vector3(const float x, const float y, const float z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

Vector3 Vector3::Zero() {
    return Vector3(0.0f, 0.0f, 0.0f);
}

Vector3 Vector3::One() {
    return Vector3(1.0f, 1.0f, 1.0f);
}

Vector3 Vector3::Up() {
    return Vector3(0.0f, 1.0f, 0.0f);
}

Vector3 Vector3::Right() {
    return Vector3(1.0f, 0.0f, 0.0f);
}

Vector3 Vector3::Forward() {
    return Vector3(0.0f, 0.0f, 1.0f);
}

Vector3 Vector3::operator-() const {
    return Vector3(-x, -y, -z);
}

Vector3 Vector3::operator-(const Vector3 &v) const {
    return Vector3(x - v.x, y - v.y, z - v.z);
}

Vector3 Vector3::operator+(const Vector3 &v) const {
    return Vector3(x + v.x, y + v.y, z + v.z);
}

Vector3 Vector3::operator*(const float value) const {
    return Vector3(x * value, y * value, z * value);
}

Vector3 Vector3::operator/(const float value) const {
    return Vector3(x / value, y / value, z / value);
}

Vector3 Vector3::operator+=(const Vector3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
}

Vector3 Vector3::operator-=(const Vector3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
}

Vector3 Vector3::operator*=(const Vector3 &v) {
    x *= v.x;
    y *= v.y;
    z *= v.z;
    return *this;
}

Vector3 Vector3::operator/=(const Vector3 &v) {
    x /= v.x;
    y /= v.y;
    z /= v.z;
    return *this;
}

std::ostream & operator<<(std::ostream &os, const Vector3 &vector) {
    os << "(" << vector.x << ";" << vector.y << ";" << vector.z << ")";
    return os;
}

float Vector3::Length() const {
    return std::sqrt(x * x + y * y + z * z);
}

Vector3 Vector3::Normalize() {
    // if length == 0, vector can't be normalized
    if (const float length = Length(); length != 0.0f) {
        x /= length;
        y /= length;
        z /= length;
    }

    return *this;
}

bool Vector3::operator<(const Vector3 &min) const {
    return x < min.x && y < min.y && z < min.z;
}

bool Vector3::operator>(const Vector3 &min) const {
    return x > min.x && y > min.y && z > min.z;
}

int Vector3::operator+(const float distance) const {
    return static_cast<int>(x + distance);
}

Vector3 Vector3::CrossProduct(const Vector3 &a, const Vector3 &b) {
    return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

float Vector3::DotProduct(const Vector3 &a, const Vector3 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
