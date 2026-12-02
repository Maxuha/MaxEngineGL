//
// Created by zykov on 3/15/2026.
//

#ifndef MAXENGINE_VECTOR_H
#define MAXENGINE_VECTOR_H


class Vector3 {
public:
    Vector3();

    Vector3(float x, float y, float z);

    float x{}, y{}, z{};

    static Vector3 Zero();

    static Vector3 One();

    static Vector3 Up();

    static Vector3 Right();

    static Vector3 Forward();

    Vector3 operator-() const;

    Vector3 operator-(const Vector3 &v) const;

    Vector3 operator+(const Vector3 &v) const;

    Vector3 operator*(float value) const;

    Vector3 operator/(float value) const;

    Vector3 operator+=(const Vector3 &v);

    Vector3 operator-=(const Vector3 &v);

    Vector3 operator*=(const Vector3 &v);

    Vector3 operator/=(const Vector3 &v);

    friend bool operator==(const Vector3 &v1, const Vector3 &v2) {
        return v1.x == v2.x && v1.y == v2.y && v1.z == v2.z;
    }

    friend std::ostream & operator<<(std::ostream &os, const Vector3 &vector);

    float Length() const;

    Vector3 Normalize();

    bool operator<(const Vector3 & min) const;

    bool operator>(const Vector3 & min) const;

    int operator+(float distance) const;

    static Vector3 CrossProduct(const Vector3 &a, const Vector3 &b);

    static float DotProduct(const Vector3 &a, const Vector3 &b);

};


#endif //MAXENGINE_VECTOR_H