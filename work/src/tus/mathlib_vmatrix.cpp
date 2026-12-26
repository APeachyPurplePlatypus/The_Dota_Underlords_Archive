// Source 2 mathlib VMatrix projection and interpolation utilities.
// src: public/mathlib/vmatrix.h, mathlib/vmatrix.cpp, mathlib/mathlib_base.cpp;
//      client.dll:0xadc8c0 (CosineInterpolate, 57 B), client.dll:0xade040 (MatrixBuildOrtho, 229 B).
// Canonical recipe: 14.29.30037 --profile valve -- /fp:fast.

#include "source2/mathlib_vmatrix.h"

float CosineInterpolate(float x) {
    return (1.0f - V_cosf(static_cast<float>(static_cast<double>(x) * 3.141592653589793))) * 0.5f;
}

void MatrixBuildOrtho(VMatrix& dst, double left, double top, double right, double bottom, double zNear, double zFar) {
    dst.m[0][0] = 2.0f / static_cast<float>(right - left);
    dst.m[0][1] = 0.0f;
    dst.m[0][2] = 0.0f;
    dst.m[0][3] = static_cast<float>((left + right) / (left - right));

    dst.m[1][0] = 0.0f;
    dst.m[1][1] = 2.0f / static_cast<float>(bottom - top);
    dst.m[1][2] = 0.0f;
    dst.m[1][3] = static_cast<float>((top + bottom) / (top - bottom));

    dst.m[2][0] = 0.0f;
    dst.m[2][1] = 0.0f;
    dst.m[2][2] = 1.0f / static_cast<float>(zFar - zNear);
    dst.m[2][3] = static_cast<float>(zNear / (zNear - zFar));

    dst.m[3][0] = 0.0f;
    dst.m[3][1] = 0.0f;
    dst.m[3][2] = 0.0f;
    dst.m[3][3] = 1.0f;
}
