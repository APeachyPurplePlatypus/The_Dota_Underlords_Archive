// src: Source 2 mathlib/mathlib.cpp (verified via server.dll:0xb885c0..0xb89c10, client.dll:0xad5770..0xad6a50 mirrors, and str "C:\\buildworker\\dac_rel_win64\\build\\src\\mathlib\\mathlib.cpp")

#include <math.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) float V_fmodf(float x, float y);
__declspec(dllimport) void V_sincosf(float radians, float* s, float* c);
__declspec(dllimport) float V_logf(float x);
__declspec(dllimport) float V_powf(float x, float y);
}

static constexpr float M_PI_F = 3.14159265358979323846f;
static constexpr float kDeg2Rad = M_PI_F / 180.0f;
static constexpr float kHalfDeg2Rad = M_PI_F / 360.0f;

struct Vector2D {
    float x, y;
};

class Vector {
public:
    float x, y, z;
};

class QAngle {
public:
    float x, y, z;
};

struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(float ix, float iy, float iz, float iw) : x(ix), y(iy), z(iz), w(iw) {}
};

struct matrix3x4_t {
    float m_flMatVal[3][4];
    float* operator[](int i) { return m_flMatVal[i]; }
    const float* operator[](int i) const { return m_flMatVal[i]; }
};

extern void AngleMatrix_Ext(const QAngle& angles, matrix3x4_t& matrix);

static inline void SinCos2(float a0, float a1, float scale, float* s, float* c) {
    V_sincosf(a0 * scale, &s[0], &c[0]);
    V_sincosf(a1 * scale, &s[1], &c[1]);
}

static inline float DotProduct2D(const Vector2D& a, const Vector2D& b) {
    return a.x * b.x + a.y * b.y;
}

static inline float DotProduct(const Vector& a, const Vector& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline void MatrixSetColumn(const Vector& in, int column, matrix3x4_t& out) {
    out[0][column] = in.x;
    out[1][column] = in.y;
    out[2][column] = in.z;
}

// server.dll:0xb885c0 (107 B)
float AngleDiff(float destAngle, float srcAngle) {
    float delta = V_fmodf(destAngle - srcAngle, 360.0f);
    if (destAngle > srcAngle) {
        if (delta >= 180.0f) {
            delta -= 360.0f;
        }
    } else {
        if (delta <= -180.0f) {
            delta += 360.0f;
        }
    }
    return delta;
}

// server.dll:0xb889b0 (52 B), client.dll:0xad5770 (52 B)
void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix) {
    AngleMatrix_Ext(angles, matrix);
    MatrixSetColumn(position, 3, matrix);
}

// client.dll:0xad56a0 (195 B). guess: parameter names; the scale multiplies the three axes, as in the QuaternionMatrix with a scale
void AngleMatrix(const QAngle& angles, const Vector& position, const Vector& vScale, matrix3x4_t& matrix) {
    AngleMatrix_Ext(angles, matrix);
    matrix[0][0] *= vScale.x;
    matrix[1][0] *= vScale.x;
    matrix[2][0] *= vScale.x;
    matrix[0][1] *= vScale.y;
    matrix[1][1] *= vScale.y;
    matrix[2][1] *= vScale.y;
    matrix[0][2] *= vScale.z;
    matrix[1][2] *= vScale.z;
    matrix[2][2] *= vScale.z;
    matrix[0][3] = position.x;
    matrix[1][3] = position.y;
    matrix[2][3] = position.z;
}

