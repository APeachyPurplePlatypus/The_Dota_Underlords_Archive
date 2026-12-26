// src: RTTI C_FogController (vtable 0xd6bd28 slot 7 = client.dll:0x28a570);
//      copies the primary/secondary fog colors and skybox factor into their lerp targets
//      after the base spawn path (same shape as the fog controller Activate in the Source SDK).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/qwen_fogparams.h"

// client.dll:0x28a570
void C_FogController::FUN_28a570(CEntityKeyValues* pKeyValues) {
    FUN_a69540(this, pKeyValues);
    Spawn(pKeyValues);
    m_fog.colorPrimaryLerpTo = m_fog.colorPrimary;
    m_fog.colorSecondaryLerpTo = m_fog.colorSecondary;
    m_fog.skyboxFogFactorLerpTo = m_fog.skyboxFogFactor;
}
