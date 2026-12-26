// src: client.dll:0xaf4d20 (45 B) - panorama.lib event-argument helper for IUIEvent* arguments: the stored copy of
//      an event argument is a Clone() of the source event (virtual slot 6, +0x30); a null source stays null.
//      Callers: the CUIEvent / CUIPanelEvent constructors with an IUIEvent* argument (panorama_event.h
//      CUIEventEventArg) and their Clone() overrides.
// guess: name UIEventSet after the public panorama uievent.h helper pair (declared in panorama_event.h).
#include "../../include/source2/panorama_event.h"

namespace panorama {

// client.dll:0xaf4d20
void UIEventSet(IUIEvent** ppTo, IUIEvent* const& pFrom)
{
    if (pFrom)
        *ppTo = pFrom->Clone();
    else
        *ppTo = nullptr;
}

} // namespace panorama
