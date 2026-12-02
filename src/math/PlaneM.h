//
// Created by zykov on 11/15/2026.
//

#ifndef MAXENGINE_PLANEM_H
#define MAXENGINE_PLANEM_H

#include "Vector3.h"

struct PlaneM {
    Vector3 normal;
    float distance{};

    void Normalize() {
        distance /= normal.Length();
        normal = normal.Normalize();
    }
};


#endif //MAXENGINE_PLANEM_H
