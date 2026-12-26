// src: RTTI (.?AVCBaseViewModel@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_viewmodel.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CBaseViewModel methods (3 RVAs / 410 B):
//   Spawn (0x7f0e60, 224 B), AddEffects (0x436640, 86 B), RemoveEffects (0x4365d0, 100 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_viewmodel.h"

static int32_t s_nViewModelUpdateTransmitDepth; // src: server.dll:0x1298bdc

static inline Vector ViewModel_MakeVec(float x, float y, float z) {
    Vector v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static inline float ViewModel_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

// server.dll:0x7f0e60 (224 B, slot 7)
void CBaseViewModel::Spawn() {
    Server_BaseViewModelBaseSpawn(this);
    {
        Server_SetCollisionBounds(
            &m_Collision,
            ViewModel_MakeVec(-8.0f, -4.0f, -2.0f),
            ViewModel_MakeVec(8.0f, 4.0f, 2.0f));
    }
    Server_SetCollisionSolidNone(&m_Collision);
    AddEffects(0x10);
    Server_SetEntityThinkTime(this, ViewModel_GetCurTime(), nullptr);
}

// server.dll:0x436640 (86 B, slot 267)
void CBaseViewModel::AddEffects(int32_t nEffects) {
    SetEffects(static_cast<int32_t>(m_fEffects | static_cast<uint32_t>(nEffects)));
    if ((nEffects & 0x20) != 0) {
        if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
            ++s_nViewModelUpdateTransmitDepth;
            UpdateTransmitState();
            --s_nViewModelUpdateTransmitDepth;
        }
    }
}

// server.dll:0x4365d0 (100 B, slot 268)
void CBaseViewModel::RemoveEffects(int32_t nEffects) {
    SetEffects(static_cast<int32_t>(m_fEffects & ~static_cast<uint32_t>(nEffects)));
    if ((nEffects & 0x20) != 0) {
        m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60u;
        if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
            ++s_nViewModelUpdateTransmitDepth;
            UpdateTransmitState();
            --s_nViewModelUpdateTransmitDepth;
        }
    }
}
