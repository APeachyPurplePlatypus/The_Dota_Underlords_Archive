// src: RTTI (.?AVCDAC_UI_Hud@@, .?AVCDAC_UI_Shop@@, .?AVCDAC_UI_Turbo_Shop@@);
//      str "Visible", "ShopVisible", "IsLocalPlayerSpectating",
//          "TurboShopVisible", "UnderlordPickerVisible", "HasntOpenedShop".
#define CLIENT_DLL
#include "source2/dac_client_player_states.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/client_ui_shop.h"

extern panorama::CPanel2D* g_pPuzzleShopPanel;      // src: client.dll:0x1181688; guess: name
extern panorama::CPanel2D* g_pUnderlordPickerPanel; // src: client.dll:0x1181850; guess: name

// src: client.dll:0x6737a0 (inlined here by /Ob3)
bool CDACClientSimulation::IsLocalPlayerSpectating() const {
    if (!IsLocalPlayerAlive())
        return true;
    return GetLocalPlayerSlot().m_nSlot == 0;
}

// src: guess - CDAC_UI_Hud::OnHudUpdate (client.dll:0x1588c0, 437 B)
bool CDAC_UI_Hud_OnHudUpdate(CDAC_UI_Hud* pHud) {
    pHud->UpdateSelectedPlayerData();

    bool bShopVisible = g_pDACShopPanel->m_pPanel->HasClass("Visible")
        || (g_pPuzzleShopPanel && g_pPuzzleShopPanel->m_pPanel->HasClass("Visible"));
    pHud->m_pPanel->SetHasClass("ShopVisible", bShopVisible);
    pHud->m_pPanel->SetHasClass("IsLocalPlayerSpectating", g_DACClientSimulation.IsLocalPlayerSpectating());
    bool bTurboShopVisible = CDAC_UI_Turbo_Shop::s_pInstance->m_pPanel->HasClass("Visible");
    pHud->m_pPanel->SetHasClass("TurboShopVisible", bTurboShopVisible);

    bool bUnderlordPickerVisible = g_pUnderlordPickerPanel->m_pPanel->HasClass("Visible");
    pHud->m_pPanel->SetHasClass("UnderlordPickerVisible", bUnderlordPickerVisible);
    if (bShopVisible) {
        pHud->m_pPanel->RemoveClass("HasntOpenedShop");
    }
    return true;
}
