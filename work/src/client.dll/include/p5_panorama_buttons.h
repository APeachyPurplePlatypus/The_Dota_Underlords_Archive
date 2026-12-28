#pragma once
// panorama button family (panorama.lib inside client.dll): CToggleButton, CRadioButton, CTextButton (all derived
// from CButton) and CTabButton (derived from CPanel2D).
// src: RTTI .?AVCToggleButton@panorama@@ (vtable client.dll:0xcbee40), .?AVCRadioButton@panorama@@ (0xcbf0d0),
//      .?AVCTextButton@panorama@@ (0xcbebb0), .?AVCTabButton@panorama@@ (0xcda7b0); constructors client.dll:0xaff8e0,
//      0xaff720; factories 0xb00ad0 (0x38 bytes), 0xb00760 (0x50), 0xb00990 (0x30), 0xba8810 (0x40).
#include "p3_panorama_button.h"
#include "../../../include/source2/panorama/lazy_symbol.h"
#include "../../../include/source2/tier1/utlstring.h"

namespace panorama {

extern CPanoramaSymbol g_Event_RadioSelected;      // src: client.dll:0x104b9a8 (registrar 0x64dd0, str "RadioSelected")
extern CPanoramaSymbol g_Event_TabSelected;        // src: client.dll:0x104d2d0
extern CUIEventType g_EventType_TabSelected;       // the same global seen as the event-type id of a new event (an
                                                   //      event class still takes the CUIEventType form of the id)
// guess: enumerator name (style flag 0x40 is set on the selected tab / radio button).
const EStyleFlags k_EStyleFlagSelected = static_cast<EStyleFlags>(0x40);
extern CPanoramaSymbol g_symPanelType_CTabButton;  // src: client.dll:0x104d2c8 (registrar 0x71fd0, str "TabButton")
extern CLazyPanoramaSymbol g_symToggleTickBoxClass; // src: client.dll:0x11217c4; guess: name (style class given to the
                                                   //      child panel of a toggle button)
extern CLazyPanoramaSymbol g_symRadioBoxClass;     // src: client.dll:0x11217c8; guess: name (same for a radio button)

// The event-maker of a one-string panel event (same form as the out-of-line makers of the game events, e.g. client
// 0x0c84e0); inlined at its users.  guess: name.
inline CUIPanelEvent1<const char*>* MakeEvent_TabSelected(IUIPanelClient* pTarget, const char* pchGroup) {
    return new CUIPanelEvent1<const char*>(g_EventType_TabSelected, pTarget ? pTarget->UIPanel() : nullptr, pchGroup);
}

extern CUIEventType g_EventType_RadioSelected; // client.dll:0x104b9a8 (event-type form of g_Event_RadioSelected)
inline CUIPanelEvent1<const char*>* MakeEvent_RadioSelected(IUIPanelClient* pTarget, const char* pchGroup) {
    return new CUIPanelEvent1<const char*>(g_EventType_RadioSelected, pTarget ? pTarget->UIPanel() : nullptr, pchGroup);
}

// True when a selection made on pSelected (group pchSelectedGroup) unselects pPanel (group pchGroup): same group
// name and the same enclosing group container.  src: client.dll:0xaffb80 guess: name and parameter names.
bool BRadioSelectionAffectsPanel(CPanel2D* pPanel, const char* pchGroup, CPanel2D* pSelected,
                                 const char* pchSelectedGroup, bool bSelected);

// class CToggleButton: work/include/source2/panorama/button.h (shared since hs3 2026-11-29)

// src: RTTI .?AVCRadioButton@panorama@@ (79 virtual slots, sizeof 0x50)
class CRadioButton : public CButton {
public:
    static CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name

