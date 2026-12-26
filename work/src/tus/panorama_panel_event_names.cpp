// src: RTTI panorama::CNumberEntry, vtable slot 24 (CPanel2D::BIsClientPanelEvent); str "onvaluechanged".
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast (without /d2OptimizeMagicStatics-, as the shipped order of the blocks shows).
#include "source2/panorama_widgets_p21.h"

// client.dll:0xba5ce0 (161 B)
bool panorama::CNumberEntry::BIsClientPanelEvent(panorama::CPanoramaSymbol symEvent)
{
    static const panorama::CPanoramaSymbol onValueChanged("onvaluechanged");
    if (symEvent == onValueChanged)
        return true;

    return CPanel2D::BIsClientPanelEvent(symEvent);
}
