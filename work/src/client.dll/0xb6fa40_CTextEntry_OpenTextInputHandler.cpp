// src: RTTI (.?AVCTextEntry@panorama@@, .?AVCTextInputDaisyWheel@panorama@@ created by client.dll:0xbb3c70). guess: name.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "include/text_input_daisywheel.h"

namespace panorama {

// client.dll:0xb6fa40
bool CTextEntry::OpenTextInputHandler(const CPanelPtr<IUIPanel>& hPanel) {
    if (ToPanel2D(hPanel.Get()) == this) {
        if (!m_hTextInputHandler.Get()) {
            m_TextInputSettings.m_eInputMode = m_eInputMode;
            CTextInputDaisyWheel::Create(m_pPanel->GetParentWindow(), m_TextInputSettings, this);
        }
        return true;
    }
    return false;
}

} // namespace panorama