// server.dll:0xb88ac0 (57 B), client.dll:0xad5880 (57 B)
float AngleNormalize(float angle) {
    angle = V_fmodf(angle, 360.0f);
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    if (angle <= -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

// server.dll:0xb88b00 (39 B), client.dll:0xad58c0 (39 B)
float AngleNormalizePositive(float angle) {
    angle = V_fmodf(angle, 360.0f);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// server.dll:0xb890d0 (137 B), client.dll:0xad5e90 (137 B)
void AngleVectors(const QAngle& angles, Vector* forward) {
    float c[2], s[2];
    SinCos2(angles.y, angles.x, kDeg2Rad, s, c);
    forward->x = c[1] * c[0];
    forward->y = c[1] * s[0];
    forward->z = -s[1];
}

// server.dll:0xb89160 (124 B), client.dll:0xad5f20 (124 B)
bool AnglesAreEqual(float a, float b, float tolerance) {
    return fabsf(AngleDiff(a, b)) < tolerance;
}

// server.dll:0xb891e0 (108 B), client.dll:0xad6040 (108 B)
Quaternion AxisAngleQuaternion(const Vector& axis, float angle) {
    float sa, ca;
    V_sincosf(angle * kHalfDeg2Rad, &sa, &ca);
    return Quaternion(axis.x * sa, axis.y * sa, axis.z * sa, ca);
}

// server.dll:0xb895b0 (82 B), client.dll:0xad6690 (82 B)
float Bias(float x, float biasAmt) {
    static float lastAmt = -1.0f;
    static float lastExponent = 0.0f;
    if (lastAmt != biasAmt) {
        lastExponent = V_logf(biasAmt) * -1.4427f;
    }
    return V_powf(x, lastExponent);
}

// server.dll:0xb897b0 (165 B)
void CalcClosestPointOnLine2D(const Vector2D& P, const Vector2D& vLineA, const Vector2D& vLineB, Vector2D& vClosest, float* outT) {
    Vector2D vDir = { vLineB.x - vLineA.x, vLineB.y - vLineA.y };
    float flLenSqr = vDir.x * vDir.x + vDir.y * vDir.y;
    float t;
    if (flLenSqr < 1e-5f) {
        t = 0.0f;
    } else {
        t = (DotProduct2D(vDir, P) - DotProduct2D(vDir, vLineA)) / flLenSqr;
    }
    if (outT) {
        *outT = t;
    }
    vClosest.x = vLineA.x + vDir.x * t;
    vClosest.y = vLineA.y + vDir.y * t;
}

// server.dll:0xb89860 (254 B), client.dll:0xad6890 (254 B)
void CalcClosestPointOnLine(const Vector& P, const Vector& vLineA, const Vector& vLineB, Vector& vClosest, float* outT) {
    Vector vDir = { vLineB.x - vLineA.x, vLineB.y - vLineA.y, vLineB.z - vLineA.z };
    float flLenSqr = vDir.x * vDir.x + vDir.y * vDir.y + vDir.z * vDir.z;
    float t;
    if (flLenSqr < 1e-5f) {
        t = 0.0f;
    } else {
        t = (DotProduct(vDir, P) - DotProduct(vDir, vLineA)) / flLenSqr;
    }
    if (outT) {
        *outT = t;
    }
    vClosest.x = vLineA.x + vDir.x * t;
    vClosest.y = vLineA.y + vDir.y * t;
    vClosest.z = vLineA.z + vDir.z * t;
}

// server.dll:0xb89960 (190 B), client.dll:0xad6990 (190 B)
void CalcClosestPointOnLineSegment2D(const Vector2D& P, const Vector2D& vLineA, const Vector2D& vLineB, Vector2D& vClosest, float* outT) {
    Vector2D vDir = { vLineB.x - vLineA.x, vLineB.y - vLineA.y };
    float flLenSqr = vDir.x * vDir.x + vDir.y * vDir.y;
    float t;
    if (flLenSqr < 1e-5f) {
        t = 0.0f;
    } else {
        t = (DotProduct2D(vDir, P) - DotProduct2D(vDir, vLineA)) / flLenSqr;
    }
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    if (outT) {
        *outT = t;
    }
    vClosest.x = vLineA.x + vDir.x * t;
    vClosest.y = vLineA.y + vDir.y * t;
}

// server.dll:0xb89a20 (283 B)
void CalcClosestPointOnLineSegment(const Vector& P, const Vector& vLineA, const Vector& vLineB, Vector& vClosest, float* outT) {
    Vector vDir = { vLineB.x - vLineA.x, vLineB.y - vLineA.y, vLineB.z - vLineA.z };
    float flLenSqr = vDir.x * vDir.x + vDir.y * vDir.y + vDir.z * vDir.z;
    float t;
    if (flLenSqr < 1e-5f) {
        t = 0.0f;
    } else {
        t = (DotProduct(vDir, P) - DotProduct(vDir, vLineA)) / flLenSqr;
    }
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    if (outT) {
        *outT = t;
    }
    vClosest.x = vLineA.x + vDir.x * t;
    vClosest.y = vLineA.y + vDir.y * t;
    vClosest.z = vLineA.z + vDir.z * t;
}

// server.dll:0xb89b40 (196 B)
float CalcSqrDistanceToLine2D(const Vector2D& P, const Vector2D& vLineA, const Vector2D& vLineB, float* outT) {
    Vector2D vClosest;
    CalcClosestPointOnLine2D(P, vLineA, vLineB, vClosest, outT);
    float dx = P.x - vClosest.x;
    float dy = P.y - vClosest.y;
    return dx * dx + dy * dy;
}

// server.dll:0xb89c10 (326 B)
float CalcSqrDistanceToLine(const Vector& P, const Vector& vLineA, const Vector& vLineB, float* outT) {
    Vector vClosest;
    CalcClosestPointOnLine(P, vLineA, vLineB, vClosest, outT);
    float dx = P.x - vClosest.x;
    float dy = P.y - vClosest.y;
    float dz = P.z - vClosest.z;
    return dx * dx + dy * dy + dz * dz;
}

// client.dll:0xad6a50 (356 B)
float CalcSqrDistanceToLineSegment(const Vector& P, const Vector& vLineA, const Vector& vLineB, float* outT) {
    Vector vDir = { vLineB.x - vLineA.x, vLineB.y - vLineA.y, vLineB.z - vLineA.z };
    float flLenSqr = vDir.x * vDir.x + vDir.y * vDir.y + vDir.z * vDir.z;
    float t;
    if (flLenSqr < 1e-5f) {
        t = 0.0f;
    } else {
        t = (DotProduct(vDir, P) - DotProduct(vDir, vLineA)) / flLenSqr;
    }
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    if (outT) {
        *outT = t;
    }
    float cx = vLineA.x + vDir.x * t;
    float cy = vLineA.y + vDir.y * t;
    float cz = vLineA.z + vDir.z * t;
    float dx = P.x - cx;
    float dy = P.y - cy;
    float dz = P.z - cz;
    return dx * dx + dy * dy + dz * dz;
}
