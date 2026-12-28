// src: RTTI CDAC_UI_SettingsKeyBinder primary slot 21, client.dll:0x202d90.
// src: guess - OnPanelMouseButtonDown starts key capture for the row or its value label.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_settings_panel.h"
#include "source2/panorama_panel2d.h"
#include "source2/interfaces/iinputsystem.h"

static bool g_bKeyBindCaptureActive; // src: guess - client.dll:0x1181798, cleared by EndKeyCapture

bool SettingsKeyBinder_OnPanelMouseButtonDown(CDAC_UI_SettingsKeyBinder* binder,
                                               panorama::IUIPanel* target,
                                               const panorama::MouseData_t& mouse) {
    if (binder != target->ClientPtr() && binder->m_pValue != target->ClientPtr())
        return false;
    if (!binder->m_pPanel->IsEnabled() || mouse.m_nButton != 0)
        return false;

    static const panorama::CPanoramaSymbol s_symActive("ActiveBindButton");
    if (!binder->m_bCapturing && !g_bKeyBindCaptureActive) {
        g_bKeyBindCaptureActive = true;
        static_cast<panorama::CLabel*>(binder->m_pValue)->SetText("", 0);
        binder->m_pBindingLabelContainer->m_pPanel->AddClass(s_symActive);
        binder->SetSelected(true);
        auto* input = g_pInputSystem;
        binder->m_bCapturing = true;
        // EndKeyCapture restores the prior IME state from this field at 0x2033dd.
        const bool wasIMEEnabled = input->IsIMEEnabled();
        input = g_pInputSystem;
        binder->m_bCaptureDone = wasIMEEnabled;
        input->SetIMEEnabled(false);
        g_pDacInputService->RegisterHandler("DACSettingsKeyBindCapture", 3000, binder);
    }
    return true;
}
