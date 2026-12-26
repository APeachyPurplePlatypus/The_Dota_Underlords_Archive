// src: RTTI .?AVCTextInputDaisyWheel@panorama@@ (constructor client.dll:0xbb9d00, str "GenericTextInputHandlerID"); event name
//      "TextInputHandlerStateChange" from its registrar (type global 0x104c34c); RTTI .?AV?$CUIPanelEvent1@_N@panorama@@.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "include/text_input_daisywheel.h"

namespace panorama {

struct TextInputHandlerStateChange {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c34c
    static CUIEventType s_EventType;   // src: client.dll:0x104c34c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool arg0) {
        return new CUIPanelEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

// client.dll:0xbb3c70
CTextInputDaisyWheel* CTextInputDaisyWheel::Create(IUIWindow* pParent, const TextInputHandlerSettings_t& settings, ITextInputControl* pControl) {
    CTextInputDaisyWheel* pHandler = new CTextInputDaisyWheel(pParent, settings, pControl);
    pControl->SetTextInputHandler(pHandler);
    DispatchEvent(TextInputHandlerStateChange(), pHandler, true);
    return pHandler;
}

} // namespace panorama
