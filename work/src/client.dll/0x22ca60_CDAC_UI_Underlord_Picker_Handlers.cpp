// src: RTTI .?AVCDAC_UI_Underlord_Picker@@ (client.dll): event handlers registered by the constructor client.dll:0x22b4a0.
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_underlord_picker.h"

// client.dll:0x22ca60; events "DACPrivatePlayerStateUpdated" and "DACForceUnderlordUpdate" (one folded body)
bool CDAC_UI_Underlord_Picker::OnPrivatePlayerStateUpdated() {
    UpdateUnderlordChoices();
    return true;
}

bool CDAC_UI_Underlord_Picker::OnForceUnderlordUpdate() {
    UpdateUnderlordChoices();
    return true;
}

// client.dll:0x22ca70; event "DACDevShowUnderlordPicker"
bool CDAC_UI_Underlord_Picker::OnDevShowUnderlordPicker(bool bOpen) {
    m_bOpen = bOpen;
    UpdateUnderlordChoices();
    return true;
}
