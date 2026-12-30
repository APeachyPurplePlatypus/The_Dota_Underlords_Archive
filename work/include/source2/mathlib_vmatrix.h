#pragma once
// Shared Source 2 mathlib VMatrix and interpolation declarations.
// src: RTTI VMatrix (public/mathlib/vmatrix.h); imp:tier0.dll!V_cosf;
//      client.dll:0xadc8c0 (CosineInterpolate), client.dll:0xade040 (MatrixBuildOrtho).
// Canonical recipe: 14.29.30037 --profile valve -- /fp:fast.

#include <string.h>
#include "source2/mathlib_types.h"

extern void AngleMatrix(const QAngle& angles, matrix3x4_t& matrix); // src: client.dll:0xadb7b0

extern "C" {
__declspec(dllimport) float V_cosf(float x); // src: imp:tier0.dll!V_cosf
}

// src: RTTI VMatrix (public/mathlib/vmatrix.h, 4x4 row-major float projection/transform matrix)
struct VMatrix {
    float m[4][4];

    // src: public/mathlib/vmatrix.h
    VMatrix() {}
    VMatrix(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13,
            float m20, float m21, float m22, float m23, float m30, float m31, float m32, float m33) {
        m[0][0] = m00; m[0][1] = m01; m[0][2] = m02; m[0][3] = m03;
        m[1][0] = m10; m[1][1] = m11; m[1][2] = m12; m[1][3] = m13;
        m[2][0] = m20; m[2][1] = m21; m[2][2] = m22; m[2][3] = m23;
        m[3][0] = m30; m[3][1] = m31; m[3][2] = m32; m[3][3] = m33;
    }
    explicit VMatrix(const matrix3x4_t& matrix3x4) {
        Init(matrix3x4);
    }

    void Init(const matrix3x4_t& matrix3x4) {
        memcpy(m, matrix3x4.m_flMatVal, sizeof(matrix3x4_t));
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }

    float* operator[](int i) { return m[i]; }
    const float* operator[](int i) const { return m[i]; }
    VMatrix& operator=(const VMatrix& other); // src: client.dll:0xadd830

    VMatrix operator*(const VMatrix& other) const; // src: client.dll:0xadd860

    VMatrix Transpose() const; // src: client.dll:0xadf350
    void V3Mul(const Vector& vIn, Vector& vOut) const; // src: client.dll:0xadf3c0

    Vector GetBasisVector(int column) const {
        Vector axis;
        axis.Init(m[0][column], m[1][column], m[2][column]);
        return axis;
    }

    Vector GetForward() const { return GetBasisVector(0); }
    Vector GetLeft() const { return GetBasisVector(1); }
    Vector GetUp() const { return GetBasisVector(2); }

    void SetForward(const Vector& vForward) {
        m[0][0] = vForward.x;
        m[1][0] = vForward.y;
        m[2][0] = vForward.z;
    }
    void SetLeft(const Vector& vLeft) {
        m[0][1] = vLeft.x;
        m[1][1] = vLeft.y;
        m[2][1] = vLeft.z;
    }
    void SetUp(const Vector& vUp) {
        m[0][2] = vUp.x;
        m[1][2] = vUp.y;
        m[2][2] = vUp.z;
    }
    void SetBasisVectors(const Vector& vForward, const Vector& vLeft, const Vector& vUp) {
        SetForward(vForward);
        SetLeft(vLeft);
        SetUp(vUp);
    }
    void SetTranslation(const Vector& vTrans) {
        m[0][3] = vTrans.x;
        m[1][3] = vTrans.y;
        m[2][3] = vTrans.z;
    }

    // src: public/mathlib/vmatrix.h
    static const VMatrix& GetIdentityMatrix() {
        static VMatrix s_matIdentity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f); // src: client.dll:0x1131590
        return s_matIdentity;
    }
    bool IsIdentity() const {
        return m[0][0] == 1.0f && m[0][1] == 0.0f && m[0][2] == 0.0f && m[0][3] == 0.0f &&
               m[1][0] == 0.0f && m[1][1] == 1.0f && m[1][2] == 0.0f && m[1][3] == 0.0f &&
               m[2][0] == 0.0f && m[2][1] == 0.0f && m[2][2] == 1.0f && m[2][3] == 0.0f &&
               m[3][0] == 0.0f && m[3][1] == 0.0f && m[3][2] == 0.0f && m[3][3] == 1.0f;
    }
};
static_assert(sizeof(VMatrix) == 0x40, "VMatrix size");

// src: client.dll:0xadc8c0 (57 B, exact-refs via imp:tier0.dll!V_cosf + .rdata PI/1.0/0.5)
float CosineInterpolate(float x);

// src: client.dll:0xade040 (229 B, exact-refs; public/mathlib/vmatrix.h MatrixBuildOrtho)
void MatrixBuildOrtho(VMatrix& dst, double left, double top, double right, double bottom, double zNear, double zFar);
