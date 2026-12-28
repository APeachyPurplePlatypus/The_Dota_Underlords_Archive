// src: job "EventDACSetLowViolence", strs "#dac_settings_low_violence_changed_title", "..._body"
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_ui_settings_panel.h"
#include "../../include/source2/interfaces/ivengineclient2.h"
#include "../../include/source2/client_ui_active_popup_manager.h"
#include "../../include/source2/client_ui_message_popup.h"
#include "../../include/source2/gcsdk_job_lambda.h"

// The capture default is kept although nothing is captured: a lambda without one also gets a conversion to a function
// pointer, which calls the body a second time, and the body then stays a call in slot 7 of the job.
// client.dll:0x2090b0
bool CDAC_UI_Settings_Panel::OnSetLowViolence() {
    if (!m_pLowViolenceCheckbox)
        return true;
    const bool bLowViolence = m_pLowViolenceCheckbox->m_pPanel->IsSelected();
    g_pEngineClient->SetClientLowPowerMode(bLowViolence);
    SaveSettings();
    if (bLowViolence != g_pEngineClient->IsLowViolence()) {
        GCSDK::StartLambdaJob("EventDACSetLowViolence", [=] {
            if (CUI_PopupManager* pManager = GetActivePopupManager())
                ShowMessagePopup(pManager, "#dac_settings_low_violence_changed_title", "#dac_settings_low_violence_changed_body");
        });
    }
    return true;
}
