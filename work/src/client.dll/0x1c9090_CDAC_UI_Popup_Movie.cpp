// src: RTTI (.?AVCDAC_UI_Popup_Movie@@ in client.dll:0x1c9090)
// Reconstructed CDAC_UI_Popup_Movie::~CDAC_UI_Popup_Movie.

#include "../../include/source2/client_ui_popup_movie.h"

// client.dll:0x1c9090 (110 B)
CDAC_UI_Popup_Movie::~CDAC_UI_Popup_Movie() {
    int32_t nGroup = g_pPopupMovieAudioSystem->FindSoundMixGroup("Announcer");
    g_pPopupMovieAudioSystem->SetSoundMixGroupVolume(nGroup, 0.0f);
}
