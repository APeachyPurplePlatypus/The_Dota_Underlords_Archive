#pragma once
// panorama::IUIInputEngine, returned by IUIEngine slot 19 UIInputEngine() (StartupSubsystems stores a new
// CUIInputEngine at +0x1b0, the field slot 19 returns).
// src: RTTI .?AVCUIInputEngine@panorama@@ (panorama_nov8.dll, 42 slots; dump work/cal/r2/uiinput_slots.txt).
// Only the slots client code calls are evidenced; the rest are numbered placeholders inside the full table.
// Owner: i10.

#include "panorama_types.h"

namespace panorama {

class IInputCapture; // src: RTTI .?AVIInputCapture@panorama@@; a base of CDebugger (panorama_debugger.h)

// src: RTTI .?AVCUIInputEngine@panorama@@ (implementation); interface name from IUIEngine::UIInputEngine()
class IUIInputEngine {
public:
    virtual void Unk_0() = 0;  virtual void Unk_1() = 0;  virtual void Unk_2() = 0;  virtual void Unk_3() = 0;   // slots 0-3 (1/2: key-code range conversions)
    virtual void Unk_4() = 0;  virtual void Unk_5() = 0;  // slots 4-5
    virtual void AddInputListener(IInputCapture* pListener) = 0;    // slot 6 (+0x30) guess: name; CDebugger client.dll:0xb05002
    virtual void RemoveInputListener(IInputCapture* pListener) = 0; // slot 7 (+0x38) guess: name; CDebugger client.dll:0xb03f30
    virtual void Unk_8() = 0;  virtual void Unk_9() = 0;                                                         // slots 8-9
    virtual void SetPanelPicking(bool bEnable) = 0;                    // slot 10 (+0x50) guess: name; client.dll:0xb0501e (true), 0xb03f30 (false)
    virtual void Unk_11() = 0;                                                                                   // slot 11
    virtual void Unk_12() = 0; virtual void Unk_13() = 0;                                                        // slots 12-13
    virtual float GetAnalogDeadZone(int eCode) = 0;                    // slot 14 (+0x70) guess: name; CPanel2D client.dll:0xafb948
    virtual void Unk_15() = 0;                                                                                   // slot 15
    virtual bool IsCapsLockOn() = 0;                                   // slot 16 (+0x80) guess: name; CTextEntry client.dll:0xb72210
    virtual void Unk_17() = 0; virtual void Unk_18() = 0; virtual void Unk_19() = 0;                             // slots 17-19
    virtual void Unk_20() = 0; virtual void Unk_21() = 0; virtual void Unk_22() = 0; virtual void Unk_23() = 0;  // slots 20-23
    virtual void Unk_24() = 0; virtual void Unk_25() = 0; virtual void Unk_26() = 0; virtual void Unk_27() = 0;  // slots 24-27
    virtual void Unk_28() = 0; virtual void Unk_29() = 0; virtual void Unk_30() = 0; virtual void Unk_31() = 0;  // slots 28-31
    virtual void Unk_32() = 0; virtual void Unk_33() = 0; virtual void Unk_34() = 0; virtual void Unk_35() = 0;  // slots 32-35
    virtual void Unk_36() = 0; virtual void Unk_37() = 0; virtual void Unk_38() = 0; virtual void Unk_39() = 0;  // slots 36-39
    virtual bool Unk_40() = 0;            // slot 40 (+0x140): returns the bool +0xb9ca (formerly IFontManager::QueryFontMetric)
    virtual void Unk_41(bool bValue) = 0; // slot 41 (+0x148): stores the bool +0xb9ca (pair of slot 40)
};

} // namespace panorama
