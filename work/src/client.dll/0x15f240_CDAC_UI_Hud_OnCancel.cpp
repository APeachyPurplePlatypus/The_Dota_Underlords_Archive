// src: RTTI (.?AVCDAC_UI_Hud@@, .?AVCUIEvent0@panorama@@, .?AVCDAC_UI_Shop@@);
//      registered by CDAC_UI_Hud ctor (client.dll:0x14e700 at 0x14edc3);
//      str "ScoreboardVisible", "Visible";
//      events "DACHideScoreboard" (0x10a8f78), "DACCloseShop" (0x10a95cc),
//             "DACReturnFromSpectating" (0x10a8cfc), "DACToggleMenuButtons" (0x137560).
#define CLIENT_DLL
#include "source2/tier0_memalloc.h"
#include "source2/dac_client_player_states.h"
#include "source2/client_panorama_hud_overlay_event_parsers.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_panorama_uievent_factories.h"
#include "source2/client_ui_shop.h"
#include "source2/panorama/iuiengine.h"

extern CUIEventType g_EventType_DACReturnFromSpectating; // src: client.dll:0x10a8cfc

// src: client.dll:0x6737a0 (inlined here by /Ob3)
bool CDACClientSimulation::IsLocalPlayerSpectating() const {
    if (!IsLocalPlayerAlive())
        return true;
    return GetLocalPlayerSlot().m_nSlot == 0;
}

// src: guess - CDAC_UI_Hud::OnCancel (client.dll:0x15f240, 802 B)
bool CDAC_UI_Hud_OnCancel(CDAC_UI_Hud* pHud) {
    uint8_t spectatedSlot = g_DACClientSimulation.m_nUnkc09;
    PlayerSlot_t localSlot = g_DACClientSimulation.GetLocalPlayerSlot();

    if (pHud->m_pPanel->HasClass("ScoreboardVisible")) {
        panorama::IUIEngine* pEngine = g_pUIEngine;
        pEngine->DispatchEvent(new panorama::CUIEvent0(panorama::g_EventType_DACHideScoreboard, nullptr));
        return true;
    }

    if (g_pDACShopPanel->m_pPanel->HasClass("Visible")) {
        panorama::IUIEngine* pEngine = g_pUIEngine;
        pEngine->DispatchEvent(new panorama::CUIEvent0(panorama::g_EventType_DACCloseShop, nullptr));
        return true;
    }

    if (spectatedSlot != localSlot.m_nSlot && !g_DACClientSimulation.IsLocalPlayerSpectating()) {
        panorama::IUIEngine* pEngine = g_pUIEngine;
        pEngine->DispatchEvent(new panorama::CUIEvent0(g_EventType_DACReturnFromSpectating, nullptr));
        return true;
    }

    panorama::IUIEngine* pEngine = g_pUIEngine;
    pEngine->DispatchEvent(CreateUIEvent_DACToggleMenuButtons(pHud));
    return true;
}
