// src: str "DAC_UI.LevelUp"; registered by the CDAC_UI_Hud constructor client.dll:0x14e700 for the event "DACSelectedPlayerLeveledUp"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/dac_speech.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuisoundsystem.h"

// client.dll:0x158860
bool CDAC_UI_Hud::OnSelectedPlayerLeveledUp() {
    g_pUIEngine->UISoundSystem()->PlaySound("DAC_UI.LevelUp", 2, 1.0f, 0.5f, 1.0f);
    g_DACSpeech.SpeakLocalPlayerConcept(k_EDACResponseConcept_LevelUp);
    return true;
}
