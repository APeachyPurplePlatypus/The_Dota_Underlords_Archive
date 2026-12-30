#include "source2/client_hud.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/tier1/numstr.h"

// src: guess - client.dll:0x8b7460 invokes this on GetHud(-1) to start the video mode screenshot sequence.
void CClientHud::TakeVideoModeScreenshots() {
    constexpr int minHeight = 600;
    m_bTakingVideoModeScreenshots = true;
    m_ScreenshotModes.Purge();

    CUtlVector<SettingsVideoMode_t> modes;
    g_pClientVideoModes->GetVideoModes(modes, 0);
    for (int i = 0; i < modes.Count(); ++i) {
        const SettingsVideoMode_t* mode = &modes[i];
        if (mode && mode->m_nHeight >= minHeight)
            m_ScreenshotModes.Push(*mode);
    }

    if (!m_ScreenshotModes.Count()) {
        m_bTakingVideoModeScreenshots = false;
        return;
    }

    SettingsVideoMode_t mode = m_ScreenshotModes.Top();
    char command[256];
    V_snprintf(command, sizeof(command), "mat_setvideomode %i %i %i %i\n", mode.m_nWidth, mode.m_nHeight, 1, 1);
    g_pEngineClient->ClientCmd(command);
    m_ScreenshotModes.Pop();
}
