// src: Source 2 mathlib/mathlib.cpp (verified via server.dll:0xb8c710..0xb8f1e0 & client.dll:0xad56a0..0xadcf70 mirrors)

#include <math.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) float V_sinf(float x);
__declspec(dllimport) float V_cosf(float x);
__declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal);
}

static constexpr double M_PI_D = 3.14159265358979323846;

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
    float& operator[](int i) { return (&x)[i]; }
    float operator[](int i) const { return (&x)[i]; }
};

struct matrix3x4_t {
    float m_flMatVal[3][4];
    float* operator[](int i) { return m_flMatVal[i]; }
    const float* operator[](int i) const { return m_flMatVal[i]; }
};

extern void QuaternionMatrix_Ext(const Quaternion& q, matrix3x4_t& matrix);
extern void MatrixAngles_Ext(const matrix3x4_t& matrix, QAngle& angles);

// server.dll:0xb8c710 (392 B), client.dll:0xada030 (392 B)
void MatrixBuildRotationAboutAxis(const Vector& vAxisOfRot, float angleDegrees, matrix3x4_t& dst) {
    float radians = static_cast<float>(angleDegrees * (M_PI_D / 180.0));
    float fSin = V_sinf(radians);
    float fCos = V_cosf(radians);

    float axisXSquared = vAxisOfRot.x * vAxisOfRot.x;
    float axisYSquared = vAxisOfRot.y * vAxisOfRot.y;
    float axisZSquared = vAxisOfRot.z * vAxisOfRot.z;
    float oneMinusCos = 1.0f - fCos;

    dst[0][0] = axisXSquared + (1.0f - axisXSquared) * fCos;
    dst[1][0] = vAxisOfRot.x * vAxisOfRot.y * oneMinusCos + vAxisOfRot.z * fSin;
    dst[2][0] = vAxisOfRot.z * vAxisOfRot.x * oneMinusCos - vAxisOfRot.y * fSin;

    dst[0][1] = vAxisOfRot.x * vAxisOfRot.y * oneMinusCos - vAxisOfRot.z * fSin;
    dst[1][1] = axisYSquared + (1.0f - axisYSquared) * fCos;
    dst[2][1] = vAxisOfRot.y * vAxisOfRot.z * oneMinusCos + vAxisOfRot.x * fSin;

    dst[0][2] = vAxisOfRot.z * vAxisOfRot.x * oneMinusCos + vAxisOfRot.y * fSin;
    dst[1][2] = vAxisOfRot.y * vAxisOfRot.z * oneMinusCos - vAxisOfRot.x * fSin;
    dst[2][2] = axisZSquared + (1.0f - axisZSquared) * fCos;

    dst[0][3] = 0.0f;
    dst[1][3] = 0.0f;
    dst[2][3] = 0.0f;
}

// server.dll:0xb8cc70 (321 B), client.dll:0xada880 (321 B)
Vector MatrixNormalize(const matrix3x4_t& in, matrix3x4_t& out) {
    Vector scale;
    scale.x = sqrtf(in[0][0] * in[0][0] + in[1][0] * in[1][0] + in[2][0] * in[2][0]);
    scale.y = sqrtf(in[0][1] * in[0][1] + in[1][1] * in[1][1] + in[2][1] * in[2][1]);
    scale.z = sqrtf(in[0][2] * in[0][2] + in[1][2] * in[1][2] + in[2][2] * in[2][2]);

    float invX = 1.0f / scale.x;
    float invY = 1.0f / scale.y;
    float invZ = 1.0f / scale.z;

    out[0][0] = in[0][0] * invX;
    out[1][0] = in[1][0] * invX;
    out[2][0] = in[2][0] * invX;

    out[0][1] = in[0][1] * invY;
    out[1][1] = in[1][1] * invY;
    out[2][1] = in[2][1] * invY;

    out[0][2] = in[0][2] * invZ;
    out[1][2] = in[1][2] * invZ;
    out[2][2] = in[2][2] * invZ;

    out[0][3] = in[0][3];
    out[1][3] = in[1][3];
    out[2][3] = in[2][3];
    return scale;
}

