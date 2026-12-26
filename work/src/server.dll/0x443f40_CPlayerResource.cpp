// src: RTTI (.?AVCPlayerResource@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_player_resource.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPlayerResource methods (2 RVAs / 221 B):
//   GetHierarchyTransmitFlags (0x443f40, 114 B)
//   ResourceThink             (0x8fbdc0, 107 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_player_resource.h"

namespace {
inline uint32_t PlayerResource_GetBaseHierarchyTransmitFlags(CBaseEntity* pSelf) {
    CGameSceneNode* pParent = pSelf->m_pGameSceneNode->m_pParent;
    if (pParent && pParent->m_pOwner) {
        CBaseEntity* pOwner = static_cast<CBaseEntity*>(pParent->m_pOwner);
        uint32_t nFlags = pOwner->GetHierarchyTransmitFlags() & 0x8Fu;
        if (pOwner->IsPlayer()) {
            return nFlags | 0x80u;
        }
        return nFlags;
    }
    return 0x80u;
}
} // namespace

// server.dll:0x443f40 (114 B)
uint32_t CPlayerResource::GetHierarchyTransmitFlags() {
    return PlayerResource_GetBaseHierarchyTransmitFlags(this) | 0x80000000u;
}

// server.dll:0x8fbdc0 (107 B)
void CPlayerResource::ResourceThink() {
    ++m_nUpdateCounter;
    UpdatePlayerData();
    float flCurTime;
    if (!gpGlobals) {
        flCurTime = 0.0f;
    } else {
        flCurTime = gpGlobals->GetCurTime();
    }
    SetNextThink(flCurTime + 0.1f, nullptr);
}
