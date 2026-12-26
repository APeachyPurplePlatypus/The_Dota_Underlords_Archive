// src: RTTI (.?AVC_DACBoardBuddy@@ in client.dll:0x60b060)
// Reconstructed C_DACBoardBuddy methods: OnDataChanged.

#include "../../include/source2/client_dac_board_buddy.h"

void C_DACBoardBuddy::OnDataChanged(int32_t nUpdateType) {
    IBoardBuddySceneNode* pNode = static_cast<IBoardBuddySceneNode*>(static_cast<void*>(m_pGameSceneNode));
    pNode->EnsureAbsTransform();
    m_vDesiredPos.x = pNode->m_vecAbsOrigin.x;
    m_vDesiredPos.y = pNode->m_vecAbsOrigin.y;
    m_vDesiredPos.z = pNode->m_vecAbsOrigin.z;
    BoardBuddy_DynamicPropOnDataChanged(this, nUpdateType);
}
