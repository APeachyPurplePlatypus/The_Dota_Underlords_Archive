// src: str of each event name; event type statics client.dll:0x10c9ce0, 0x10c9cd4 (registered at client.dll:0x602f0, 0x60350);
//      RTTI .?AV?$CUIPanelEvent2@PEAVCUI_Page@@PEAV1@@panorama@@
// The out-of-line factories of two panel events. guess: class shape (event descriptor with the type id and MakeEvent).
#include "../../include/source2/panorama_event_parse.h"

class CUI_Page;

class PageManagerActivatingPage {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9ce0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, CUI_Page* a0, CUI_Page* a1);
};

// client.dll:0x93cae0 (248 B)
panorama::IUIEvent* PageManagerActivatingPage::MakeEvent(panorama::IUIPanelClient* pTarget, CUI_Page* a0, CUI_Page* a1) {
    return new panorama::CUIPanelEvent2<CUI_Page*, CUI_Page*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}

class PageManagerActivatedPage {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9cd4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, CUI_Page* a0, CUI_Page* a1);
};

// client.dll:0x93cc50 (248 B)
panorama::IUIEvent* PageManagerActivatedPage::MakeEvent(panorama::IUIPanelClient* pTarget, CUI_Page* a0, CUI_Page* a1) {
    return new panorama::CUIPanelEvent2<CUI_Page*, CUI_Page*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
