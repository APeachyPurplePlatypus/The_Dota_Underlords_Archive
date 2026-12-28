#include "../../include/source2/client_ui_settings_panel.h"
#include "../../include/source2/panorama_panel2d.h"

// src: guess - progress bar value changes invalidate its layout.
static void SetVoiceLevel(panorama::CProgressBar& bar, float level) {
    if (bar.m_flValue != level) {
        bar.m_flValue = level;
        bar.m_pPanel->InvalidateSizeAndPosition();
    }
}

// src: RTTI CDAC_UI_Settings_Panel primary vtable slot 3 (client.dll:0x20a590).
// src: guess - display the level supplied by IVoiceTarget before the base paint pass.
void CDAC_UI_Settings_Panel::Paint() {
    if (m_pVoiceLevel)
        SetVoiceLevel(*m_pVoiceLevel, m_flVoiceLevel);

    panorama::CPanel2D::Paint();
}
