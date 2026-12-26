// src: RTTI panorama::CUIEvent1<char const *>, panorama::CUIPanelEvent1<char const *>;
//      str "UIPopupButtonClicked", "UIHideCustomLayoutTooltip", "PageManagerSelectedPrimaryTabChanged",
//      str "DACShowLoadoutCategory", "DACShowBannerPaintin", "DACRemoveBannerPaintin", "DACBannerPaintinAnimDone",
//      "DACBannerPaintinNotVisible", "DACSendPlayerCustomChatLine", "DACDisplayErrorMessage", "DACRankPopupTriggerParticle",
//      "DACRankPopupTriggerSound", "SteamLeaderboardUpdated", "PopupShowAsync"
//      (event names from the registration stubs that pass these factories to the event-type registrar 0xaf5a50)
// MakeEvent factories of the events with one string argument (14 functions, identical up to the event-type global and the event class).
#include "../../include/source2/client_panorama_uievent_factories.h"

namespace panorama {
extern CUIEventType g_EventType_DACShowLoadoutCategory; // src: client.dll:0x10a872c
extern CUIEventType g_EventType_DACShowBannerPaintin; // src: client.dll:0x10a8a70
extern CUIEventType g_EventType_DACRemoveBannerPaintin; // src: client.dll:0x10a8a74
extern CUIEventType g_EventType_DACBannerPaintinAnimDone; // src: client.dll:0x10a8a78
extern CUIEventType g_EventType_DACBannerPaintinNotVisible; // src: client.dll:0x10a8a7c
extern CUIEventType g_EventType_DACSendPlayerCustomChatLine; // src: client.dll:0x10a8bac
extern CUIEventType g_EventType_DACDisplayErrorMessage; // src: client.dll:0x10a8d94
extern CUIEventType g_EventType_DACRankPopupTriggerParticle; // src: client.dll:0x10a91e8
extern CUIEventType g_EventType_DACRankPopupTriggerSound; // src: client.dll:0x10a91ec
extern CUIEventType g_EventType_SteamLeaderboardUpdated; // src: client.dll:0x10ae1c0
extern CUIEventType g_EventType_PopupShowAsync; // src: client.dll:0x10c9c04
extern CUIEventType g_EventType_UIPopupButtonClicked; // src: client.dll:0x10c9cb8
extern CUIEventType g_EventType_UIHideCustomLayoutTooltip; // src: client.dll:0x10c9cac
extern CUIEventType g_EventType_PageManagerSelectedPrimaryTabChanged; // src: client.dll:0x10c9bcc
}

#define P1_STRING_EVENT_FACTORY(name)                                                                       \
    panorama::CUIEvent1<const char*>* CreateUIEvent_##name(panorama::IUIPanelClient* pTarget,       \
                                                           const char* pchArg)                              \
    {                                                                                                       \
        return new panorama::CUIEvent1<const char*>(panorama::g_EventType_##name,                           \
                                                    pTarget ? pTarget->UIPanel() : nullptr, pchArg); \
    }

P1_STRING_EVENT_FACTORY(DACShowLoadoutCategory) // client.dll:0x0c84e0
P1_STRING_EVENT_FACTORY(DACShowBannerPaintin) // client.dll:0x1141a0
P1_STRING_EVENT_FACTORY(DACRemoveBannerPaintin) // client.dll:0x1143a0
P1_STRING_EVENT_FACTORY(DACBannerPaintinAnimDone) // client.dll:0x114640
P1_STRING_EVENT_FACTORY(DACBannerPaintinNotVisible) // client.dll:0x114840
P1_STRING_EVENT_FACTORY(DACSendPlayerCustomChatLine) // client.dll:0x130ad0
P1_STRING_EVENT_FACTORY(DACDisplayErrorMessage) // client.dll:0x13b680
P1_STRING_EVENT_FACTORY(DACRankPopupTriggerParticle) // client.dll:0x1cd0c0
P1_STRING_EVENT_FACTORY(DACRankPopupTriggerSound) // client.dll:0x1cd2c0
P1_STRING_EVENT_FACTORY(SteamLeaderboardUpdated) // client.dll:0x314610
P1_STRING_EVENT_FACTORY(PopupShowAsync) // client.dll:0x941490

#define P1_STRING_PANEL_EVENT_FACTORY(name)                                                                      \
    panorama::CUIPanelEvent1<const char*>* CreateUIEvent_##name(panorama::IUIPanelClient* pTarget,       \
                                                                const char* pchArg)                              \
    {                                                                                                            \
        return new panorama::CUIPanelEvent1<const char*>(panorama::g_EventType_##name,                           \
                                                         pTarget ? pTarget->UIPanel() : nullptr, pchArg); \
    }

P1_STRING_PANEL_EVENT_FACTORY(UIPopupButtonClicked) // client.dll:0x1d48c0
P1_STRING_PANEL_EVENT_FACTORY(UIHideCustomLayoutTooltip) // client.dll:0x229380
P1_STRING_PANEL_EVENT_FACTORY(PageManagerSelectedPrimaryTabChanged) // client.dll:0x93cd50
