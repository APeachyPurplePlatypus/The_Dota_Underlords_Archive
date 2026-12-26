// src: RTTI (.?AVCPointHMDAnchor@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_hmd_anchor.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPointHMDAnchor method (1 RVA / 114 B, exact-refs):
//   GetHierarchyTransmitFlags (0x8fe6c0, 114 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_point_hmd_anchor.h"

namespace {
inline uint32_t HmdAnchor_GetBaseHierarchyTransmitFlags(CBaseEntity* pSelf) {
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

// server.dll:0x8fe6c0 (114 B)
uint32_t CPointHMDAnchor::GetHierarchyTransmitFlags() {
    return HmdAnchor_GetBaseHierarchyTransmitFlags(this) | 0x100u;
}
