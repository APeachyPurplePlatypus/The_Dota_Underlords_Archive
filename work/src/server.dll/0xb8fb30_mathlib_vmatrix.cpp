// src: Source 2 mathlib/vmatrix.cpp & mathlib/mathlib.cpp (verified via server.dll:0xb8fb30..0xb90bd0 & client.dll:0xaddf60..0xadfbe0 mirrors)

#include <math.h>
#include <stdint.h>
#include <emmintrin.h>

extern "C" {
__declspec(dllimport) void V_sincosf(float radians, float* s, float* c);
__declspec(dllimport) float V_tanf(float x);
}

static constexpr float M_PI_F = 3.14159265358979323846f;
static constexpr float kDeg2Rad = M_PI_F / 180.0f;
static constexpr float kHalfDeg2Rad = M_PI_F / 360.0f;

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
};

struct VMatrix {
    float m[4][4];
    float* operator[](int i) { return m[i]; }
    const float* operator[](int i) const { return m[i]; }
    matrix3x4_t& As3x4() { return *reinterpret_cast<matrix3x4_t*>(this); }
};

struct alignas(16) CTransform {
    __m128 m_vPosition;
    __m128 m_orientation;
};

extern void QuaternionVectors(const Quaternion& q, Vector* pForward, Vector* pRight, Vector* pUp); // src: server.dll:0xb8dfd0, client.dll:0xadc0f0 guess: name
extern void MatrixBuildRotationAboutAxis_Ext(const Vector& vAxisOfRot, float angleDegrees, matrix3x4_t& dst);

// server.dll:0xb8fb30 (68 B), client.dll:0xadfbe0 (68 B) guess: name. The callee writes three vectors, through rdx, r8 and r9.
void TransformVectors(const CTransform& in, Vector* pForward, Vector* pRight, Vector* pUp) {
    __m128 o = in.m_orientation;
    Quaternion q(
        _mm_cvtss_f32(o),
        _mm_cvtss_f32(_mm_shuffle_ps(o, o, 0x55)),
        _mm_cvtss_f32(_mm_shuffle_ps(o, o, 0xAA)),
        _mm_cvtss_f32(_mm_shuffle_ps(o, o, 0xFF)));
    QuaternionVectors(q, pForward, pRight, pUp);
}

// server.dll:0xb90740 (219 B), client.dll:0xaddf60 (219 B)
void MatrixBuildOrtho(VMatrix& dst, double left, double top, double right, double bottom, double zNear, double zFar) {
    dst[0][0] = 2.0f / static_cast<float>(right - left);
    dst[0][1] = 0.0f;
    dst[0][2] = 0.0f;
    dst[0][3] = static_cast<float>((left + right) / (left - right));

    dst[1][0] = 0.0f;
    dst[1][1] = 2.0f / static_cast<float>(bottom - top);
    dst[1][2] = 0.0f;
    dst[1][3] = static_cast<float>((top + bottom) / (top - bottom));

    dst[2][0] = 0.0f;
    dst[2][1] = 0.0f;
    dst[2][2] = 1.0f / static_cast<float>(zNear - zFar);
    dst[2][3] = static_cast<float>(zNear / (zNear - zFar));

    dst[3][0] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][2] = 0.0f;
    dst[3][3] = 1.0f;
}

// server.dll:0xb90820 (532 B), client.dll:0xade310 (532 B)
void MatrixBuildPerspectiveOffCenterX(VMatrix& dst, double fovX, double aspect, double zNear, double zFar,
                                      double bottom, double top, double left, double right) {
    float flWidth = 2.0f * static_cast<float>(zNear) * V_tanf(static_cast<float>(fovX) * kHalfDeg2Rad);
    float flHeight = static_cast<float>(static_cast<double>(flWidth) / aspect);

    float flHalfWidth = 0.5f * flWidth;
    float flHalfHeight = 0.5f * flHeight;

    float flLeft = static_cast<float>(left * flHalfWidth - (1.0 - left) * flHalfWidth);
    float flRight = static_cast<float>(right * flHalfWidth - (1.0 - right) * flHalfWidth);
    float flBottom = static_cast<float>(bottom * flHalfHeight - (1.0 - bottom) * flHalfHeight);
    float flTop = static_cast<float>(top * flHalfHeight - (1.0 - top) * flHalfHeight);

    dst[0][0] = static_cast<float>(2.0 * zNear / (flRight - flLeft));
    dst[0][1] = 0.0f;
    dst[0][2] = (flRight + flLeft) / (flRight - flLeft);
    dst[0][3] = 0.0f;

    dst[1][0] = 0.0f;
    dst[1][1] = static_cast<float>(2.0 * zNear / (flTop - flBottom));
    dst[1][2] = (flTop + flBottom) / (flTop - flBottom);
    dst[1][3] = 0.0f;

    dst[2][0] = 0.0f;
    dst[2][1] = 0.0f;
    dst[2][2] = static_cast<float>(zFar / (zNear - zFar));
    dst[2][3] = static_cast<float>((zNear * zFar) / (zNear - zFar));

    dst[3][0] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][2] = -1.0f;
    dst[3][3] = 0.0f;
}

// server.dll:0xb90a40 (263 B), client.dll:0xade530 (263 B)
void MatrixBuildPerspective(VMatrix& dst, double fovX, double aspect, double zNear, double zFar) {
    float width = 2.0f * static_cast<float>(zNear) * V_tanf(static_cast<float>(fovX) * kHalfDeg2Rad);
    float height = static_cast<float>(static_cast<double>(width) / aspect);

    dst[0][0] = static_cast<float>(2.0 * zNear / width);
    dst[0][1] = 0.0f;
    dst[0][2] = 0.0f;
    dst[0][3] = 0.0f;

    dst[1][0] = 0.0f;
    dst[1][1] = static_cast<float>(2.0 * zNear / height);
    dst[1][2] = 0.0f;
    dst[1][3] = 0.0f;

    dst[2][0] = 0.0f;
    dst[2][1] = 0.0f;
    dst[2][2] = static_cast<float>(zFar / (zNear - zFar));
    dst[2][3] = static_cast<float>((zNear * zFar) / (zNear - zFar));

    dst[3][0] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][2] = -1.0f;
    dst[3][3] = 0.0f;
}

// server.dll:0xb90b50 (119 B)
void MatrixBuildRotateZ(VMatrix& dst, float angleDegrees) {
    float s, c;
    V_sincosf(angleDegrees * kDeg2Rad, &s, &c);
    dst[0][0] = c;
    dst[0][1] = -s;
    dst[0][2] = 0.0f;
    dst[0][3] = 0.0f;
    dst[1][0] = s;
    dst[1][1] = c;
    dst[1][2] = 0.0f;
    dst[1][3] = 0.0f;
    dst[2][0] = 0.0f;
    dst[2][1] = 0.0f;
    dst[2][2] = 1.0f;
    dst[2][3] = 0.0f;
    dst[3][0] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][2] = 0.0f;
    dst[3][3] = 1.0f;
}

// server.dll:0xb90bd0 (45 B), client.dll:0xade640 (45 B)
void MatrixBuildRotationAboutAxis(VMatrix& dst, const Vector& vAxisOfRot, float angleDegrees) {
    MatrixBuildRotationAboutAxis_Ext(vAxisOfRot, angleDegrees, dst.As3x4());
    dst[3][0] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][2] = 0.0f;
    dst[3][3] = 1.0f;
}