// server.dll:0xb8cfe0 (298 B), client.dll:0xadaeb0 (298 B)
void QuaternionAlign(const Quaternion& p, const Quaternion& q, Quaternion& qt) {
    float a = 0.0f;
    float b = 0.0f;
    for (int i = 0; i < 4; i++) {
        a += (p[i] - q[i]) * (p[i] - q[i]);
        b += (p[i] + q[i]) * (p[i] + q[i]);
    }
    if (a > b) {
        for (int i = 0; i < 4; i++) {
            qt[i] = -q[i];
        }
    } else if (&qt != &q) {
        for (int i = 0; i < 4; i++) {
            qt[i] = q[i];
        }
    }
}

// server.dll:0xb8d110 (38 B), client.dll:0xadafe0 (38 B)
void QuaternionAngles(const Quaternion& q, QAngle& angles) {
    matrix3x4_t matrix;
    QuaternionMatrix_Ext(q, matrix);
    MatrixAngles_Ext(matrix, angles);
}

// server.dll:0xb8d940 (195 B), client.dll:0xadb930 (195 B)
void QuaternionMatrix(const Quaternion& q, const Vector& pos, const Vector& vScale, matrix3x4_t& matrix) {
    QuaternionMatrix_Ext(q, matrix);
    matrix[0][0] *= vScale.x;
    matrix[1][0] *= vScale.x;
    matrix[2][0] *= vScale.x;
    matrix[0][1] *= vScale.y;
    matrix[1][1] *= vScale.y;
    matrix[2][1] *= vScale.y;
    matrix[0][2] *= vScale.z;
    matrix[1][2] *= vScale.z;
    matrix[2][2] *= vScale.z;
    matrix[0][3] = pos.x;
    matrix[1][3] = pos.y;
    matrix[2][3] = pos.z;
}

// server.dll:0xb8da10 (52 B), client.dll:0xadba00 (52 B)
void QuaternionMatrix(const Quaternion& q, const Vector& pos, matrix3x4_t& matrix) {
    QuaternionMatrix_Ext(q, matrix);
    matrix[0][3] = pos.x;
    matrix[1][3] = pos.y;
    matrix[2][3] = pos.z;
}

// server.dll:0xb8db00 (163 B), client.dll:0xadbc20 (163 B)
float QuaternionNormalize(Quaternion& q) {
    float radius = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (radius != 0.0f) {
        radius = sqrtf(radius);
        float iradius = 1.0f / radius;
        q.w *= iradius;
        q.z *= iradius;
        q.y *= iradius;
        q.x *= iradius;
    } else {
        radius = 1.0f;
        q.w = 1.0f;
        q.z = 0.0f;
        q.y = 0.0f;
        q.x = 0.0f;
    }
    return radius;
}

// server.dll:0xb8da50 (168 B), client.dll:0xadbb70 (168 B)
Quaternion QuaternionNormalizeCopy(const Quaternion& q) {
    Quaternion out = q;
    QuaternionNormalize(out);
    return out;
}

// server.dll:0xb8e200 (91 B), client.dll:0xadc320 (91 B)
void RandomVector(Vector& v, float minVal, float maxVal) {
    v.x = RandomFloat(minVal, maxVal);
    v.y = RandomFloat(minVal, maxVal);
    v.z = RandomFloat(minVal, maxVal);
}

// server.dll:0xb8f1e0 (149 B), client.dll:0xadcf70 (149 B)
void VectorITransform(const Vector& in1, const matrix3x4_t& in2, Vector& out) {
    float in1t[3];
    in1t[0] = in1.x - in2[0][3];
    in1t[1] = in1.y - in2[1][3];
    in1t[2] = in1.z - in2[2][3];
    out.x = in1t[0] * in2[0][0] + in1t[1] * in2[1][0] + in1t[2] * in2[2][0];
    out.y = in1t[0] * in2[0][1] + in1t[1] * in2[1][1] + in1t[2] * in2[2][1];
    out.z = in1t[0] * in2[0][2] + in1t[1] * in2[1][2] + in1t[2] * in2[2][2];
}
