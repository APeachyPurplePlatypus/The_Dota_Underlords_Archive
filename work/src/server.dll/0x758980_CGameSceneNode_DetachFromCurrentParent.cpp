// src: RTTI (.?AVCGameSceneNode@@ in server.dll);
//      schema (work/schemas/server.dll.json: CGameSceneNode sizeof=0x160, m_pOwner +0x40, m_pParent +0x48,
//              m_pChild +0x50, m_pNextSibling +0x58, m_nParentAttachmentOrBone +0x124,
//              m_bForceParentToBeNetworked +0x128, m_nHierarchicalDepth +0x12b, m_nHierarchyType +0x12c);
//      header (source2/scene_node_ops_g14.h: CGameSceneNodeOps::DetachFromCurrentParent server.dll:0x758980).
// Reconstructed CGameSceneNodeOps::DetachFromCurrentParent (server.dll:0x758980, 339 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_entity_effects.h"
#include "source2/scene_node_ops_g14.h"

// src: schema (work/schemas/server.dll.json: CNetworkTransmitComponent::m_nTransmitStateOwnedCounter @ +0x12c,
//      CBaseEntity+0x16c); 8-bit bitfield packed into the 32-bit transmit state word.
struct CTransmitStateWord {
    uint32_t m_nTransmitStateOwnedCounter : 8;
    uint32_t m_nTransmitStateFlags : 24;
};
static_assert(sizeof(CTransmitStateWord) == 4, "CTransmitStateWord size");

// server.dll:0x758980 (339 B)
void CGameSceneNodeOps::DetachFromCurrentParent() {
    if (m_bForceParentToBeNetworked[0] && m_pParent) {
        CBaseEntity* pParentOwner = static_cast<CBaseEntity*>(m_pParent->m_pOwner);
        CTransmitStateWord* pTransmitState = reinterpret_cast<CTransmitStateWord*>(
            &pParentOwner->m_NetworkTransmitComponent.m_bTransmitStateCached);
        --pTransmitState->m_nTransmitStateOwnedCounter;
        if (pParentOwner->m_pEntity && !pTransmitState->m_nTransmitStateOwnedCounter) {
            ++s_nUpdateTransmitStateDepth;
            pParentOwner->UpdateTransmitState();
            --s_nUpdateTransmitStateDepth;
        }
    }

    if (m_nHierarchyType == 1) {
        CGlobalVarsBase* pGlobals = gpGlobals;
        float flCurTime = (!pGlobals) ? 0.0f : pGlobals->GetCurTime();
        static_cast<CBaseEntity*>(m_pOwner)->SetAnimTime(flCurTime, 0);
        InvalidateRecursive(0x80);
    }

    if (m_pAlignedData) {
        void** pAligned = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(m_pAlignedData) & ~uintptr_t(7));
        g_pMemAlloc->RegionFree(0x37, pAligned[-1]);
        m_pAlignedData = nullptr;
    }

    m_bForceParentToBeNetworked[1] &= static_cast<uint8_t>(~2u);
    m_nHierarchicalDepth = 0;
    m_nHierarchyType = 0;
    m_nParentAttachmentOrBone = -1;

    CGameSceneNode* pParent = m_pParent;
    if (pParent) {
        CGameSceneNode* pCur = static_cast<CGameSceneNode*>(pParent->m_pChild);
        CGameSceneNode* pPrev = nullptr;
        while (pCur) {
            if (pCur == this) {
                if (pPrev) {
                    pPrev->m_pNextSibling = m_pNextSibling;
                } else {
                    pParent->m_pChild = m_pNextSibling;
                }
                m_pParent = nullptr;
                m_pNextSibling = nullptr;
                return;
            }
            pPrev = pCur;
            pCur = pCur->m_pNextSibling;
        }
    }
}
