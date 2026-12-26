// src: FUN_c65110 (client.dll); concentric square-to-disk mapping (unit square -> unit disk) built on tier0 V_sincosf
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama/tier1 area)
#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>

// src: RTTI Vector2D (public/mathlib/vector2d.h); declared here because the shared mathlib_types.h Vector2D is a trivial aggregate
struct Vector2D {
    float x, y;
    Vector2D() {}
    Vector2D(float X, float Y) : x(X), y(Y) {}
};

extern "C" __declspec(dllimport) void V_sincosf(float radians, float* s, float* c);
extern Vector2D vec2_origin; // src: client.dll:0x10aaae8

// client.dll:0xc65110
Vector2D FUN_c65110(float u, float v) {
    float x = 2.0f * u - 1.0f;
    float y = 2.0f * v - 1.0f;
    if (x == 0.0f && y == 0.0f) {
        return Vector2D(vec2_origin.x, vec2_origin.y);
    }
    float r, theta;
    if (fabsf(x) > fabsf(y)) {
        r = x;
        theta = (y / x) * 0.7853981852531433f;
    } else {
        r = y;
        theta = (2.0f - x / y) * 0.7853981852531433f;
    }
    float s, c;
    V_sincosf(theta, &s, &c);
    return Vector2D(c * r, s * r);
}
