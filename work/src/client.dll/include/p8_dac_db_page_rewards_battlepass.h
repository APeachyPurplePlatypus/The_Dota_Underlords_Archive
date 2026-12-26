#pragma once
// CDAC_DB_Page_Rewards_BattlePass (client.dll game UI panel), laid out by worker p8 for its single-source link-time constructor and
// factory rows.  Conventions as in p5_dac_ui_panels.h (included for the registration helpers): size from the factory
// allocation, event names from the registrar stubs of the event-type globals, child-pointer names from the ids the
// constructor looks up.  A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p5_dac_ui_panels.h"
#include "../../../include/source2/client_ui_page.h"

extern panorama::CPanoramaSymbol g_Event_DACUserOnPurchaseScreen; // src: client.dll:0x10a90d4
extern panorama::CPanoramaSymbol g_Event_DACUserCompletedPurchase; // src: client.dll:0x10a90d8
extern panorama::CPanoramaSymbol g_Event_DACBattlepassRewardXpAnimationComplete; // src: client.dll:0x10a8590

#ifndef P8_UI_SOUND_HANDLE_T
#define P8_UI_SOUND_HANDLE_T
// guess: type name.  A 32-bit handle of a playing UI sound with a zeroing default constructor: panel constructors emit
// its zero store ahead of the plain zero members and load m_pPanel after it (a plain integer member gives the other
// order), and the owners hand the value to the sound system (client.dll:0x111bd30) to stop the sound.
class UISoundHandle_t {
public:
    UISoundHandle_t() : m_nValue(0) {}
    uint32_t m_nValue;
};
static_assert(sizeof(UISoundHandle_t) == 4, "UISoundHandle_t size");
#endif

// src: RTTI .?AVCDAC_DB_Page_Rewards_BattlePass@@ (vtable client.dll:0xd13650), constructor 0x0e0de0, factory 0x0e0d50 (0x40 bytes)
class CDAC_DB_Page_Rewards_BattlePass : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Rewards_BattlePass(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0e0de0

    // guess: name. Loads the page's content; the result is the transition mode, 0 when the page cannot be shown.
    int32_t PreparePage(bool bOpenPurchase); // src: client.dll:0xe0fa0
    bool OnUserOnPurchaseScreen(bool bOnPurchaseScreen); // src: client.dll:0xe1240
    bool OnUserCompletedPurchase(); // src: client.dll:0xe15e0
    bool OnRewardXpAnimationComplete(); // src: client.dll:0xe15f0

    panorama::CPanel2D* m_pBattlePassRewardLine; // +0x28 child "BattlePassRewardLine"
    panorama::CPanel2D* m_pBattlePassLevel; // +0x30 child "BattlePassLevel" of the reward line
    bool m_bOnPurchaseScreen;   // +0x38 guess: name
    bool m_bPurchaseCompleted;  // +0x39 guess: name (zeroed with +0x38)
    bool m_bXpAnimationPending; // +0x3a guess: name (set and cleared by the page update 0xe17d0)
    UISoundHandle_t m_hXpSound; // +0x3c guess: name (the page update 0xe17d0 stops it through the sound system
                                //       client.dll:0x111bd30, slot 66, and zeroes it)
};
static_assert(offsetof(CDAC_DB_Page_Rewards_BattlePass, m_hXpSound) == 0x3c, "CDAC_DB_Page_Rewards_BattlePass layout");
static_assert(sizeof(CDAC_DB_Page_Rewards_BattlePass) == 0x40, "CDAC_DB_Page_Rewards_BattlePass size");
