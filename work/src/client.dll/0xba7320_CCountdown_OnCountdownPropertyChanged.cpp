#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/countdown.h"
#include "source2/client_panorama_html_events.h"

namespace panorama {

// src: guess - refresh the countdown on property changes and timer events (client.dll:0xba7320).
void CCountdown::OnCountdownPropertyChanged() {
    static CPanoramaSymbol s_beforeStart("CountdownBeforeStart");
    static CPanoramaSymbol s_active("CountdownActive");
    static CPanoramaSymbol s_afterEnd("CountdownAfterEnd");

    const int64_t now = GetCurrentTime();
    if (now < m_nStartTime) {
        m_pPanel->SwitchClass("countdown_state", s_beforeStart);
        SetDialogVariableTime(m_strTimeDialogVar.Get(), m_nStartTime - now);
    } else if (now < m_nEndTime) {
        m_pPanel->SwitchClass("countdown_state", s_active);
        SetDialogVariableTime(m_strTimeDialogVar.Get(), m_nEndTime - now);
    } else {
        m_pPanel->SwitchClass("countdown_state", s_afterEnd);
        SetDialogVariableTime(m_strTimeDialogVar.Get(), now - m_nEndTime);
    }

    if (m_pPanel->BReadyForDisplay())
        DispatchEventAsync(m_flUpdateInterval, UpdateCountdownInternal(), this, ++m_nUpdateCounter);
}

} // namespace panorama
