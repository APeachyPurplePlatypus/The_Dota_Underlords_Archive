#pragma once
// src: RTTI .?AVCDAC_UI_HudTopBar@@ (vtable client.dll:0xd29118); the constructor is expanded in the panel factory (client.dll:0x164620..0x16478f)
// guess: member names
#include "client_player_slot.h"
#include "panorama_panel2d.h"

class CDAC_UI_HudTopBar : public panorama::CPanel2D {
public:
    virtual ~CDAC_UI_HudTopBar();

    bool OnPlayerCombatResult(PlayerSlot_t nSlot, int nResult); // src: client.dll:0x164d90 event "DACPlayerCombatResult"; guess: second parameter (unused)
    void UpdateCombatState(); // src: client.dll:0x164fa0; guess: name

    int32_t m_nUnk20;                    // +0x20
    bool m_bUnk24;                       // +0x24
    bool m_bLocalPlayerCombatOver;       // +0x25
    bool m_bUnk26;                       // +0x26
    panorama::CPanel2D* m_pTimeRemaining; // +0x28 child "TimeRemaining"
    panorama::CPanel2D* m_pTimerBar;     // +0x30 child "TimerBar"
};
static_assert(offsetof(CDAC_UI_HudTopBar, m_bLocalPlayerCombatOver) == 0x25, "CDAC_UI_HudTopBar::m_bLocalPlayerCombatOver");
static_assert(offsetof(CDAC_UI_HudTopBar, m_pTimerBar) == 0x30, "CDAC_UI_HudTopBar::m_pTimerBar");
static_assert(sizeof(CDAC_UI_HudTopBar) == 0x38, "CDAC_UI_HudTopBar size");
