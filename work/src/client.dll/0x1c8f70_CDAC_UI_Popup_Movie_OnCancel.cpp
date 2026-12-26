// src: RTTI (.?AVCDAC_UI_Popup_Movie@@ in client.dll:0x1c8f70, 26 B)
// Reconstructed CDAC_UI_Popup_Movie::OnCancel (guess name).

#include "source2/client_ui_popup_movie.h"

// src: guess - pauses movie panel if not already closed (client.dll:0x1c8f70)
bool CDAC_UI_Popup_Movie::OnCancel() {
    if (!m_bClosed) {
        m_pMoviePanel->PausePlayback();
    }
    return true;
}
