// src: Source 2 mathlib/mathlib.cpp QuaternionSlerp (verified via server.dll:0xb8dbb0 & client.dll:0xadbcd0 2-DLL mirrors)

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) float V_acosf(float x);
__declspec(dllimport) float V_sinf(float x);
}

static constexpr double M_PI_D = 3.14159265358979323846;

struct Quaternion {
    float x, y, z, w;
    float& operator[](int i) { return (&x)[i]; }
    float operator[](int i) const { return (&x)[i]; }
};

static_assert(sizeof(Quaternion) == 16, "Quaternion size");
static_assert(offsetof(Quaternion, w) == 12, "Quaternion::w offset");

extern void QuaternionAlign(const Quaternion& p, const Quaternion& q, Quaternion& qt);

// server.dll:0xb8dbb0 (474 B), client.dll:0xadbcd0 (474 B)
Quaternion QuaternionSlerp(const Quaternion& p, const Quaternion& q, float t) {
    Quaternion q2;
    QuaternionAlign(p, q, q2);

    float cosom = p.x * q2.x + p.y * q2.y + p.z * q2.z + p.w * q2.w;
    float sclp, sclq;
    Quaternion qt;

    if ((1.0f + cosom) > 0.000001f) {
        if ((1.0f - cosom) > 0.000001f) {
            float omega = V_acosf(cosom);
            float sinom = V_sinf(omega);
            float invSin = 1.0f / sinom;
            sclp = V_sinf((1.0f - t) * omega) * invSin;
            sclq = V_sinf(t * omega) * invSin;
        } else {
            sclp = 1.0f - t;
            sclq = t;
        }
        for (int i = 0; i < 4; i++) {
            qt[i] = sclp * p[i] + sclq * q2[i];
        }
    } else {
        qt[0] = -q2[1];
        qt[1] = q2[0];
        qt[2] = -q2[3];
        qt[3] = q2[2];
        sclp = V_sinf(static_cast<float>((1.0f - t) * (0.5 * M_PI_D)));
        sclq = V_sinf(static_cast<float>(t * (0.5 * M_PI_D)));
        for (int i = 0; i < 3; i++) {
            qt[i] = sclp * p[i] + sclq * qt[i];
        }
    }
    return qt;
}
