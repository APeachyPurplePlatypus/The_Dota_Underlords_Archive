// src: str "HTMLFormFocusPending" (registrar client.dll:0x70680; handler registered at client.dll:0xb7b6cf), "HTMLFormHasFocus"
//      (event client.dll:0x104d0c8); RTTI .?AV?$CUIPanelEvent2@UHtmlFormHasFocus_t@panorama@@PEBD@panorama@@
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_panorama_html.h"
#include "../../include/source2/panorama/dispatch_event.h"

namespace panorama {

struct HTMLFormHasFocus {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d0c8
    static CUIEventType s_EventType;   // src: client.dll:0x104d0c8
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, HtmlFormHasFocus_t formFocus, const char* pchURL) {
        return new CUIPanelEvent2<HtmlFormHasFocus_t, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, formFocus, pchURL);
    }
};

// client.dll:0xb7a3e0
template bool DispatchEvent<HTMLFormHasFocus, HtmlFormHasFocus_t, const char*>(HTMLFormHasFocus, IUIPanelClient*, HtmlFormHasFocus_t, const char*);

// client.dll:0xb812e0
bool CHTML::OnFormFocusPending(const CPanelPtr<IUIPanel>& hPanel) {
    if (m_FormFocus.m_bHasFocus && m_LinkAtPos.m_bInput && !m_bFormFocusSent) {
        m_bFormFocusSent = true;
        m_FormFocus.m_bExtra = false;
        DispatchEvent(HTMLFormHasFocus(), this, m_FormFocus, m_strURL.Get());
    }
    return true;
}

} // namespace panorama
