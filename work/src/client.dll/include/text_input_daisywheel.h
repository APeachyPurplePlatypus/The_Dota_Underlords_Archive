#pragma once
// src: RTTI .?AVCTextInputDaisyWheel@panorama@@ (constructor client.dll:0xbb9d00, str "GenericTextInputHandlerID").
#include "p5_panorama_buttons.h"
#include "source2/panorama_panel2d.h"

namespace panorama {

class CTextInputDaisyWheel : public CPanel2D {
public:
    CTextInputDaisyWheel(IUIWindow* pParent, const TextInputHandlerSettings_t& settings, ITextInputControl* pControl); // src: client.dll:0xbb9d00

    // guess: name and parameter names.
    static CTextInputDaisyWheel* Create(IUIWindow* pParent, const TextInputHandlerSettings_t& settings, ITextInputControl* pControl);

    // src: ptr in the vtable at client.dll:0xcddc90 (slot 12)
    virtual bool OnGamePadUp(const GamePadData_t& code) override; // src: client.dll:0xbbe5a0
    void StopButtonRepeat();                                      // src: client.dll:0xbba410 guess: name

    uint8_t m_Opaque20[0xab];  // +0x20 RULE-EXCEPTION: filler-member, daisy wheel state not used here
    bool m_bLeftTriggerDown;   // +0xcb guess: name
    bool m_bRightTriggerDown;  // +0xcc guess: name
    uint8_t m_Opaquecd[0x3b];  // +0xcd RULE-EXCEPTION: filler-member, daisy wheel state not used here
    int32_t m_eRepeatingCode;  // +0x108 guess: name (button that repeats while it is held, 0 for none)
    uint8_t m_Opaque10c[0xac]; // +0x10c RULE-EXCEPTION: filler-member, daisy wheel state not used here (object size 0x1b8)
};
static_assert(sizeof(CTextInputDaisyWheel) == 0x1b8, "CTextInputDaisyWheel size");
static_assert(offsetof(CTextInputDaisyWheel, m_eRepeatingCode) == 0x108, "CTextInputDaisyWheel::m_eRepeatingCode");

} // namespace panorama
