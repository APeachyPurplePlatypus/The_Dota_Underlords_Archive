#pragma once
// CDAC_UI_PopupManager (client.dll game UI panel), laid out by worker p9 for its single-source link-time constructor and
// factory rows.  Conventions as in p5_dac_ui_panels.h (registration helpers: p8_event_registration.h): size from the factory
// allocation, event names from the registrar stubs of the event-type globals, child-pointer names from the ids the
// constructor looks up.  A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p8_event_registration.h"
#include "../../../include/source2/client_ui_popup_manager.h"

extern panorama::CPanoramaSymbol g_Event_DACShowHeroPopup; // src: client.dll:0x10a91c4
extern panorama::CPanoramaSymbol g_Event_DACShowHeropediaSynergyPopup; // src: client.dll:0x10a91bc
extern panorama::CPanoramaSymbol g_Event_DACShowPrestigeItemPopup; // src: client.dll:0x10a91b4
extern panorama::CPanoramaSymbol g_Event_DACShowItemPopup; // src: client.dll:0x10a91c0
extern panorama::CPanoramaSymbol g_Event_DACShowSynergyPopup; // src: client.dll:0x10a9160
extern panorama::CPanoramaSymbol g_Event_DACShowUnderlordAbilityPopup; // src: client.dll:0x10a9164
extern panorama::CPanoramaSymbol g_Event_DACShowSeason0IntroPopup; // src: client.dll:0x10a9168
extern panorama::CPanoramaSymbol g_Event_DACShowJullIntroPopup; // src: client.dll:0x10a916c
extern panorama::CPanoramaSymbol g_Event_DACShowTutorialIntroPopup; // src: client.dll:0x10a9170
extern panorama::CPanoramaSymbol g_Event_DACShowGameModePickerPopup; // src: client.dll:0x10a9174
extern panorama::CPanoramaSymbol g_Event_DACShowPuzzleVictoryPopup; // src: client.dll:0x10a9178
extern panorama::CPanoramaSymbol g_Event_DACShowWeeklyChallengePopup; // src: client.dll:0x10a91b8

// src: RTTI .?AVCDAC_UI_PopupManager@@ (vtable client.dll:0xd3b0e0), constructor 0x1c31a0, factory 0x1c3110 (0x40 bytes)
class CDAC_UI_PopupManager : public CUI_PopupManager {
public:
    CDAC_UI_PopupManager(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1c31a0
    virtual ~CDAC_UI_PopupManager();

    bool OnShowHeroPopup(int nHeroID); // src: client.dll:0x1c3690
    bool OnShowHeropediaSynergyPopup(); // src: client.dll:0x1c3710 (event DACShowHeropediaSynergyPopup carries 1 argument(s), not declared here)
    bool OnShowPrestigeItemPopup(); // src: client.dll:0x1c3a20 (event DACShowPrestigeItemPopup carries 2 argument(s), not declared here)
    bool OnShowItemPopup(); // src: client.dll:0x1c3ca0 (event DACShowItemPopup carries 1 argument(s), not declared here)
    bool OnShowSynergyPopup(); // src: client.dll:0x1c3cb0 (event DACShowSynergyPopup carries 2 argument(s), not declared here)
    bool OnShowUnderlordAbilityPopup(); // src: client.dll:0x1c3f90 (event DACShowUnderlordAbilityPopup carries 2 argument(s), not declared here)
    bool OnShowSeason0IntroPopup(); // src: client.dll:0x1c4220
    bool OnShowJullIntroPopup(); // src: client.dll:0x1c4380
    bool OnShowTutorialIntroPopup(); // src: client.dll:0x1c4520
    bool OnShowGameModePickerPopup(); // src: client.dll:0x1c4680
    bool OnShowPuzzleVictoryPopup(); // src: client.dll:0x1c4860
    bool OnShowWeeklyChallengePopup(); // src: client.dll:0x1c4af0

};
static_assert(sizeof(CDAC_UI_PopupManager) == 0x40, "CDAC_UI_PopupManager size");
