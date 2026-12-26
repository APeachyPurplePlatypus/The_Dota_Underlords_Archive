#pragma once
// src: RTTI .?AVCDAC_UI_RoundStart@@ (client.dll), constructor 0x1eb2a0, destructor 0x1eb5b0, factory 0x1ea800 (0x58 bytes);
//      str "file://{resources}/layout/dac_ui_round_start.xml"
#include <stddef.h>
#include <stdint.h>

#include "client_ui_banner_paintin.h"
#include "panorama_panel2d.h"
#include "tier1/utlvector.h"

struct DACMatchStateChange_t; // client_dac_match_state.h

// One line of gold (or the free reroll) that the round start counts up. Built by client.dll:0x1ebd00.
// guess: names, from the calls of 0x1ebd00 ("UL_UI.Round_Start_CoinTickup", "ShowFreeReroll", "freereroll").
struct RoundStartTickup_t {
    const char* m_pszShowClass;     // +0x00
    const char* m_pszVariable;      // +0x08 dialog variable and attribute that hold the shown number
    int32_t m_nStart;               // +0x10
    int32_t m_nEnd;                 // +0x14
    const char* m_pszLabelVariable; // +0x18 optional, with m_pszLabel
    const char* m_pszLabel;         // +0x20
    const char* m_pszSound;         // +0x28
};
static_assert(sizeof(RoundStartTickup_t) == 0x30, "RoundStartTickup_t size");

class CDAC_UI_RoundStart : public panorama::CPanel2D {
public:
    CDAC_UI_RoundStart(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1eb2a0
    virtual ~CDAC_UI_RoundStart() override;                                  // src: client.dll:0x1eb5b0

    // Handlers registered by the constructor. guess: names from the events (the argument lists of the ones without a
    // source are not declared yet).
    bool OnMatchStateChanged(const DACMatchStateChange_t& change); // src: client.dll:0x1ec010 event "DACMatchStateChanged"
    bool OnShowRoundStartBanner(); // src: client.dll:0x1ec260 event "DACShowRoundStartBanner"
    bool OnAddNextGoldPanel();     // src: client.dll:0x1ecc40 event "DACAddNextGoldPanel"
    bool OnRoundStartEnd();        // src: client.dll:0x1eca70 event "DACRoundStartEnd"
    bool OnRoundStartDismiss();    // src: client.dll:0x1eca40 event "DACRoundStartDismiss"
    bool OnDevShowRoundStart();    // src: client.dll:0x1eb660 event "DACDevShowRoundStart"
    bool OnPlayerCombatResult();   // src: client.dll:0x1eb8f0 event "DACPlayerCombatResult"
    bool OnRoundStartKill();       // src: client.dll:0x1ecc20 event "DACRoundStartKill"
    bool OnClosePopOvers();        // src: client.dll:0x1eca60 event "DACClosePopOvers"
    bool OnStartTickupSequence(int nTickup, float flDelay); // src: client.dll:0x1ebea0 event "DACStartTickupSequence"

    // guess: name. All lines appear within half a second.
    float GetTickupInterval() const { return m_vecTickups.Count() ? 0.5f / m_vecTickups.Count() : 0.5f; }

    float m_flStartTime;                          // +0x20 guess: name (constructor -1)
    float m_flDuration;                           // +0x24 guess: name (constructor 4)
    bool m_bShowing;                              // +0x28 guess: name
    bool m_bDevRoundStart;                        // +0x29 guess: name (set by the developer event)
    CDAC_UI_Banner_Paintin* m_pRoundStartAnim;    // +0x30 child "RoundStartAnimation"
    int32_t m_nNextTickup;                        // +0x38 guess: name
    CUtlVector<RoundStartTickup_t> m_vecTickups;  // +0x40
};
static_assert(offsetof(CDAC_UI_RoundStart, m_pRoundStartAnim) == 0x30, "CDAC_UI_RoundStart::m_pRoundStartAnim");
static_assert(offsetof(CDAC_UI_RoundStart, m_vecTickups) == 0x40, "CDAC_UI_RoundStart::m_vecTickups");
static_assert(sizeof(CDAC_UI_RoundStart) == 0x58, "CDAC_UI_RoundStart size");
