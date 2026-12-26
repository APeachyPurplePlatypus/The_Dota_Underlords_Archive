// src: str "CapsLock" (client.dll:0xcd21f8); the text entry polls the lock while the style attribute that sets
//      m_bCapsLockWarning asks for it (client.dll:0xb67286). guess: names.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"

namespace panorama {

const double k_flCapsLockCheckInterval = 0.5;

// client.dll:0xb6f790
void CTextEntry::CheckCapsLock() {
    if (m_bCapsLockWarning) {
        bool bCapsLockOn = UIEngine()->UIInputEngine()->IsCapsLockOn();
        bool bEnabled = m_pPanel->IsEnabled();
        if (bCapsLockOn && bEnabled)
            m_pPanel->AddClass("CapsLock");
        else
            m_pPanel->RemoveClass("CapsLock");
    } else if (m_pPanel->HasClass("CapsLock")) {
        m_pPanel->RemoveClass("CapsLock");
    }
    m_ScheduledCapsLockCheck.Schedule(k_flCapsLockCheckInterval);
}

} // namespace panorama
