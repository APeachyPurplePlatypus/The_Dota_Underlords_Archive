// src: RTTI .?AVCTextInputDaisyWheel@panorama@@; str "Destructing" (client.dll:0xcd1478);
//      events TextInputHandlerStateChange (0x104c34c), TextInputFinished (0x104c350).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include "include/panorama_dispatch_event.h"
#include "include/text_input_daisywheel.h"
#include "source2/panorama/iuiwindow.h"

namespace panorama {

struct TextInputHandlerStateChange {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c34c
    static CUIEventType s_EventType;   // src: client.dll:0x104c34c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool bOpen) {
        return new CUIPanelEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, bOpen);
    }
};

struct TextInputFinished {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c350
    static CUIEventType s_EventType;   // src: client.dll:0x104c350
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool bSubmit, const char* pchText) {
        return new CUIPanelEvent2<bool, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, bSubmit, pchText);
    }
};

// client.dll:0xbba410 (inlined into Close 0xbba550)
void CTextInputDaisyWheel::StopButtonRepeat() {
    if (m_eRepeatingCode != 0) {
        m_eRepeatingCode = 0;
        double flNow = UIEngine()->GetCurrentFrameTime();
        m_flRepeatStartTime = flNow;
        m_flNextRepeatTime = flNow + 0.35f;
        m_nRepeatCount = 0;
        if (m_eRepeatingCode != 0)
            m_RepeatTimer.Schedule(0.0);
        else
            m_RepeatTimer.Cancel();
    }
}

// client.dll:0xbba550 (948 B, 5 chunks)
void CTextInputDaisyWheel::Close(bool bSubmit) {
    if (m_pPanel->HasClass("Destructing"))
        return;

    StopButtonRepeat();
    m_pPanel->AddClass("Destructing");
    DispatchEvent(TextInputHandlerStateChange(), this, false);

    const char* pchText = m_pControl->GetText();
    int nLen = static_cast<int>(strlen(pchText));
    int nWordCount = (nLen > 1) ? 1 : 0;
    if (nLen >= 2) {
        for (int i = 1; i < nLen; i++) {
            char c = pchText[i];
            if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
                switch (pchText[i - 1]) {
                case ' ':
                case '\t':
                case '\n':
                case '\r':
                case '\v':
                case '\f':
                    nWordCount++;
                    break;
                default:
                    break;
                }
            }
        }
    }

    DispatchEvent(TextInputFinished(), m_pControl->GetPanel(), bSubmit, pchText);
    DeleteAsync(0.2f);
    float flDuration = static_cast<float>(UIEngine()->GetCurrentFrameTime() - m_flOpenTime);
    m_pPanel->GetParentWindow()->RecordTextInputUsage(flDuration, nWordCount, m_bUsedSuggestions, m_bUsedTouch);
}

} // namespace panorama
