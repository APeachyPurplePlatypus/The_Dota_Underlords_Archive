#include "source2/mathlib_types.h"

// src: guess - 2D counterpart of Hermite_Spline3D at server.dll:0xb8b530.
void Hermite_Spline2D(const Vector2D& p0, const Vector2D& p1, const Vector2D& d0,
                      const Vector2D& d1, float t, Vector2D& output) {
    const float tSqr = t * t;
    const float tCube = tSqr * t;
    const float b1 = 2.0f * tCube - 3.0f * tSqr + 1.0f;
    const float b2 = 1.0f - b1;
    const float b3 = tCube - 2.0f * tSqr + t;
    const float b4 = tCube - tSqr;

    const Vector2D start = { p0.x * b1, p0.y * b1 };
    output.x = start.x;
    output.y = start.y;
    output.x += p1.x * b2;
    output.y += p1.y * b2;
    output.x += d0.x * b3;
    output.y += d0.y * b3;
    output.x += d1.x * b4;
    output.y += d1.y * b4;
}
