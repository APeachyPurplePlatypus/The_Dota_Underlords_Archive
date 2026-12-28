// client.dll:0x1ccb70: CDAC_UI_Popup_PuzzleVictory, vtable slot 79 (RTTI), str "UL_MusicStinger.PuzzleComplete"
#include "include/client_dac_ui_popups_simple.h"
#include "source2/interfaces/isoundopsystem.h"

void CDAC_UI_Popup_PuzzleVictory::PlayMusicStinger() {
    if (g_pSoundOpSystem) {
        uint32_t nGuid;
        g_pSoundOpSystem->StartSoundEvent(&nGuid, "UL_MusicStinger.PuzzleComplete");
    }
}
