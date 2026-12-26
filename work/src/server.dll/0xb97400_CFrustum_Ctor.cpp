// src: RTTI CFrustum (public/mathlib/camera.h); disasm server.dll:0xb97400 (682 B) and client.dll:0xae47a0;
//      calls Frustum_t::Frustum_t (0xb88540) and SetIdentityMatrix (0xb8e9b0).
// Area: mathlib | Canonical recipe: 14.29.30148 --profile valve /fp:fast /Iwork/include.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "source2/mathlib/camera.h"

void SetIdentityMatrix(matrix3x4_t& matrix); // src: server.dll:0xb8e9b0

static inline matrix3x4_t MakeMatrix3x4(float m00, float m01, float m02, float m03,
                                        float m10, float m11, float m12, float m13,
                                        float m20, float m21, float m22, float m23) {
    matrix3x4_t m;
    m[0][0] = m00; m[0][1] = m01; m[0][2] = m02; m[0][3] = m03;
    m[1][0] = m10; m[1][1] = m11; m[1][2] = m12; m[1][3] = m13;
    m[2][0] = m20; m[2][1] = m21; m[2][2] = m22; m[2][3] = m23;
    return m;
}

// server.dll:0xb97400 (682 B)
CFrustum::CFrustum() {
    m_camera.m_origin.Init(0.0f, 0.0f, 0.0f);
    m_camera.m_angles.Init(0.0f, 0.0f, 0.0f);
    m_flFOV = 90.0f;
    m_flAspect = 1.0f;
    m_flNearPlane = 10.0f;
    m_flFarPlane = 100.0f;
    m_flOrthoWidth = -1.0f;
    m_flOrthoHeight = -1.0f;

    m_flClipMinX = -1.0f;
    m_flClipMinY = -1.0f;
    m_flClipMaxX = 1.0f;
    m_flClipMaxY = 1.0f;
    m_bD3DClippingRange = false;

    m_vecForward.Init(1.0f, 0.0f, 0.0f);
    m_vecLeft.Init(0.0f, 1.0f, 0.0f);
    m_vecUp.Init(0.0f, 0.0f, 1.0f);

    SetIdentityMatrix(m_matCameraToWorld);

    m_matWorldToView = MakeMatrix3x4(
        0.0f, -1.0f, 0.0f, 0.0f,
        0.0f,  0.0f, 1.0f, 0.0f,
       -1.0f,  0.0f, 0.0f, 0.0f);

    memset(&m_matViewToProjection, 0, sizeof(m_matViewToProjection));
    m_matViewToProjection[0][0] = 1.0f;
    m_matViewToProjection[1][1] = 1.0f;
    m_matViewToProjection[2][2] = -100.0f / 90.0f;
    m_matViewToProjection[2][3] = -1000.0f / 90.0f;
    m_matViewToProjection[3][2] = -1.0f;

    memset(&m_matProjectionToView, 0, sizeof(m_matProjectionToView));
    m_matProjectionToView[0][0] = 1.0f;
    m_matProjectionToView[1][1] = 1.0f;
    m_matProjectionToView[2][3] = -1.0f;
    m_matProjectionToView[3][2] = -0.09f;
    m_matProjectionToView[3][3] = 0.1f;

    memset(&m_matWorldToProjection, 0, sizeof(m_matWorldToProjection));
    m_matWorldToProjection[0][1] = -1.0f;
    m_matWorldToProjection[1][2] = 1.0f;
    m_matWorldToProjection[2][0] = 100.0f / 90.0f;
    m_matWorldToProjection[2][3] = -1000.0f / 90.0f;
    m_matWorldToProjection[3][0] = 1.0f;

    memset(&m_matProjectionToWorld, 0, sizeof(m_matProjectionToWorld));
    m_matProjectionToWorld[0][3] = 1.0f;
    m_matProjectionToWorld[1][0] = -1.0f;
    m_matProjectionToWorld[2][1] = 1.0f;
    m_matProjectionToWorld[3][2] = -0.09f;
    m_matProjectionToWorld[3][3] = 0.1f;

    m_bUseCustomProjection = false;
    memset(&m_matCustomProjection, 0, sizeof(m_matCustomProjection));
    for (int i = 0; i < 7; ++i) {
        m_flClipBounds[i] = 0.0f;
    }
    m_flLODScale = 1.0f;
    m_flTanHalfFOV = 1.0f;
}
