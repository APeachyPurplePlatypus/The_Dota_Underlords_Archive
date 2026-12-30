#pragma once
// panorama::IUIWindow, returned by IUIPanel::GetParentWindow() (slot 28) and IUIEngine::GetFocusedWindow() (slot 87).
// Only the slots client code calls are declared by name; the others are numbered placeholders. guess: all member names.
// src: client.dll:0xb03fc0 (slots 5 and 19), 0xb050b6 (slots 5 and 24).
#include "panorama_types.h"
#include "../tier1/utllinkedlist.h"

namespace panorama {

// guess: name. The per-window input state.
class IUIWindowInput {
public:
    virtual void Unk_00() = 0; // slot 0
    virtual void Unk_01() = 0; // slot 1
    virtual void Unk_02() = 0; // slot 2
    virtual void Unk_03() = 0; // slot 3
    virtual void Unk_04() = 0; // slot 4
    virtual void Unk_05() = 0; // slot 5
    virtual void Unk_06() = 0; // slot 6
    virtual void Unk_07() = 0; // slot 7
    virtual void Unk_08() = 0; // slot 8
    virtual void Unk_09() = 0; // slot 9
    virtual void Unk_10() = 0; // slot 10
    virtual void Unk_11() = 0; // slot 11
    virtual void Unk_12() = 0; // slot 12
    virtual void Unk_13() = 0; // slot 13
    virtual void Unk_14() = 0; // slot 14
    virtual void Unk_15() = 0; // slot 15
    virtual void Unk_16() = 0; // slot 16
    virtual void Unk_17() = 0; // slot 17
    virtual void Unk_18() = 0; // slot 18
    virtual void Unk_19() = 0; // slot 19
    virtual void Unk_20() = 0; // slot 20
    virtual void Unk_21() = 0; // slot 21
    virtual void Unk_22() = 0; // slot 22
    // guess: name and parameter names; client.dll:0x160fba takes the focus from the chat entry with (null, false, true)
    virtual void SetKeyFocusPanel(IUIPanel* pPanel, bool bUnk1, bool bUnk2) = 0; // slot 23 (+0xb8)
    virtual void Unk_24() = 0; // slot 24
    virtual void Unk_25() = 0; // slot 25
    virtual IUIPanel* GetMouseCapturePanel() = 0; // slot 26 (+0xd0) guess: name; CHTML::OnMouseMove client.dll:0xb83dcf
    virtual IUIPanel* GetKeyFocusPanel() = 0; // slot 27 (+0xd8) guess: name; client.dll:0xaf7b90
    virtual IUIPanel* GetHoveredPanel() = 0; // slot 28 (+0xe0)
    virtual void Unk_29() = 0; // slot 29
    virtual void Unk_30() = 0; // slot 30
    virtual void Unk_31() = 0; // slot 31
    virtual void Unk_32() = 0; // slot 32
    virtual void Unk_33() = 0; // slot 33
    virtual void Unk_34() = 0; // slot 34
    virtual void Unk_35() = 0; // slot 35
    virtual void Unk_36() = 0; // slot 36
    virtual IUIPanel* GetFocusBeforeInput() = 0; // slot 37 (+0x128) guess: name; the panel whose focus decides mouse activation, client.dll:0xaf7b90
    virtual void Unk_38() = 0; // slot 38
    virtual bool IsDragActive() = 0; // slot 39 (+0x138) guess: name; CPanel2D::OnMouseMove client.dll:0xafbd70
    virtual void Unk_40() = 0; // slot 40
    virtual void Unk_41() = 0; // slot 41
    virtual bool IsSoftwareKeyboardVisible() = 0; // slot 42 (+0x150) guess: name; class "SoftwareKeyboardVisible" of the popup manager, client.dll:0x941840
};

class IUIWindow {
public:
    virtual void Unk_00() = 0; // slot 0
    virtual void Unk_01() = 0; // slot 1
    virtual void Unk_02() = 0; // slot 2
    virtual void Unk_03() = 0; // slot 3
    virtual void Unk_04() = 0; // slot 4
    virtual IUIWindowInput* UIWindowInput() = 0; // slot 5 (+0x28)
    virtual void Unk_06() = 0; // slot 6
    virtual void Unk_07() = 0; // slot 7
    virtual void Unk_08() = 0; // slot 8
    virtual float GetScaleFactor() = 0; // slot 9 (+0x48) guess: name; CImagePanel client.dll:0xb08490
    virtual bool BCursorVisible() = 0; // slot 10 (+0x50) guess: name; client.dll:0xb17a70 gives the panel the class "CursorVisible" for it
    virtual uint32_t GetSurfaceWidth() = 0; // slot 11 (+0x58) guess: name; the percent basis of a style without a parent, client.dll:0xb45e10
    virtual uint32_t GetSurfaceHeight() = 0; // slot 12 (+0x60) guess: name
    virtual uint32_t GetWindowWidth() = 0; // slot 13 (+0x68) guess: window aspect ratio in client.dll:0x164030
    virtual uint32_t GetWindowHeight() = 0; // slot 14 (+0x70)
    virtual void Unk_15() = 0; // slot 15
    virtual void Unk_16() = 0; // slot 16
    virtual void Unk_17() = 0; // slot 17
    virtual void Unk_18() = 0; // slot 18
    virtual void SetDebugOverlayPanel(IUIPanel* pPanel) = 0; // slot 19 (+0x98)
    virtual void Unk_20() = 0; // slot 20
    virtual void Unk_21() = 0; // slot 21
    virtual void Unk_22() = 0; // slot 22
    virtual void Unk_23() = 0; // slot 23
    virtual const CUtlLinkedList<IUIPanel*, unsigned short>& GetPanels() = 0; // slot 24 (+0xc0)
    virtual void Unk_25() = 0; // slot 25
    virtual void SetMouseCursor(int32_t eCursor) = 0; // slot 26 (+0xd0) client.dll:0xb8363b, 1 = arrow, 5 = hand (EMouseCursors)
    virtual void RecordTextInputUsage(float flDuration, int nWordCount, bool bUnk1, bool bUnk2) = 0; // slot 27 (+0xd8) guess: name; client.dll:0xbba550
    virtual void Unk_28() = 0; // slot 28
    virtual bool Unk_29() = 0; // slot 29
    virtual void Unk_30() = 0; // slot 30
    virtual void Unk_31() = 0; // slot 31
    virtual void Unk_32() = 0; // slot 32
    virtual void Unk_33() = 0; // slot 33
    virtual void Unk_34() = 0; // slot 34
    virtual void Unk_35() = 0; // slot 35
    virtual void Unk_36() = 0; // slot 36
    virtual void Unk_37() = 0; // slot 37
    virtual void Unk_38() = 0; // slot 38
    virtual void Unk_39() = 0; // slot 39
    virtual void Unk_40() = 0; // slot 40
    virtual void Unk_41() = 0; // slot 41
    virtual void Unk_42() = 0; // slot 42
    virtual void Unk_43() = 0; // slot 43
    virtual void Unk_44() = 0; // slot 44
    virtual void Unk_45() = 0; // slot 45
    virtual void Unk_46() = 0; // slot 46
    virtual void Unk_47() = 0; // slot 47
    virtual void Unk_48() = 0; // slot 48
    virtual void Unk_49() = 0; // slot 49
    virtual void Unk_50() = 0; // slot 50
    virtual void Unk_51() = 0; // slot 51
    virtual void Unk_52() = 0; // slot 52
    virtual void Unk_53() = 0; // slot 53
    virtual void Unk_54() = 0; // slot 54
    virtual void Unk_55() = 0; // slot 55
    virtual void Unk_56() = 0; // slot 56
    virtual bool IsVisible() = 0; // slot 57 (+0x1c8) guess: name; a new popup goes to a root panel whose window answers true (client.dll:0x1c34e0)
    virtual void Unk_58(bool bUnk) = 0; // slot 58 (+0x1d0) guess: shows or hides the window (client.dll:0x17c0ff, 0x17c29c); the parameter from its callers
    virtual uint8_t Unk_59() = 0; // slot 59 (+0x1d8): 0, 2 or another value; says how a loaded panel takes the focus (client.dll:0xaf8190)
    virtual void Unk_60() = 0; // slot 60
    virtual void Unk_61() = 0; // slot 61
    virtual void Unk_62() = 0; // slot 62
    virtual void Unk_63() = 0; // slot 63
    virtual void Unk_64() = 0; // slot 64
    virtual bool Unk_65(EFocusMoveDirection eDir) = 0; // slot 65 (+0x208): asked when a root panel cannot move the focus (client.dll:0xafc3a0)
    virtual bool BIsVRWindow() = 0; // slot 66 (+0x210) guess: name; selects the "_vr" convars of the drag scroll (client.dll:0xbab890)
};

} // namespace panorama
