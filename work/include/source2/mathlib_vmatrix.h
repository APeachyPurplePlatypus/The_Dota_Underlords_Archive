#pragma once
// Shared Source 2 mathlib VMatrix and interpolation declarations.
// src: RTTI VMatrix (public/mathlib/vmatrix.h); imp:tier0.dll!V_cosf;
//      client.dll:0xadc8c0 (CosineInterpolate), client.dll:0xade040 (MatrixBuildOrtho).
// Canonical recipe: 14.29.30037 --profile valve -- /fp:fast.

#include "source2/mathlib_types.h"

extern "C" {
__declspec(dllimport) float V_sinf(float x); // src: imp:tier0.dll!V_sinf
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
    float* operator[](int i) { return m[i]; }
    const float* operator[](int i) const { return m[i]; }
    VMatrix& operator=(const VMatrix& other); // src: client.dll:0xadd830

    VMatrix Transpose() const; // src: client.dll:0xadf350
    VMatrix operator*(const VMatrix& other) const; // src: client.dll:0xadd860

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

// src: guess - mathlib names inferred from client.dll:0xadf3c0, 0xade130 and 0xadead0
void Vector3DMultiply(const VMatrix& matrix, const Vector& input, Vector& output);
void MatrixBuildPerspective(VMatrix& dst, float fovX, float fovY, float zNear, float zFar);
void MatrixMultiply(const VMatrix& left, const VMatrix& right, VMatrix& result);
