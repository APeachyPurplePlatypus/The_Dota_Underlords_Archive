// src: guess - the by-name page of the heropedia (this = +0x50 of CDAC_DB_Page_Heropedia_Heroes at the caller client.dll:0x1bf3be);
//      shows every hero of the list or only the ones the local player has on the board or bench.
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

// client.dll:0xb75f0
bool CDAC_DB_Page_Heropedia_Heroes_ByName::SetOwnedOnly(bool bOwned) {
    for (panorama::CPanel2D* pHero : panorama::PanelChildren<panorama::CPanel2D>{m_pHeroList}) {
        const int nUnitID = atoi(pHero->m_pPanel->GetID());
        const DACUnitDef* pUnitDef = g_pDACGameManager->FindUnitDefinition(nUnitID);
        pHero->m_pPanel->SetVisible(true);

        PlayerSlot_t slot = g_LocalPlayerSlot;
        int i = g_mapDACPublicPlayerStates.Find(slot);
        const CMsgPublicPlayerState* pPlayerState = i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
        if (pPlayerState && bOwned) {
            pHero->m_pPanel->SetVisible(false);
            for (const CMsgUnit& unit : pPlayerState->units()) {
                if (unit.unit_id() == pUnitDef->m_nID) {
                    pHero->m_pPanel->SetVisible(true);
                    break;
                }
            }
        }
    }
    return true;
}
