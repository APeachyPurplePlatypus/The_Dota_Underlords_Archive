#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib/camera.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/mathlib_fov_p25.h"

static void WritePlaneCorners(Vector* corners, const Vector& center, const Vector& right, const Vector& up) {
    corners[0] = center + right - up;
    corners[1] = center - right - up;
    corners[2] = center + right + up;
    corners[3] = center - right + up;
}

// src: guess - client.dll:0xae53f0 writes four corners each for the near and far planes.
void CFrustum::ComputeFrustumCorners(Vector* corners, const Vector& forward, const Vector& right, const Vector& up) const {
    constexpr float halfExtent = 0.5f;
    constexpr float orthographicFov = -1.0f;
    constexpr float halfDegreesToRadians = 0.00872664619f;
    constexpr int cornersPerPlane = 4;
    const Vector nearCenter = m_camera.m_origin + forward * m_flNearPlane;
    const Vector farCenter = m_camera.m_origin + forward * m_flFarPlane;
    Vector nearRight, nearUp, farRight, farUp;
    if (m_flFOV == orthographicFov) {
        farRight = nearRight = right * (m_flOrthoWidth * halfExtent);
        farUp = nearUp = up * (m_flOrthoHeight * halfExtent);
    } else {
        const float tangent = V_tanf(m_flFOV * halfDegreesToRadians);
        const float inverseAspect = 1.0f / m_flAspect;
        const float nearHalfWidth = tangent * m_flNearPlane;
        const float farHalfWidth = tangent * m_flFarPlane;
        nearRight = right * nearHalfWidth;
        nearUp = up * (nearHalfWidth * inverseAspect);
        farRight = right * farHalfWidth;
        farUp = up * (farHalfWidth * inverseAspect);
    }
    WritePlaneCorners(corners, nearCenter, nearRight, nearUp);
    WritePlaneCorners(corners + cornersPerPlane, farCenter, farRight, farUp);
}
