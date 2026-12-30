#pragma once
// src: public Source SDK mathlib/camera.h; RTTI CFrustum; constructor server.dll:0xb97400, client.dll:0xae47a0.
// guess: member names after the first two
#include <stddef.h>
#include <stdint.h>

#include "../mathlib_types.h"
#include "../mathlib_vmatrix.h"

struct Camera_t {
    Vector m_origin; // +0x00
    QAngle m_angles; // +0x0c
};
static_assert(sizeof(Camera_t) == 0x18, "Camera_t size");

class CFrustum {
public:
    CFrustum();
    void UpdateCameraMatrices();     // src: server.dll:0xb97f60, client.dll:0xae6200; guess: name
    void UpdateProjection();         // src: server.dll:0xb97cd0; guess: name
    void UpdateProjectionMatrices(); // src: client.dll:0xae52e0; guess: name

    void ComputeFrustumCorners(Vector* corners, const Vector& forward, const Vector& right, const Vector& up) const;

    Camera_t m_camera;                  // +0x000
    float m_flFOV;                      // +0x018
    float m_flAspect;                   // +0x01c
    float m_flNearPlane;                // +0x020
    float m_flFarPlane;                 // +0x024
    float m_flOrthoWidth;               // +0x028
    float m_flOrthoHeight;              // +0x02c
    Frustum_t m_Frustum;                // +0x030
    float m_flClipMinX;                 // +0x170
    float m_flClipMinY;                 // +0x174
    float m_flClipMaxX;                 // +0x178
    float m_flClipMaxY;                 // +0x17c
    bool m_bD3DClippingRange;           // +0x180
    Vector m_vecForward;                // +0x184
    Vector m_vecLeft;                   // +0x190
    Vector m_vecUp;                     // +0x19c
    matrix3x4_t m_matCameraToWorld;     // +0x1a8
    matrix3x4_t m_matWorldToView;       // +0x1d8
    VMatrix m_matViewToProjection;      // +0x208
    VMatrix m_matProjectionToView;      // +0x248
    VMatrix m_matWorldToProjection;     // +0x288
    VMatrix m_matProjectionToWorld;     // +0x2c8
    bool m_bUseCustomProjection;        // +0x308
    VMatrix m_matCustomProjection;      // +0x30c
    float m_flLODScale;                 // +0x34c
    float m_flTanHalfFOV;               // +0x350
    float m_flClipBounds[7];            // +0x354..+0x370
};
static_assert(offsetof(CFrustum, m_Frustum) == 0x30, "CFrustum::m_Frustum");
static_assert(offsetof(CFrustum, m_vecForward) == 0x184, "CFrustum::m_vecForward");
static_assert(offsetof(CFrustum, m_matCameraToWorld) == 0x1a8, "CFrustum::m_matCameraToWorld");
static_assert(offsetof(CFrustum, m_matWorldToView) == 0x1d8, "CFrustum::m_matWorldToView");
static_assert(offsetof(CFrustum, m_matViewToProjection) == 0x208, "CFrustum::m_matViewToProjection");
static_assert(offsetof(CFrustum, m_bUseCustomProjection) == 0x308, "CFrustum::m_bUseCustomProjection");
static_assert(offsetof(CFrustum, m_matCustomProjection) == 0x30c, "CFrustum::m_matCustomProjection");
static_assert(sizeof(CFrustum) == 0x370, "CFrustum size");
