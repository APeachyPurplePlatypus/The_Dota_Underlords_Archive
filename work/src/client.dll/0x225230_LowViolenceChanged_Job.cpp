// src: job "EventDACSetLowViolence", started by the settings panel (client.dll:0x2090b0, registered at 0x205edb); vtable
//      client.dll:0xd4dcf8 of a GCSDK::GCClientJobLambda; str "#dac_settings_low_violence_changed_title"
#include "source2/client_ui_message_popup.h"
#include "source2/gcsdk_job_lambda.h"

// guess: name. The lambda of the job, which captures nothing.
struct ShowLowViolenceChanged_t {
    void operator()() const {
        if (CUI_PopupManager* pManager = GetActivePopupManager())
            ShowMessagePopup(pManager, "#dac_settings_low_violence_changed_title", "#dac_settings_low_violence_changed_body");
    }
};

// client.dll:0x225230 (249 B), GCClientJobLambda::BYieldingRunJob
template class GCSDK::GCClientJobLambda<ShowLowViolenceChanged_t>;
