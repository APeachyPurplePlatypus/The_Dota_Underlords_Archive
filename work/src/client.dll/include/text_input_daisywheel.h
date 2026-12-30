#pragma once
// src: RTTI .?AVCTextInputDaisyWheel@panorama@@ (constructor client.dll:0xbb9d00, str "GenericTextInputHandlerID").
#include "p5_panorama_buttons.h"
#include "source2/panorama/debug_panel_computed.h"
#include "source2/panorama_panel2d.h"

namespace panorama {

class CTextInputDaisyWheel : public CPanel2D {
public:
    CTextInputDaisyWheel(IUIWindow* pParent, const TextInputHandlerSettings_t& settings, ITextInputControl* pControl); // src: client.dll:0xbb9d00

    // guess: name and parameter names.
    static CTextInputDaisyWheel* Create(IUIWindow* pParent, const TextInputHandlerSettings_t& settings, ITextInputControl* pControl);

    // src: ptr in the vtable at client.dll:0xcddc90 (slot 12)
    virtual bool OnGamePadUp(const GamePadData_t& code) override; // src: client.dll:0xbbe5a0
    virtual void Close(bool bSubmit);                             // src: client.dll:0xbba550 guess: name
    void StopButtonRepeat();                                      // src: client.dll:0xbba410 guess: name

    uint8_t m_Opaque20[0xab];     // +0x20 RULE-EXCEPTION: filler-member, daisy wheel state not used here
    bool m_bLeftTriggerDown;      // +0xcb guess: name
    bool m_bRightTriggerDown;     // +0xcc guess: name
    uint8_t m_OpaqueCD[0x2b];     // +0xcd RULE-EXCEPTION: filler-member, daisy wheel state not used here
    double m_flRepeatStartTime;   // +0xf8 guess: name
    double m_flNextRepeatTime;    // +0x100 guess: name
    int32_t m_eRepeatingCode;     // +0x108 guess: name (button that repeats while it is held, 0 for none)
    int32_t m_nRepeatCount;       // +0x10c guess: name
    CPanelTimer m_RepeatTimer;    // +0x110 guess: name
    uint8_t m_Opaque130[0x28];    // +0x130 RULE-EXCEPTION: filler-member, daisy wheel state not used here
    double m_flOpenTime;          // +0x158 guess: name
    bool m_bUsedSuggestions;      // +0x160 guess: name
    bool m_bUsedTouch;            // +0x161 guess: name
    ITextInputControl* m_pControl; // +0x168 guess: name
    uint8_t m_Opaque170[0x48];    // +0x170 RULE-EXCEPTION: filler-member, daisy wheel state not used here (object size 0x1b8)
};
static_assert(sizeof(CTextInputDaisyWheel) == 0x1b8, "CTextInputDaisyWheel size");
static_assert(offsetof(CTextInputDaisyWheel, m_flRepeatStartTime) == 0xf8, "CTextInputDaisyWheel::m_flRepeatStartTime");
static_assert(offsetof(CTextInputDaisyWheel, m_eRepeatingCode) == 0x108, "CTextInputDaisyWheel::m_eRepeatingCode");
static_assert(offsetof(CTextInputDaisyWheel, m_RepeatTimer) == 0x110, "CTextInputDaisyWheel::m_RepeatTimer");
static_assert(offsetof(CTextInputDaisyWheel, m_flOpenTime) == 0x158, "CTextInputDaisyWheel::m_flOpenTime");
static_assert(offsetof(CTextInputDaisyWheel, m_pControl) == 0x168, "CTextInputDaisyWheel::m_pControl");

} // namespace panorama
