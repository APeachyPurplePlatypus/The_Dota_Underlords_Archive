// src: RTTI .?AVCDAC_UI_DailyChallenge@@ (client.dll): event handlers registered by the constructor client.dll:0x11bbf0.
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_panels.h"

// client.dll:0x11be00; event "DACEventDataUpdated"
bool CDAC_UI_DailyChallenge::OnEventDataUpdated() {
    Refresh();
    return true;
}
