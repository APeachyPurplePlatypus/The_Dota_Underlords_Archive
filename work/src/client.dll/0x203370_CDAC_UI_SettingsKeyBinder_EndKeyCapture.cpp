// src: RTTI (.?AVCDAC_UI_SettingsKeyBinder@@);
//      str ("ActiveBindButton" @ client.dll:0xd4a798);
//      called by OnInputEvent (client.dll:0x203130 -> 0x203370, 213 B).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_settings_panel.h"
#include "source2/interfaces/iinputsystem.h"

extern bool g_bKeyBindCaptureActive; // src: guess - client.dll:0x1181798

// src: guess - CDAC_UI_SettingsKeyBinder::EndKeyCapture (client.dll:0x203370, 213 B)
void CDAC_UI_SettingsKeyBinder::EndKeyCapture() {
    static const panorama::CPanoramaSymbol s_symActive("ActiveBindButton");
    if (m_bCapturing) {
        auto* pInput = g_pInputSystem;
        m_bCapturing = false;
        pInput->SetIMEEnabled(m_bCaptureDone);
        g_bKeyBindCaptureActive = false;
        g_pDacInputService->UnregisterHandler(this);
        m_pBindingLabelContainer->m_pPanel->RemoveClass(s_symActive);
        SetSelected(false);
    }
}
