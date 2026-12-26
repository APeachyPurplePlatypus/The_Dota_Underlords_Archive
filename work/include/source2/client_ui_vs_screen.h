#pragma once
// The screen that shows the next opponent (moved from work/src/client.dll/include/p5_dac_ui_panels.h).
#include <stddef.h>
#include <stdint.h>

#include "client_player_slot.h"
#include "panorama_panel2d.h"

struct DACMatchStateChange_t; // source2/client_dac_match_state.h

// src: RTTI .?AVCDAC_UI_VSScreen@@ (vtable client.dll:0xd52430), constructor 0x23ac70, factory 0x23aae0 (0x30 bytes)
class CDAC_UI_VSScreen : public panorama::CPanel2D {
public:
    CDAC_UI_VSScreen(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x23ac70
    virtual ~CDAC_UI_VSScreen() {}

    bool OnHideVSScreen();        // src: client.dll:0x23aec0 (DACHideVSScreen and DACForceHideVSScreen)
    bool OnShowVSScreen();        // src: client.dll:0x23afd0 (DACShowVSScreen and DACForceShowVSScreen)
    bool OnMatchStateChanged(const DACMatchStateChange_t& change); // src: client.dll:0x23b690
    bool OnClosePopOvers();       // src: client.dll:0x23af90

    void UpdateEncounterRecord(); // src: guess - client.dll:0x23ca40, record against this opponent
    void SetPlayerOpponent(PlayerSlot_t opponentSlot); // src: guess - client.dll:0x23bda0 ("PlayerOpponent")
    void SetNeutralOpponent();                         // src: guess - client.dll:0x23bfa0 ("NeutralOpponent")
    void SetDuosOpponents();                           // src: guess - client.dll:0x23c2b0 ("DuosOpponent")

    PlayerSlot_t m_nPlayerSlot;   // +0x20 guess: name (one-byte player key, written by OnMatchStateChanged, looked up in
                             //       the player map by 0x23b890)
    PlayerSlot_t m_nOpponentSlot; // +0x21 guess: name (second one-byte key looked up by 0x23b890)
    bool m_bShowing;         // +0x22 guess: name (set by OnShowVSScreen, cleared by OnHideVSScreen)
    panorama::CPanel2D* m_pNeutralRoundImage; // +0x28 child "NeutralRoundImage"
};
static_assert(offsetof(CDAC_UI_VSScreen, m_pNeutralRoundImage) == 0x28, "CDAC_UI_VSScreen::m_pNeutralRoundImage");
static_assert(sizeof(CDAC_UI_VSScreen) == 0x30, "CDAC_UI_VSScreen size");
