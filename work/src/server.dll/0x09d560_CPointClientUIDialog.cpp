// src: RTTI (.?AVCPointClientUIDialog@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_clientui_dialog.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPointClientUIDialog methods (1 RVA / 206 B):
//   GetHierarchyTransmitFlagsImpl (0x09d560, 206 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_point_clientui_dialog.h"

namespace {
// forceinline: CBaseEntity::GetHierarchyTransmitFlags base helper inlined in both branches (server.dll:0x09d560)
__forceinline uint32_t Dialog_GetBaseHierarchyTransmitFlags(CBaseEntity* pSelf) {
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

// server.dll:0x09d560 (206 B)
uint32_t CPointClientUIDialog::GetHierarchyTransmitFlagsImpl() {
    if (m_bActive) {
        return Dialog_GetBaseHierarchyTransmitFlags(this) | 1u;
    }
    return Dialog_GetBaseHierarchyTransmitFlags(this);
}
