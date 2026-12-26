// src: str "TogglePanel", "HeropediaPopupSwitch", "SwitchHeroes" (client.dll:0x1bf240); class from the caller, the constructor 0x1beda0.
#define CLIENT_DLL
#include "source2/dac_client_player_states.h"
#include "source2/client_ui_popup_heropedia.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, const CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9

// client.dll:0x1bf240
void CDAC_UI_Popup_Heropedia::ShowHeroes() {
    if (panorama::CPanel2D* pTogglePanel = FindChildInLayoutFile("TogglePanel")) {
        PlayerSlot_t selected = g_LocalPlayerSlot;
        if (!selected.m_nSlot) {
            selected = GetLocalPlayerSlot();
            if (!selected.m_nSlot)
                selected.m_nSlot = 1;
        }
        PlayerSlot_t slot = selected;
        int i = g_mapDACPublicPlayerStates.Find(slot);
        const CMsgPublicPlayerState* pPlayerState = i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
        pTogglePanel->m_pPanel->SetVisible(pPlayerState != nullptr);
    }
    m_pHeroPanel->EnsurePopulated();
    m_pHeroPanel->SetViewMode(1, m_pToggleOwnedHeroes->m_pPanel->IsSelected());
    m_pPanel->SwitchClass("HeropediaPopupSwitch", "SwitchHeroes");
}
