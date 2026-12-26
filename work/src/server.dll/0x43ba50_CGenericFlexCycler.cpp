// src: RTTI (.?AVCGenericFlexCycler@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_generic_flex_cycler.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CGenericFlexCycler hierarchy transmit method (1 RVA / 112 B):
//   GetHierarchyTransmitFlagsImpl (0x43ba50, 112 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_generic_flex_cycler.h"

namespace {
inline uint32_t FlexCycler_GetBaseHierarchyTransmitFlags(CBaseEntity* pSelf) {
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

// server.dll:0x43ba50 (112 B)
uint32_t CGenericFlexCycler::GetHierarchyTransmitFlagsImpl() {
    return FlexCycler_GetBaseHierarchyTransmitFlags(this) | 1u;
}
