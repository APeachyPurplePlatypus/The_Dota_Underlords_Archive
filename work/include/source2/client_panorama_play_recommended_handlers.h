#pragma once
// src: RTTI (.?AVCDAC_DB_Page_Play@@, .?AVCPanel2D@panorama@@ in client.dll)
//      str ("IsRecommended" @ 0xd10f48,
//           "SelectedMode" @ 0xd18ad8,
//           "SelectedModeTurboLocalBotDifficulty" @ 0xd18b40,
//           "SelectedModeTurboGCBotDifficulty" @ 0xd18b18,
//           "SelectedModeStandardLocalBotDifficulty" @ 0xd18b90,
//           "SelectedModeStandardGCBotDifficulty" @ 0xd18b68,
//           "SelectedModeDuosLocalBotDifficulty" @ 0xd18bd8,
//           "SelectedModeDuosGCBotDifficulty" @ 0xd18bb8)
//      client.dll:0x0bdaf0, 0x0d4fe0 (2 exact-refs Panorama UI handlers)
// Canonical Panorama UI recommended-panel sort comparator and Play page bot-difficulty handler
// (reads panorama_panel2d.h and client_panorama_switchclass_handlers.h read-only).

#include "client_ui_page.h"
#include "client_panorama_switchclass_handlers.h"

class CDACParty; // src: RTTI .?AVCDACParty@@

int ComparePanelsByRecommended(void* pUnused, panorama::CPanel2D* const* ppA, panorama::CPanel2D* const* ppB); // src: client.dll:0x0bdaf0

// src: RTTI (.?AVCDAC_DB_Page_Play@@)
class CDAC_DB_Page_Play : public CDAC_DB_Page {
public:
    // src: guess - layout from client_ui_panel_layouts.h and the "DuosIsLocked" test at 0x0d3750.
    bool m_bNeedsRefresh;
    int32_t m_nTurboMatchType;
    int32_t m_nTurboQueueType;
    int32_t m_nStandardMatchType;
    enum DuosState { NoParty, NeedBuddy, InvalidParty, NotReady, Ready } m_duosState;
    bool m_bDeleteSaveGame;
    bool m_bPartyWithBots;

    bool OnSelectPlayBotDifficultyMode(int32_t nMode); // src: client.dll:0x0d4fe0
    // Match-type / matchmaking-type selection handlers registered by the constructor (client.dll:0x0d24b0; real names
    // unknown). Merged from the private work/src/client.dll/include/w220_dac_db_page_play.h (leg2).
    void FUN_000d3750();                     // src: client.dll:0x0d3750 (refreshes the mode panels: "DuosIsLocked", "AutoSaveExists")
    bool FUN_000d55c0(int nMatchType);       // src: str "TurboMatchType"
    bool FUN_000d5620(int nMatchmakingType); // src: str "TurboMatchmakingType"
    bool FUN_000d5690(int nMatchType);       // src: str "StandardMatchType"
    bool FUN_000d56f0(int nMatchmakingType); // src: str "StandardMatchmakingType"
    bool FUN_000d5a70(int nMatchType);       // src: str "TrainingMatchType"

    // guess: names, from the event names of the registrations and the class each handler selects
    void RefreshDuosTeammate(CDACParty* pParty);     // src: client.dll:0x0d4a20 (every duos handler calls it with the current party)
    bool OnPlayDuosSetMatchType(int nMatchType);     // src: client.dll:0x0d5760, str "DuosMatchType"
    bool OnPlayDuosSetMatchmakingType(int nMatchmakingType); // src: client.dll:0x0d57d0, str "DuosMatchmakingType"
    bool OnPlayDuosSetTeammateType(int nTeammateType); // src: client.dll:0x0d5880, str "DuosTeammateType"
    bool OnPlayDuosToggleTeammateType();             // src: client.dll:0x0d5940, str "DuosTeammateToggle"
    bool OnPlayStandardToggleClassic();              // src: client.dll:0x0d5a00, str "StandardClassicToggle"
};
