#pragma once
// panorama::CButton and panorama::CToggleButton (panorama.lib code linked into client.dll). Shared by hs3 2026-11-29
// (g5's REQUEST for client_ui_popup_heropedia.h); promoted from the source-local declarations of
// work/src/client.dll/include/p3_panorama_button.h (CButton) and p5_panorama_buttons.h (CToggleButton), which now
// include this file. Evidence file: work/cal/hs3/toggle/evidence.txt.
// src: RTTI .?AVCButton@panorama@@       vtable client.dll:0xcbe930 (79 slots), bases CPanel2D, IUIPanelClient
//      RTTI .?AVCToggleButton@panorama@@ vtable client.dll:0xcbee40 (81 slots), bases CButton, CPanel2D, IUIPanelClient
//      panel-type registration "ToggleButton" (dyninit client.dll:0x64e80, factory 0xb00ad0, type symbol 0x104b9a0)
#include "panel2d.h"

namespace panorama {

class CLabel; // src: RTTI .?AVCLabel@panorama@@ (defined in work/include/source2/panorama_panel2d.h, sizeof 0x108)

// ---------------------------------------------------------------------------------------------------------------
// src: RTTI .?AVCButton@panorama@@; factory client.dll:0xb00650 allocates 0x20 bytes (operator new 0x8d90d0) and
//      runs the inlined constructor; public panorama SDK name (controls/button.h).  No members beyond CPanel2D.
class CButton : public CPanel2D {
public:
    // src: client.dll:0xaff670.  CPanel2D(pParent, pchPanelID) (0xaf5d30), vtable 0xcbe930,
    //      m_pPanel->SetAcceptsFocus(true) (IUIPanel +0x530), then once per panel type (symbol 0x104b998)
    //      g_pUIEngine->RegisterPanelTypeEventHandler("Activated" 0x104c120, type, static handler 0xb00ca0, false).
    CButton(CPanel2D* pParent, const char* pchPanelID);

    // The class-wide "Activated" handler.  src: client.dll:0xb00ca0; guess: name and signature (as recorded by p3).
    static bool EventActivated(const CPanelPtr<IUIPanel>& pPanel, EPanelEventSource_t eSource);

    // Overrides of the CPanel2D vtable (slot numbers / names of panorama/panel2d.h).
    virtual CPanoramaSymbol GetPanelType() override;        // slot 2:  client.dll:0xb00ef0 (returns symbol 0x104b998)
    virtual ~CButton();                                     // slot 57: client.dll:0xaffa60 (scalar deleting, size
                                                            //          0x20); plain destructor 0xaffa50
    virtual bool IsClonable() override;                     // slot 70: client.dll:0x13f590 (jmp 0xaf6110)
    virtual CPanel2D* Clone() override;                     // slot 71: client.dll:0xb00300
    virtual void InitClonedPanel(CPanel2D* pOther) override; // slot 76: client.dll:0xb00f30 (jmp 0xaf9f90)
};
static_assert(sizeof(CButton) == 0x20, "CButton size");

// ---------------------------------------------------------------------------------------------------------------
// src: RTTI .?AVCToggleButton@panorama@@; factory client.dll:0xb00ad0 allocates 0x38 bytes (mov ecx,0x38; call
//      0x8d90d0) before the inlined constructor; scalar deleting destructor 0xaffb40 frees 0x38 bytes; the game class
//      CDAC_UI_SettingsCheckbox (RTTI bases CToggleButton, ..., CDAC_iConvarPanoramaSetter) has its second vtable
//      (client.dll:0xd49c88) at offset 0x38.  Layout attributes handled by BSetProperties: "text", "selected", "html".
class CToggleButton : public CButton {
public:
    // src: client.dll:0xaff8e0 (called by the CDAC_UI_SettingsCheckbox factory at 0x1fc8a1).  Store order:
    //      CButton constructor (inlined), vtable 0xcbee40, m_pTickBox = new CPanel2D(this, nullptr) (0x20 bytes),
    //      m_pTickBox->AddClass("TickBox" lazy symbol 0x11217c4), m_pLabel = nullptr, m_eLabelTextType = 1, then
    //      g_pUIEngine->RegisterEventHandler("Activated" 0x104c120, this, delegate(this, vcall thunk 0x73527c of
    //      vtable offset +0x278 = slot 79)).
    CToggleButton(CPanel2D* pParent, const char* pchPanelID);

