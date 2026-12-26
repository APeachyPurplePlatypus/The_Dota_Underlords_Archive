// src: RTTI (.?AVCMultiSource@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_multi_source.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CMultiSource methods (2 RVAs / 224 B):
//   GetHierarchyTransmitFlagsImpl (0x882370, 95 B), IsTriggered (0x882a00, 129 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_multi_source.h"

// server.dll:0x882370 (95 B)
uint32_t CMultiSource::GetHierarchyTransmitFlagsImpl() {
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    CBaseEntity* pMoveParent = pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
    uint32_t nFlags;
    if (pMoveParent) {
        nFlags = pMoveParent->GetHierarchyTransmitFlags() & 0x8Fu;
        pMoveParent->IsPlayer();
    } else {
        nFlags = 0x80u;
    }
    nFlags &= ~0x80u;
    return nFlags | 0x10000000u;
}

// server.dll:0x882a00 (129 B)
bool CMultiSource::IsTriggered(CBaseEntity* pActivator) {
    int32_t i = 0;
    if ((m_spawnflags & 1u) != 0) {
        return false;
    }
    while (i < m_iTotal && m_rgTriggered[i] != 0) {
        ++i;
    }
    if (i != m_iTotal) {
        return false;
    }
    if (m_globalstate) {
        IGlobalStateManager* pMgr = &g_GlobalStateManager;
        int32_t nIdx = pMgr->GetIndex(m_globalstate);
        if (pMgr->GetState(nIdx) != 1) {
            return false;
        }
    }
    return true;
}
