// src: RTTI (.?AVCEnvBeam@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvBeam m_active +0x6d8, m_life +0x6f8);
//      env_beam input table registration at server.dll:0x829f95.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/CEnvBeam.h"

static int32_t s_nBeamUpdateTransmitDepth; // src: server.dll:0x1298bdc

// server.dll:0x82b3a0 (175 B, chained: 0x82b3a0 + 0x82b3b6 + 0x82b449)
void CEnvBeam::TurnOff() {
    if (m_active) {
        m_active = 0;
        if (0.0f == m_life && static_cast<bool>((m_spawnflags >> 3) & 1) == false) {
            SetEffects(static_cast<int32_t>(m_fEffects | 0x20u));
            if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
                ++s_nBeamUpdateTransmitDepth;
                UpdateTransmitState();
                --s_nBeamUpdateTransmitDepth;
            }
        }
        SetNextThink(-1.0f, nullptr);
        SetThink(nullptr, 0.0f, nullptr, nullptr);
    }
}

// server.dll:0x82b450 (185 B, chained)
void CEnvBeam::InputToggle() {
    if (m_active) {
        m_active = 0;
        if (0.0f == m_life && static_cast<bool>((m_spawnflags >> 3) & 1) == false) {
            SetEffects(static_cast<int32_t>(m_fEffects | 0x20u));
            if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
                ++s_nBeamUpdateTransmitDepth;
                UpdateTransmitState();
                --s_nBeamUpdateTransmitDepth;
            }
        }
        SetNextThink(-1.0f, nullptr);
        SetThink(nullptr, 0.0f, nullptr, nullptr);
    } else {
        TurnOn();
    }
}
