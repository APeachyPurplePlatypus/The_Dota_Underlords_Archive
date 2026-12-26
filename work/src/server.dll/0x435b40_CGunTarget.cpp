// src: RTTI (.?AVCGunTarget@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_gun_target.h);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_trigger.h and server_entities.h read-only.
// Reconstructed Source 2 server CGunTarget methods (2 RVAs / 311 B):
//   BodyTarget (0x435b40, 63 B), OnTakeDamage (0x866380, 248 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gun_target.h"

namespace {
inline CEntityIdentity* GunTarget_GetIdentity(uint32_t nIdx) {
    uint32_t nChunk = nIdx >> 9;
    if (nChunk >= 64u) {
        return nullptr;
    }
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nChunk];
    if (!pChunk) {
        return nullptr;
    }
    return &pChunk[nIdx & 0x1FFu];
}

inline CBaseEntity* GunTarget_ResolveHandle(CBaseHandle h) {
    uint32_t nHandle = h.m_Index;
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = GunTarget_GetIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        return pId->m_pInstance;
    }
    return nullptr;
}
} // namespace

// server.dll:0x435b40 (63 B)
Vector CGunTarget::BodyTarget() {
    return m_pGameSceneNode->GetAbsOrigin();
}

// server.dll:0x866380 (248 B)
int32_t CGunTarget::OnTakeDamage(const CTakeDamageInfo& info) {
    if (m_iHealth > 0) {
        SetHealth(static_cast<int32_t>(static_cast<float>(m_iHealth) - info.m_flDamage));
        if (m_iHealth <= 0) {
            SetHealth(0);
            Stop();
            CBaseEntity* pInflictor = GunTarget_ResolveHandle(info.m_hInflictor);
            m_OnDeath.FireOutput(pInflictor, this);
        }
    }
    return 0;
}
