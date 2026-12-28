// src: event "DACDebugItemMouseOut" (0x10a8c58), registered by the constructor of CDAC_UI_Hud (client.dll:0x14e700); str "DropdownType"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama_event.h"

// guess: class shape (event descriptor with the type id and MakeEvent); names are the registered event strings
#define DECLARE_HIDE_TOOLTIP_EVENT(name)                                                                     \
    class name {                                                                                             \
    public:                                                                                                  \
        static CUIEventType s_EventType;                                                                     \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {                            \
            return new panorama::CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);        \
        }                                                                                                    \
    }

DECLARE_HIDE_TOOLTIP_EVENT(DACHideHeroTooltip);             // src: event type client.dll:0x10a95c4
DECLARE_HIDE_TOOLTIP_EVENT(DACHideItemTooltip);             // src: event type client.dll:0x10a95e0
DECLARE_HIDE_TOOLTIP_EVENT(DACHideUnderlordAbilityTooltip); // src: event type client.dll:0x10a95b0

// guess: names; values of the attribute "DropdownType"
enum DebugDropdownType_t {
    k_nDropdownHero = 0,
    k_nDropdownItem = 1,
    k_nDropdownUnit = 2,
    k_nDropdownTalent = 4,
};

// client.dll:0x1561f0 (464 B)
bool CDAC_UI_Hud::OnDebugItemMouseOut(panorama::CPanel2D* pItem) {
    if (!pItem)
        return true;

    switch (pItem->m_pPanel->GetAttribute("DropdownType", 0)) {
    case k_nDropdownHero:
    case k_nDropdownUnit:
        panorama::UIEngine()->DispatchEventAsync(0.0f, DACHideHeroTooltip::MakeEvent(nullptr));
        break;
    case k_nDropdownItem:
        panorama::UIEngine()->DispatchEventAsync(0.0f, DACHideItemTooltip::MakeEvent(nullptr));
        break;
    case k_nDropdownTalent:
        panorama::UIEngine()->DispatchEventAsync(0.0f, DACHideUnderlordAbilityTooltip::MakeEvent(pItem));
        break;
    }
    return true;
}
