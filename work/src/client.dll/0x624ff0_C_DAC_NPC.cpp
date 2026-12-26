// src: RTTI (.?AVC_DAC_NPC@@ in client.dll:0x624ff0)
// Reconstructed C_DAC_NPC::OnShadowEffectChanged.

#include "../../include/source2/client_dac_npc.h"

void C_DAC_NPC::OnShadowEffectChanged() {
    BaseEntity_OnShadowEffectChanged(this);
    CGameSceneNode* pChildNode = static_cast<CGameSceneNode*>(m_pGameSceneNode->m_pChild);
    if (pChildNode) {
        C_BaseEntity* pChild = static_cast<C_BaseEntity*>(pChildNode->m_pOwner);
        while (pChild) {
            pChild->OnShadowEffectChanged();
            CGameSceneNode* pNextNode = pChild->m_pGameSceneNode->m_pNextSibling;
            pChild = pNextNode ? static_cast<C_BaseEntity*>(pNextNode->m_pOwner) : nullptr;
        }
    }
}
