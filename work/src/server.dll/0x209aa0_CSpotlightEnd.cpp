// src: RTTI (.?AVCSpotlightEnd@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_spotlight_end.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CSpotlightEnd method (1 RVA / 95 B, exact-refs):
//   GetHierarchyTransmitFlags (0x209aa0, 95 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_spotlight_end.h"

// server.dll:0x209aa0 (95 B)
uint32_t CSpotlightEnd::GetHierarchyTransmitFlags() {
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    CBaseEntity* pMoveParent = pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
    uint32_t nFlags;
    if (pMoveParent) {
        nFlags = pMoveParent->GetHierarchyTransmitFlags() & 0x8fu;
        pMoveParent->IsPlayer();
    } else {
        nFlags = 0x80u;
    }
    nFlags &= ~0x80u;
    nFlags |= 0x80000000u;
    return nFlags;
}
