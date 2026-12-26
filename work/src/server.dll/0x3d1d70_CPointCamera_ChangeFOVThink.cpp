// src: RTTI .?AVCPointCamera@@; str "InputChangeFOV" (the input at server.dll:0x3d1bf0 registers this think)
// CPointCamera::ChangeFOVThink (server.dll:0x3d1d70): moves m_FOV toward m_TargetFOV at m_DegreesPerSecond,
// re-thinking every 0.05 s, clearing the think at the target; m_FOV is a networked variable (include/w145_netvar.h).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast (game area).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w156_server_point_camera.h"

// server.dll:0x3d1d70
void CPointCamera::ChangeFOVThink()
{
    SetNextThink((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.05, nullptr);

    float newFOV = m_FOV.Get() + m_DegreesPerSecond * 0.05;

    if (m_DegreesPerSecond < 0) {
        if (newFOV <= m_TargetFOV) {
            newFOV = m_TargetFOV;
            SetThink(nullptr, 0.0f, nullptr, nullptr);
        }
    } else {
        if (newFOV >= m_TargetFOV) {
            newFOV = m_TargetFOV;
            SetThink(nullptr, 0.0f, nullptr, nullptr);
        }
    }

    m_FOV.Set(newFOV);
}