    CRadioButton(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xaff720

    virtual void SetSelected(bool bSelected) override; // slot 68: 0xb01070

    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override; // slot 25: 0xaffd40

    bool EventActivated(); // src: client.dll:0xb00d30 guess: name (selects this button)
    // "RadioSelected" (panel event with the group name), seen by every radio button.  src: client.dll:0xb00d80
    bool EventRadioSelected(const CPanelPtr<IUIPanel>& pPanel, const char* pchGroup);

    CPanel2D* m_pRadioBox;         // +0x20 guess: name (child panel created by the constructor)
    CPanelPtr<IUIPanel> m_pGroupSelection; // +0x28 guess: name (the button last selected in this button's group)
    CLabel* m_pLabel;              // +0x30 guess: name
    int32_t m_eLabelTextType;      // +0x38 guess: name
    CUtlString m_sGroup;           // +0x40 guess: name (radio group; freed by the destructor 0xaffaa0)
    bool m_bSelected;              // +0x48 guess: name

    static CPanoramaSymbol s_symPanelType; // src: client.dll:0x104b9a4 (panel type "RadioButton"); guess: name
};
static_assert(offsetof(CRadioButton, m_sGroup) == 0x40, "CRadioButton::m_sGroup");
static_assert(sizeof(CRadioButton) == 0x50, "CRadioButton size");

// src: RTTI .?AVCTextButton@panorama@@ (81 virtual slots, sizeof 0x30)
class CTextButton : public CButton {
public:
    CTextButton(CPanel2D* pParent, const char* pchPanelID) : CButton(pParent, pchPanelID), m_eTextType(1) {
        m_pLabel = new CLabel(this, nullptr);
    }

    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override; // slot 25: 0xafffb0

    virtual const char* GetText();                               // slot 79 (+0x278): 0xb01060 (tail call of CLabel slot 81)
    virtual void SetText(const char* pchText, int32_t eTextType); // slot 80 (+0x280): 0xb012a0 (type 0 keeps m_eTextType)

    CLabel* m_pLabel;    // +0x20 child label created by the constructor
    int32_t m_eTextType; // +0x28 guess: name (1 = default text type)
};
static_assert(sizeof(CTextButton) == 0x30, "CTextButton size");

// src: RTTI .?AVCTabButton@panorama@@ (79 virtual slots, sizeof 0x40); bases: CPanel2D only.
class CTabButton : public CPanel2D {
public:
    CTabButton(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID), m_pLabel(nullptr), m_eLabelTextType(1), m_bSelected(false)
    {
        m_pPanel->SetAcceptsFocus(true);
        if (!g_pUIEngine->HaveEventHandlersRegisteredForType(g_symPanelType_CTabButton)) {
            if (g_pUIEngine)
                g_pUIEngine->RegisterPanelTypeEventHandler(g_Event_Activated, g_symPanelType_CTabButton,
                                                           UtlMakeDelegate(&CTabButton::EventActivated), false);
        }
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(g_Event_TabSelected,
                                                   UtlMakeDelegate(this, &CTabButton::EventTabSelected));
    }
    virtual ~CTabButton() {}
    virtual void SetSelected(bool bSelected) override; // slot 68: 0xba8c90
    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override; // slot 25: 0xba8240

    // Class-wide Activated handler (same code address as CRadioButton::EventActivated, 0xb00d30); guess: name, signature.
    static bool EventActivated(const CPanelPtr<IUIPanel>& pPanel, EPanelEventSource_t eSource);
    // "TabSelected" (panel event with the group name), seen by every tab button.  src: client.dll:0xba8a50
    bool EventTabSelected(const CPanelPtr<IUIPanel>& pPanel, const char* pchGroup);

    CLabel* m_pLabel;         // +0x20 guess: name
    int32_t m_eLabelTextType; // +0x28 guess: name
    CUtlString m_sGroup;      // +0x30 guess: name (freed by the destructor 0xba8170)
    bool m_bSelected;         // +0x38 guess: name
};
static_assert(offsetof(CTabButton, m_sGroup) == 0x30, "CTabButton::m_sGroup");
static_assert(sizeof(CTabButton) == 0x40, "CTabButton size");

} // namespace panorama
