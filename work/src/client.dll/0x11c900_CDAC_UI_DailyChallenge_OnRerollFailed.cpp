// src: RTTI .?AVCDAC_UI_DailyChallenge@@ (handler registered by the constructor client.dll:0x11bbf0 for
//      "DACDailyChallengeRerollFailed")
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_panels.h"
#include "source2/panorama/lazy_symbol.h"

// The first of the three status classes that the success handler client.dll:0x11c970 removes too.
extern panorama::CLazyPanoramaSymbol g_symRerollPending; // src: client.dll:0x11455e8; guess: name

// guess: name. The result that means the shown challenge is out of date.
const int k_nRerollResultRefresh = 8;

// client.dll:0x11c900
bool CDAC_UI_DailyChallenge::OnRerollFailed(int nResult) {
    m_pPanel->RemoveClass(g_symRerollPending.Get());
    if (nResult == k_nRerollResultRefresh)
        Refresh();
    return true;
}
