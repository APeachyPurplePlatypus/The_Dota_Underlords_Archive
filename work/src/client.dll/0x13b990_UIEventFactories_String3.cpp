// src: RTTI panorama::CUIPanelEvent3<char const *, char const *, char const *>;
//      str "UIShowTitleTextTooltipStyled", "UIShowCustomLayoutParametersTooltip"
//      (event names from the registration stubs that pass these factories to the event-type registrar 0xaf5a50)
// MakeEvent factories of the panel events with three string arguments.
#include "../../include/source2/client_panorama_uievent_factories.h"

namespace panorama {
extern CUIEventType g_EventType_UIShowTitleTextTooltipStyled;        // src: client.dll:0x10c9ccc
extern CUIEventType g_EventType_UIShowCustomLayoutParametersTooltip; // src: client.dll:0x10c9ca8
}

// client.dll:0x13b990
panorama::CUIPanelEvent3<const char*, const char*, const char*>* CreateUIEvent_UIShowTitleTextTooltipStyled(
    panorama::IUIPanelClient* pTarget, const char* pchTitle, const char* pchText, const char* pchStyle)
{
    return new panorama::CUIPanelEvent3<const char*, const char*, const char*>(
        panorama::g_EventType_UIShowTitleTextTooltipStyled, pTarget ? pTarget->UIPanel() : nullptr,
        pchTitle, pchText, pchStyle);
}

// client.dll:0x229260
panorama::CUIPanelEvent3<const char*, const char*, const char*>* CreateUIEvent_UIShowCustomLayoutParametersTooltip(
    panorama::IUIPanelClient* pTarget, const char* pchTooltipID, const char* pchLayoutFile,
    const char* pchParameters)
{
    return new panorama::CUIPanelEvent3<const char*, const char*, const char*>(
        panorama::g_EventType_UIShowCustomLayoutParametersTooltip, pTarget ? pTarget->UIPanel() : nullptr,
        pchTooltipID, pchLayoutFile, pchParameters);
}
