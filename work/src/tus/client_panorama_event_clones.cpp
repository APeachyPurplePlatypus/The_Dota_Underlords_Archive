// src: RTTI of each event class; Clone is slot 6 of its vtable (client.dll address behind each line).
//      The bodies are the templates of panorama_event.h.
// Unproven references: 7 of 10 (8 of 11 and 9 of 12 with one and two strings). They match, but no record confirms the names:
//      g_InvalidPanelHandle, g_pUIEngine, the two vtables, UIEventSet.
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#include "source2/client_panorama_uievent_factories.h"
#include "source2/panorama_event_arglist_types.h"

namespace panorama {

template class CUIEvent3<unsigned int, int, EconItemIDs_t*>; // Clone client.dll:0x11f470
template class CUIEvent1<EResult>; // Clone client.dll:0x120530
template class CUIEvent3<unsigned int, int, int>; // Clone client.dll:0x120650
template class CUIEvent1<uint64_t>; // Clone client.dll:0x120940
template class CUIEvent1<CDACUIFindOpponentState::EFindingState>; // Clone client.dll:0x120b90
template class CUIEvent2<uint64_t, unsigned int>; // Clone client.dll:0x120cb0
template class CUIEvent3<uint64_t, unsigned int, unsigned int>; // Clone client.dll:0x120e00
template class CUIPanelEvent1<IUIEvent*>; // Clone client.dll:0x120f60
template class CUIEvent2<unsigned int, bool>; // Clone client.dll:0x121090
template class CUIEvent1<const CDACItemDefinition*>; // Clone client.dll:0x1882c0
template class CUIEvent3<const char*, const char*, bool>; // Clone client.dll:0x188780
template class CUIEvent1<CPanel2D*>; // Clone client.dll:0x188a70
template class CUIEvent1<const CMsgPublicPostMatchStats*>; // Clone client.dll:0x189a40
template class CUIEvent1<const CMsgIndividualPostMatchStats*>; // Clone client.dll:0x189b60
template class CUIEvent2<const char*, const char*>; // Clone client.dll:0x18bad0
template class CUIPanelEvent1<unsigned int>; // Clone client.dll:0x1b5970
template class CUIEvent2<int, bool>; // Clone client.dll:0x2247d0
template class CUIEvent1<EDACResponseConcept>; // Clone client.dll:0x224c10
template class CUIEvent1<const CMsgRoundCombat*>; // Clone client.dll:0x247270
template class CUIEvent2<bool, int>; // Clone client.dll:0x247390
template class CUIPanelEvent1<UnitStatusLabel>; // Clone client.dll:0x247660
template class CUIEvent2<uint64_t, int>; // Clone client.dll:0x6d2f70
template class CUIEvent2<unsigned int, CPanelPtr<CPanel2D>>; // Clone client.dll:0x0869e0
template class CUIPanelEvent2<GenericPopupResult_t, const char*>; // Clone client.dll:0x947c50
template class CUIPanelEvent2<CUI_Page*, CUI_Page*>; // Clone client.dll:0x948090
template class CUIEvent1<unsigned int>; // Clone client.dll:0x0b8e10
template class CUIEvent1<CPanelPtr<CPanel2D>>; // Clone client.dll:0x0b9070
template class CUIEvent1<const char*>; // Clone client.dll:0x0c3390
template class CUIEvent1<bool>; // Clone client.dll:0x0c3550
template class CUIEvent1<int>; // Clone client.dll:0x0c3880
template class CUIEvent2<bool, bool>; // Clone client.dll:0x0e7a70
template class CUIEvent3<int, int, int>; // Clone client.dll:0x0e82b0
template class CUIEvent1<EDACGameMode>; // Clone client.dll:0x0e8410

} // namespace panorama
