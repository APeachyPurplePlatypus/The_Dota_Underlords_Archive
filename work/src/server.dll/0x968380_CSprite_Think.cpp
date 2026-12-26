// src: RTTI (.?AVCSprite@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSprite 0x6a8, m_flDieTime @ +0x650 via CSprite_think.h);
//      FUN_00968380, FUN_00968840, FUN_009688b0 (CSprite datadesc think / effect methods, table at 0x965df5).
// Reconstructed CSprite methods (3 RVAs): AnimateThink (0x968380, 192 B), TurnOff (0x968840, 91 B),
//   Toggle (0x9688b0, 110 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/CSprite_think.h"

static int32_t s_nSpriteUpdateTransmitDepth; // src: server.dll:0x1298bdc

// server.dll:0x968380 (192 B)
void CSprite::FUN_00968380() {
    float flCurTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    if (flCurTime > m_flDieTime) {
        FUN_00b2b7e0(g_pEntitySystemRemove, this);
        return;
    }
    FUN_009681a0();
    SetNextThink(!gpGlobals ? 0.0f : gpGlobals->GetCurTime(), nullptr);
}

// server.dll:0x968840 (91 B)
void CSprite::TurnOff() {
    SetEffects(static_cast<int>(m_fEffects | 0x20u));
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nSpriteUpdateTransmitDepth;
        UpdateTransmitState();
        --s_nSpriteUpdateTransmitDepth;
    }
    SetNextThink(-1.0f, nullptr);
}

// server.dll:0x9688b0 (110 B)
void CSprite::Toggle() {
    if (!IsEffectActive(0x20u)) {
        SetEffects(static_cast<int>(m_fEffects | 0x20u));
        if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
            ++s_nSpriteUpdateTransmitDepth;
            UpdateTransmitState();
            --s_nSpriteUpdateTransmitDepth;
        }
        SetNextThink(-1.0f, nullptr);
    } else {
        TurnOn();
    }
}
