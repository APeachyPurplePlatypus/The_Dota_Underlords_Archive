// src: event names from the registrars of the event types below; event classes from RTTI (.?AVCUIEvent0@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "include/text_input_daisywheel.h"

namespace panorama {

struct TextInputDaisyWheelOnGamePadAnalogTriggersChanged {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104de18
    static CUIEventType s_EventType;   // src: client.dll:0x104de18
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// guess: enumerator names, from the event the two codes send.
enum {
    k_eGamePadLeftTrigger = 0x2e,
    k_eGamePadRightTrigger = 0x2f,
};

// client.dll:0xbbe5a0
bool CTextInputDaisyWheel::OnGamePadUp(const GamePadData_t& code) {
    switch (code.m_eCode) {
    case k_eGamePadLeftTrigger:
        m_bLeftTriggerDown = false;
        DispatchEventAsync(0.0f, TextInputDaisyWheelOnGamePadAnalogTriggersChanged(), this);
        break;
    case k_eGamePadRightTrigger:
        m_bRightTriggerDown = false;
        DispatchEventAsync(0.0f, TextInputDaisyWheelOnGamePadAnalogTriggersChanged(), this);
        break;
    default:
        if (m_eRepeatingCode && m_eRepeatingCode == code.m_eCode)
            StopButtonRepeat();
        break;
    }
    return true;
}

} // namespace panorama
