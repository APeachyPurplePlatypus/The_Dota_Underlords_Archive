// src: RTTI panorama::CTooltip, str "TooltipVisible".
#define SOURCE2_NO_GLOBAL_NEW // panorama.lib calls operator new at client.dll:0x8d90d0.
#include "source2/panorama_tooltip_base.h"
#include "source2/panorama_event0.h"

DECLARE_UI_EVENT0(TooltipVisible, CUIPanelEvent0)
DECLARE_UI_EVENT0(TooltipHidden, CUIPanelEvent0)

namespace panorama {

// The engine checks each registered event type by its symbol at the same address.
extern CPanoramaSymbol g_EventTooltipVisible; // src: str, client.dll:0x104cf70
extern CPanoramaSymbol g_EventTooltipHidden;  // src: str, client.dll:0x104cf74

static bool IsTooltipVisible(const CTooltip* pTooltip) {
    static CPanoramaSymbol visibleClass("TooltipVisible");
    return pTooltip->m_pPanel->HasClass(visibleClass);
}

template <class Event>
static void DispatchTooltipEvent(CTooltip* pTooltip, const CPanoramaSymbol& symbol) {
    if (!UIEngine()->AnyHandlerRegisteredForEvent(symbol))
        return;

    IUIEngine* pEngine = UIEngine();
    pEngine->DispatchEvent(Event::MakeEvent(pTooltip));
}

// src: guess - notify listeners when the tooltip changes visibility.
void CTooltip::SetVisible(bool bVisible) {
    static CPanoramaSymbol visibleClass("TooltipVisible");
    const bool bShow = bVisible && !IsTooltipVisible(this);
    const bool bHide = !bVisible && IsTooltipVisible(this);
    m_pPanel->SetHasClass(visibleClass, bVisible);

    if (m_bLocked)
        return;

    if (bShow)
        DispatchTooltipEvent<TooltipVisible>(this, g_EventTooltipVisible);
    else if (bHide)
        DispatchTooltipEvent<TooltipHidden>(this, g_EventTooltipHidden);
}

} // namespace panorama
