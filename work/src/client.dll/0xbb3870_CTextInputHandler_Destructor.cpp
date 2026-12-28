// src: RTTI .?AVCTextInputHandler@panorama@@, client.dll:0xbb3870
#include "source2/panorama_core_ops_p23.h"
#include "include/panorama_dispatch_event.h"

namespace panorama {

// src: str "TextInputHandlerStateChange" registered at client.dll:0x069e30.
struct TextInputHandlerStateChange {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c34c
    static CUIEventType s_EventType;   // src: client.dll:0x104c34c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool bActive) {
        return new CUIPanelEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, bActive);
    }
};

CTextInputHandler::~CTextInputHandler()
{
    DispatchEvent(TextInputHandlerStateChange(), this, false);
}

} // namespace panorama
