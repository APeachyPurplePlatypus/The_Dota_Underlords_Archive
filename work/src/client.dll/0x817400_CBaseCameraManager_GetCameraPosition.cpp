// src: RTTI .?AVCBaseCameraManager@@ (vtable client.dll:0xe834b0): slot 20 (0x817400) and slot 21 (0x817540).
//      Both blend a value of the previous camera into the active one while a transition runs. // guess: names
#include "../../include/source2/client_entities.h"
#include "../../include/source2/mathlib/vector_inlines.h"
#include "../../include/source2/client_dac_camera_manager.h"


// public SDK mathlib/mathlib.h
template <class T>
static inline T Lerp(float flPercent, const T& A, const T& B)
{
    return A + (B - A) * flPercent;
}

// client.dll:0x817400 (311 B)
const Vector& CBaseCameraManager::GetCameraPosition()
{
    if (!m_pActiveCamera)
        return vec3_origin;

    static Vector s_vResult;
    if (IsTransitioning()) {
        s_vResult = Lerp(GetTransitionFraction(), m_pPreviousCamera->GetCameraPosition(), m_pActiveCamera->GetCameraPosition());
    } else {
        s_vResult = m_pActiveCamera->GetCameraPosition();
    }
    return s_vResult;
}

// client.dll:0x817540 (311 B)
const Vector& CBaseCameraManager::GetCameraTarget()
{
    if (!m_pActiveCamera)
        return vec3_origin;

    static Vector s_vResult;
    if (IsTransitioning()) {
        s_vResult = Lerp(GetTransitionFraction(), m_pPreviousCamera->GetCameraTarget(), m_pActiveCamera->GetCameraTarget());
    } else {
        s_vResult = m_pActiveCamera->GetCameraTarget();
    }
    return s_vResult;
}
