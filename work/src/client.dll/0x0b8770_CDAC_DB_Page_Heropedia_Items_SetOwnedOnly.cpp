// src: str "ItemsPanelSwitch", "TierPageSwitch", "NamePageSwitch" (client.dll:0xb8770); shows every item of the by-name list or only
//      the ones the local player has.
#define CLIENT_DLL
#include <stdlib.h>
#include "source2/dac_client_player_states.h"
#include "source2/client_db_page_heropedia_heroes.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/panorama/panel_children.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, const CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9

inline bool CDAC_DB_Page_Heropedia_Items_ByName::SetOwnedOnly(bool bOwned) {
    for (panorama::CPanel2D* pItem : panorama::PanelChildren<panorama::CPanel2D>{m_pItemList}) {
        const int nItemID = atoi(pItem->m_pPanel->GetID());
        const DACItemDef* pItemDef = g_pDACGameManager->FindItemDefinition(nItemID);
        pItem->m_pPanel->SetVisible(true);

        PlayerSlot_t slot = g_LocalPlayerSlot;
        int i = g_mapDACPublicPlayerStates.Find(slot);
        const CMsgPublicPlayerState* pPlayerState = i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
        if (pPlayerState && bOwned) {
            pItem->m_pPanel->SetVisible(false);
            for (const CMsgItemSlot& itemSlot : pPlayerState->item_slots()) {
                if (itemSlot.item_id() == pItemDef->m_nID) {
                    pItem->m_pPanel->SetVisible(true);
                    break;
                }
            }
        }
    }
    return false;
}

// client.dll:0xb8770
bool CDAC_DB_Page_Heropedia_Items::SetOwnedOnly(bool bOwned) {
    Show();
    m_pNamePage->EnsurePopulated();
    m_nViewMode = 0;
    m_pPanel->SwitchClass("ItemsPanelSwitch", "NamePageSwitch");
    return m_pNamePage->SetOwnedOnly(bOwned);
}
