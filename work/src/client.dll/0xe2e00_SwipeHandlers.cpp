// src: RTTI .?AVCDAC_DB_Page_Underlords@@ (registered in its constructor, client.dll:0xe2362) and .?AVCDAC_UI_TalentBrowser@@
//      (client.dll:0x21c33a); events "SwipeLeft" / "SwipeRight" from their registrars (client.dll:0x1d382, 0x1d3f2).
#include "../../include/source2/client_ui_page.h"

extern panorama::CPanoramaSymbol g_Event_SwipeLeft;  // src: client.dll:0x10a95e4
extern panorama::CPanoramaSymbol g_Event_SwipeRight; // src: client.dll:0x10a95e8

struct SwipeLeft {
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget); // src: client.dll:0xe1c60
};
struct SwipeRight {
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget); // src: client.dll:0xe1d60
};

// guess: name of the handler and of the member. Turns a horizontal page step into a swipe on the carousel panel.
class CDAC_DB_Page_Underlords : public CDAC_DB_Page {
public:
    bool OnHorizontalStep(int nDirection);

    panorama::CPanel2D* m_pCarousel; // +0x28
};

class CDAC_UI_TalentBrowser : public panorama::CPanel2D {
public:
    bool OnHorizontalStep(int nDirection);

    panorama::CPanel2D* m_pCarousel; // +0x20
};

// guess: name. See 0xb54640_DispatchEvent_PanelEvents.cpp.
template <typename EVENT>
bool DispatchEvent(EVENT, const panorama::CPanoramaSymbol& symEvent, panorama::IUIPanelClient* pTarget) {
    if (!panorama::UIEngine()->AnyHandlerRegisteredForEvent(symEvent))
        return false;
    return panorama::UIEngine()->DispatchEvent(EVENT::MakeEvent(pTarget));
}

// client.dll:0xe2e00
bool CDAC_DB_Page_Underlords::OnHorizontalStep(int nDirection) {
    switch (nDirection) {
    case 1:
        DispatchEvent(SwipeLeft(), g_Event_SwipeLeft, m_pCarousel);
        break;
    case -1:
        DispatchEvent(SwipeRight(), g_Event_SwipeRight, m_pCarousel);
        break;
    }
    return true;
}

// client.dll:0x21cd90
bool CDAC_UI_TalentBrowser::OnHorizontalStep(int nDirection) {
    switch (nDirection) {
    case 1:
        DispatchEvent(SwipeLeft(), g_Event_SwipeLeft, m_pCarousel);
        break;
    case -1:
        DispatchEvent(SwipeRight(), g_Event_SwipeRight, m_pCarousel);
        break;
    }
    return true;
}
