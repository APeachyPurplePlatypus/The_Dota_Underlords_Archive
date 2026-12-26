// src: guess - Source 2 mathlib basis-to-quaternion helpers (client.dll:0xad6410 306 B, 0xad6550 307 B; imp:tier0.dll!V_atan2f)
// Canonical mathlib recipe: --profile valve --toolset 14.29.30148 -- /fp:fast /Iwork/include

#include <math.h>
#include <stdint.h>

extern "C" __declspec(dllimport) float V_atan2f(float y, float x); // src: imp:tier0.dll!V_atan2f

static constexpr double M_PI_D = 3.14159265358979323846;
static constexpr float kRad2Deg = static_cast<float>(180.0 / M_PI_D);

struct Vector {
    float x, y, z;
};

struct QAngle {
    float x, y, z;
};

struct Quaternion {
    float x, y, z, w;
};

extern void AngleQuaternion_Ext(const QAngle& angles, Quaternion& outQuat);

// src: guess - convert (forward, right, up) basis vectors to Quaternion via QAngle (client.dll:0xad6410, 306 B)
void BasisVectorsRightToQuaternion(const Vector& forward, const Vector& right, const Vector& up, Quaternion& outQuat) {
    float fx = forward.x, fy = forward.y, fz = forward.z;
    float lx = -right.x, ly = -right.y, lz = -right.z;
    float uz = up.z;
    float xyDist = sqrtf(fx * fx + fy * fy);
    QAngle angles;
    if (xyDist > 0.001f) {
        angles.y = V_atan2f(fy, fx) * kRad2Deg;
        angles.x = V_atan2f(-fz, xyDist) * kRad2Deg;
        angles.z = V_atan2f(lz, uz) * kRad2Deg;
    } else {
        angles.y = V_atan2f(-lx, ly) * kRad2Deg;
        angles.x = V_atan2f(-fz, xyDist) * kRad2Deg;
        angles.z = 0.0f;
    }
    AngleQuaternion_Ext(angles, outQuat);
}

// src: guess - convert (forward, left, up) basis vectors to Quaternion via QAngle (client.dll:0xad6550, 307 B)
Quaternion BasisVectorsLeftToQuaternion(const Vector& forward, const Vector& left, const Vector& up) {
    float fx = forward.x, fy = forward.y, fz = forward.z;
    float lx = left.x, ly = left.y, lz = left.z;
    float uz = up.z;
    float xyDist = sqrtf(fx * fx + fy * fy);
    QAngle angles;
    if (xyDist > 0.001f) {
        angles.y = V_atan2f(fy, fx) * kRad2Deg;
        angles.x = V_atan2f(-fz, xyDist) * kRad2Deg;
        angles.z = V_atan2f(lz, uz) * kRad2Deg;
    } else {
        angles.y = V_atan2f(-lx, ly) * kRad2Deg;
        angles.x = V_atan2f(-fz, xyDist) * kRad2Deg;
        angles.z = 0.0f;
    }
    Quaternion q;
    AngleQuaternion_Ext(angles, q);
    return q;
}