    // Overrides of the CPanel2D / CButton vtable.
    virtual CPanoramaSymbol GetPanelType() override;      // slot 2:  client.dll:0xb00f20 (returns symbol 0x104b9a0,
                                                          //          the "ToggleButton" panel type)
    virtual bool OnKeyTyped(const KeyData_t& code) override; // slot 10: client.dll:0xb00f40 (code field +0xc == 0x20,
                                                          //          the space key, dispatches an "Activated" event)
    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override;
                                                          // slot 25: client.dll:0xb00110 ("text" 0x11217c0 ->
                                                          //          label text; "selected" 0x11217cc -> slot 68;
                                                          //          "html" 0x11217d4 -> m_eLabelTextType 3 or 1;
                                                          //          anything else -> BSetProperty, slot 26)
    virtual void SetupJavascriptObjectTemplate() override; // slot 42: client.dll:0x145840 (jmp 0x74100, empty body)
    virtual ~CToggleButton();                             // slot 57: client.dll:0xaffb40 (scalar deleting, size 0x38)
    virtual void SetSelected(bool bSelected) override;    // slot 68: client.dll:0xb011e0 (m_pPanel->AddStyleFlag(0x40)
                                                          //          when true, RemoveStyleFlag(0x40) when false)

    // New virtual slots.
    // slot 79 (+0x278): client.dll:0xb00d50.  SetSelected(!m_pPanel->IsSelected()); return false.  The constructor
    // registers it for "Activated"; CDAC_UI_SettingsCheckbox overrides it (0x1fcd90) and calls this body directly
    // (call 0xb00d50 at 0x1fcd9d), using the bool result.
    // guess: name (as recorded by p5).  The parameter list is not established: the body reads no argument; an
    // "Activated" handler of this binary is elsewhere (const CPanelPtr<IUIPanel>&, EPanelEventSource_t).
    virtual bool OnToggleActivated();
    // slot 80 (+0x280): client.dll:0x1d5650 (body shared with other classes by identical-code folding).
    // return m_pLabel ? m_pLabel->GetText() (CLabel slot 81, +0x288) : "" (0xd08df0).
    // guess: name (CTextButton has the same pair position: slot 79 0xb01060 / slot 80 0xb012a0 text accessors).
    // (p5_panorama_buttons.h had this slot as `virtual void SetSelected(bool)`; the real SetSelected is slot 68.)
    virtual const char* GetText();

    // Selection state lives on the UI panel (style flag 0x40), not in this object: readers call
    // m_pPanel->IsSelected() (IUIPanel slot 192, +0x600), writers call SetSelected (slot 68 above).

    void SetText(const char* text, int textType); // src: guess - client.dll:0xb012d0, updates the label

    CPanel2D* m_pTickBox;     // +0x20 guess: name. src: constructor 0xaff8e0 (child panel given the style class
                              //       "TickBox", string client.dll:0xcbe870)
    CLabel* m_pLabel;         // +0x28 guess: name. src: constructor stores null; BSetProperties 0xb00110 creates
                              //       new CLabel(this, nullptr) (0x108 bytes, constructor 0xb09470) on the first
                              //       "text" property and calls CLabel slot 79 SetText(text, m_eLabelTextType)
    int32_t m_eLabelTextType; // +0x30 guess: name. src: constructor stores 1; "html" property stores 3 (true) or 1
                              //       (false); passed as the second argument of CLabel::SetText
};
static_assert(offsetof(CToggleButton, m_pTickBox) == 0x20, "CToggleButton::m_pTickBox");
static_assert(offsetof(CToggleButton, m_pLabel) == 0x28, "CToggleButton::m_pLabel");
static_assert(offsetof(CToggleButton, m_eLabelTextType) == 0x30, "CToggleButton::m_eLabelTextType");
static_assert(sizeof(CToggleButton) == 0x38, "CToggleButton size");

} // namespace panorama
