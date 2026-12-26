// src: RTTI (.?AVCFuncRotating@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_func_rotating.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CFuncRotating methods (1 RVA / 205 B):
//   GetHierarchyTransmitFlags (0x7f8410, 205 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_func_rotating.h"

// server.dll:0x7f8410 (205 B, slot 18)
uint32_t CFuncRotating::GetHierarchyTransmitFlags() {
    if (m_iGlobalname.m_pString == nullptr) {
        CGameSceneNode* pParentNode = m_pGameSceneNode->m_pParent;
        CBaseEntity* pParent = pParentNode ? static_cast<CBaseEntity*>(pParentNode->m_pOwner) : nullptr;
        uint32_t nFlags;
        if (pParent) {
            nFlags = pParent->GetHierarchyTransmitFlags() & 0x8Fu;
            if (pParent->IsPlayer()) {
                nFlags |= 0x80u;
            }
        } else {
            nFlags = 0x80u;
        }
        return nFlags & ~0x80u;
    }
    CGameSceneNode* pParentNode = m_pGameSceneNode->m_pParent;
    CBaseEntity* pParent = pParentNode ? static_cast<CBaseEntity*>(pParentNode->m_pOwner) : nullptr;
    uint32_t nFlags;
    if (pParent) {
        nFlags = pParent->GetHierarchyTransmitFlags() & 0x8Fu;
        if (pParent->IsPlayer()) {
            nFlags |= 0x80u;
        }
    } else {
        nFlags = 0x80u;
    }
    return nFlags;
}
