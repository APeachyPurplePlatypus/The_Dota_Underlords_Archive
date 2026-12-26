// Source 2 mathlib vector/matrix rotation, transform, quaternion, and random sphere utilities.
// src: mathlib/mathlib_base.cpp;
//      server.dll:0xb88b30 / client.dll:0xad58f0 (AngleQuaternion(QAngle), 307 B),
//      server.dll:0xb88c70 / client.dll:0xad5a30 (AngleQuaternion(RadianEuler), 307 B),
//      server.dll:0xb8e260 / client.dll:0xadc380 (RandomVectorInUnitSphere, 279 B),
//      server.dll:0xb8f050 / client.dll:0xadcde0 (VectorAngles, 249 B),
//      server.dll:0xb8f150 / client.dll:0xadcee0 (VectorIRotate, 134 B),
//      server.dll:0xb8f3e0 / client.dll:0xadd4e0 (VectorRotate, 134 B),
//      server.dll:0xb8f470 / client.dll:0xadd570 (VectorTransform, 149 B).
// Canonical recipe: 14.29.30037 --profile valve -- /fp:fast.

#include "source2/mathlib_vecmat.h"
#include <xmmintrin.h>

static constexpr double kMathPi = 3.14159265358979323846;
static constexpr double kTwoPi = 2.0 * kMathPi;
static constexpr float kDeg2RadHalf = 3.14159265358979323846f / 360.0f;

static inline float FastSqrt(float x) {
    __m128 root = _mm_sqrt_ss(_mm_load_ss(&x));
    return _mm_cvtss_f32(root);
}

static inline float DotProductRow(const Vector& a, const float* b) {
    return a.x * b[0] + a.y * b[1] + a.z * b[2];
}

static inline Vector MakeVector(float x, float y, float z) {
    Vector v = { x, y, z };
    return v;
}

static inline Vector ScaleVector(const Vector& v, float s) {
    Vector r = { v.x * s, v.y * s, v.z * s };
    return r;
}

void AngleQuaternion(const QAngle& angles, Quaternion& outQuat) {
    float s[3], c[3];
    float ax = angles.x;
    float ay = angles.y;
    float az = angles.z;
    V_sincosf(ax * kDeg2RadHalf, &s[0], &c[0]);
    V_sincosf(ay * kDeg2RadHalf, &s[1], &c[1]);
    V_sincosf(az * kDeg2RadHalf, &s[2], &c[2]);

    float srXcp = s[2] * c[0], crXsp = c[2] * s[0];
    outQuat.x = srXcp * c[1] - crXsp * s[1];
    outQuat.y = crXsp * c[1] + srXcp * s[1];

    float crXcp = c[2] * c[0], srXsp = s[2] * s[0];
    outQuat.z = crXcp * s[1] - srXsp * c[1];
    outQuat.w = crXcp * c[1] + srXsp * s[1];
}

void AngleQuaternion(const RadianEuler& angles, Quaternion& outQuat) {
    float s[3], c[3];
    float ay = angles.y;
    float az = angles.z;
    float ax = angles.x;
    V_sincosf(ay * 0.5f, &s[0], &c[0]);
    V_sincosf(az * 0.5f, &s[1], &c[1]);
    V_sincosf(ax * 0.5f, &s[2], &c[2]);

    float srXcp = s[2] * c[0], crXsp = c[2] * s[0];
    outQuat.x = srXcp * c[1] - crXsp * s[1];
    outQuat.y = crXsp * c[1] + srXcp * s[1];

    float crXcp = c[2] * c[0], srXsp = s[2] * s[0];
    outQuat.z = crXcp * s[1] - srXsp * c[1];
    outQuat.w = crXcp * c[1] + srXsp * s[1];
}

void QuaternionAlign(const Quaternion& p, const Quaternion& q, Quaternion& qt) {
    const float* pf = &p.x;
    const float* qf = &q.x;
    float* qtf = &qt.x;
    float a = 0.0f;
    float b = 0.0f;
    for (int i = 0; i < 4; ++i) {
        a += (pf[i] - qf[i]) * (pf[i] - qf[i]);
        b += (pf[i] + qf[i]) * (pf[i] + qf[i]);
    }
    if (a > b) {
        for (int i = 0; i < 4; ++i) {
            qtf[i] = -qf[i];
        }
    } else if (&qt != &q) {
        for (int i = 0; i < 4; ++i) {
            qtf[i] = qf[i];
        }
    }
}

Vector RandomVectorInUnitSphere() {
    float flRadius = V_powf(RandomFloat(0.0f, 1.0f), 1.0f / 3.0f);
    float u = RandomFloat(0.0f, 1.0f);
    float v = RandomFloat(0.0f, 1.0f);
    float flTheta = V_acosf(1.0f - 2.0f * u);
    float flSinTheta, flCosTheta;
    V_sincosf(flTheta, &flSinTheta, &flCosTheta);
    float flSinPhi, flCosPhi;
    V_sincosf(static_cast<float>(v * kTwoPi), &flSinPhi, &flCosPhi);
    return ScaleVector(MakeVector(flCosPhi * flSinTheta, flSinPhi * flSinTheta, flCosTheta), flRadius);
}

void VectorAngles(const Vector& forward, QAngle& angles) {
    float tmp, yaw, pitch;

    if (forward.y == 0.0f && forward.x == 0.0f) {
        yaw = 0.0f;
        if (forward.z > 0.0f) {
            pitch = 270.0f;
        } else {
            pitch = 90.0f;
        }
    } else {
        yaw = static_cast<float>(V_atan2f(forward.y, forward.x) * 180.0f / kMathPi);
        if (yaw < 0.0f) {
            yaw += 360.0f;
        }

        tmp = FastSqrt(forward.x * forward.x + forward.y * forward.y);
        pitch = static_cast<float>(V_atan2f(-forward.z, tmp) * 180.0f / kMathPi);
        if (pitch < 0.0f) {
            pitch += 360.0f;
        }
    }

    angles.x = pitch;
    angles.y = yaw;
    angles.z = 0.0f;
}

void VectorIRotate(const Vector* __restrict in1, const matrix3x4_t& __restrict in2, Vector* __restrict out) {
    out->x = in1->x * in2[0][0] + in1->y * in2[1][0] + in1->z * in2[2][0];
    out->y = in1->x * in2[0][1] + in1->y * in2[1][1] + in1->z * in2[2][1];
    out->z = in1->x * in2[0][2] + in1->y * in2[1][2] + in1->z * in2[2][2];
}

void VectorRotate(const Vector* __restrict in1, const matrix3x4_t& __restrict in2, Vector* __restrict out) {
    out->x = DotProductRow(*in1, in2[0]);
    out->y = DotProductRow(*in1, in2[1]);
    out->z = DotProductRow(*in1, in2[2]);
}

void VectorTransform(const Vector* __restrict in1, const matrix3x4_t& __restrict in2, Vector* __restrict out) {
    out->x = DotProductRow(*in1, in2[0]) + in2[0][3];
    out->y = DotProductRow(*in1, in2[1]) + in2[1][3];
    out->z = DotProductRow(*in1, in2[2]) + in2[2][3];
}
