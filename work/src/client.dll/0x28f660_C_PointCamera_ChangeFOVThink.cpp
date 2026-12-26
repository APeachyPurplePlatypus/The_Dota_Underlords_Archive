// src: RTTI .?AVC_PointCamera@@; str "ChangeFOV" (the input at client.dll:0x28f4e0 registers this think)
// C_PointCamera::ChangeFOVThink (client.dll:0x28f660): moves m_FOV toward m_TargetFOV at m_DegreesPerSecond,
// re-thinking every 0.05 s and clearing the think once the target is reached.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast (game area).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w156_client_point_camera.h"

// client.dll:0x28f660
void C_PointCamera::ChangeFOVThink()
{
    FUN_25bd40(this, ReadClientCurTime() + 0.05, nullptr);

    float newFOV = m_FOV + m_DegreesPerSecond * 0.05;

    if (m_DegreesPerSecond < 0) {
        if (newFOV <= m_TargetFOV) {
            newFOV = m_TargetFOV;
            FUN_25ba60(this, nullptr, 0.0f, nullptr, nullptr);
        }
    } else {
        if (newFOV >= m_TargetFOV) {
            newFOV = m_TargetFOV;
            FUN_25ba60(this, nullptr, 0.0f, nullptr, nullptr);
        }
    }

    if (m_FOV != newFOV)
        m_FOV = newFOV;
}
