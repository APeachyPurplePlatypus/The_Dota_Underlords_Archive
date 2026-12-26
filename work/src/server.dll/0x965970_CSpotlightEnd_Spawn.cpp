// src: RTTI CSpotlightEnd (vtable slot 7 = Spawn); schema m_flLightScale +0x638
// Spawn override: base spawn, light scale 100, no movetype, then the transmit-state refresh.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w164_spotlight_end.h"

static int32_t s_nUpdateTransmitStateDepth; // src: server.dll:0x1298bdc (same file-static form as 0x86eaf0_CInfoIntermission.cpp)

// server.dll:0x965970 (139 B)
void CSpotlightEnd::Spawn(CEntityKeyValues* pKV) {
    CBaseEntity::Spawn(pKV);
    m_flLightScale.Set(100.0f);
    FUN_007d8f10(this, 0, 0);
    m_iEFlags |= 0x80;
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nUpdateTransmitStateDepth;
        UpdateTransmitState();
        --s_nUpdateTransmitStateDepth;
    }
}
