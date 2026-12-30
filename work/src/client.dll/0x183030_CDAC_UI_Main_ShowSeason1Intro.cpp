#define PANORAMA_GAME_INLINE_NEW
#include "source2/tier0_memalloc.h"
#include "source2/client_ui_main.h"
#include "source2/client_ui_active_popup_manager.h"
#include "source2/client_ui_popup_season1_intro.h"
#include "source2/client_panorama_party_match_event_parsers.h"

// src: guess - handler registered for DACShowSeason1Intro at client.dll:0x17973a.
bool CDAC_UI_Main::ShowSeason1Intro() {
    CUI_PopupManager* pManager = GetActivePopupManager(g_vecRootPanels.Count());
    if (!pManager)
        return true;

    // The constructor takes the active root's manager at allocation time.
    auto* pPopup = new CDAC_UI_Popup_Season1Intro(GetActivePopupManager(g_vecRootPanels.Count()));
    pPopup->m_pOnCloseEvent = CreateUIEvent_DACOnSeason1IntroClosed(this);
    pManager->AddPopup(pPopup);
    return true;
}
