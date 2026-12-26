// src: RTTI panorama::CUIPanelEvent2<char const *, PlayerSlot_t>, panorama::CUIEvent2<char const *, PlayerSlot_t>,
//      panorama::CUIPanelEvent4<char const *, char const *, panorama::CPanelPtr<panorama::CPanel2D>, char const *>,
//      panorama::CUIPanelEvent2<int, char const *>;
//      str "DACShowUnderlordAbilityTooltip", "DACShowUnderlordAbilityPopup", "DACCreateParticle2",
//      "GenericTextEntryPopupButtonClicked"
//      (event names from the registration stubs that pass these factories to the event-type registrar 0xaf5a50)
// MakeEvent factories of events that carry string arguments together with other arguments.
#include "../../include/source2/client_panorama_uievent_factories.h"

namespace panorama {
extern CUIEventType g_EventType_DACShowUnderlordAbilityTooltip; // src: client.dll:0x10a95ac
extern CUIEventType g_EventType_DACShowUnderlordAbilityPopup;   // src: client.dll:0x10a9164
extern CUIEventType g_EventType_DACCreateParticle2;             // src: client.dll:0x10a8d48
extern CUIEventType g_EventType_GenericTextEntryPopupButtonClicked; // src: client.dll:0x10c9bf4
}

// client.dll:0x13bbb0
panorama::CUIPanelEvent2<const char*, PlayerSlot_t>* CreateUIEvent_DACShowUnderlordAbilityTooltip(
    panorama::IUIPanelClient* pTarget, const char* pchAbility, PlayerSlot_t nPlayerSlot)
{
    return new panorama::CUIPanelEvent2<const char*, PlayerSlot_t>(
        panorama::g_EventType_DACShowUnderlordAbilityTooltip, pTarget ? pTarget->UIPanel() : nullptr,
        pchAbility, nPlayerSlot);
}

// client.dll:0x1b9340
panorama::CUIEvent2<const char*, PlayerSlot_t>* CreateUIEvent_DACShowUnderlordAbilityPopup(
    panorama::IUIPanelClient* pTarget, const char* pchAbility, PlayerSlot_t nPlayerSlot)
{
    return new panorama::CUIEvent2<const char*, PlayerSlot_t>(
        panorama::g_EventType_DACShowUnderlordAbilityPopup, pTarget ? pTarget->UIPanel() : nullptr,
        pchAbility, nPlayerSlot);
}

// client.dll:0x1399e0
panorama::CUIPanelEvent4<const char*, const char*, panorama::CPanelPtr<panorama::CPanel2D>, const char*>*
CreateUIEvent_DACCreateParticle2(panorama::IUIPanelClient* pTarget, const char* pchParticle,
                                 const char* pchAttachment, panorama::CPanelPtr<panorama::CPanel2D> hPanel,
                                 const char* pchContext)
{
    return new panorama::CUIPanelEvent4<const char*, const char*, panorama::CPanelPtr<panorama::CPanel2D>, const char*>(
        panorama::g_EventType_DACCreateParticle2, pTarget ? pTarget->UIPanel() : nullptr,
        pchParticle, pchAttachment, hPanel, pchContext);
}

// client.dll:0x940e30
panorama::CUIPanelEvent2<int, const char*>* CreateUIEvent_GenericTextEntryPopupButtonClicked(
    panorama::IUIPanelClient* pTarget, int nButton, const char* pchText)
{
    return new panorama::CUIPanelEvent2<int, const char*>(
        panorama::g_EventType_GenericTextEntryPopupButtonClicked, pTarget ? pTarget->UIPanel() : nullptr,
        nButton, pchText);
}
