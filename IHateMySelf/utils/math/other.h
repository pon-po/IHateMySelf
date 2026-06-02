#pragma once
#include "../../defines.h"

inline bool w2s(Vector3 worldPos, Vector2& screen, int screenW, int screenH) {
    auto t1 = std::chrono::high_resolution_clock::now();

    Matrix4x4 v = global.viewMatrix;

    float w =
        v.m[0][3] * worldPos.x +
        v.m[1][3] * worldPos.y +
        v.m[2][3] * worldPos.z +
        v.m[3][3];

    if (w < 0.01) return false;

    float x =
        v.m[0][0] * worldPos.x +
        v.m[1][0] * worldPos.y +
        v.m[2][0] * worldPos.z +
        v.m[3][0];

    float y =
        v.m[0][1] * worldPos.x +
        v.m[1][1] * worldPos.y +
        v.m[2][1] * worldPos.z +
        v.m[3][1];

    screen.x = (screenW / 2) * (1 + x / w);
    screen.y = (screenH / 2) * (1 - y / w);
    return true;
}