// src: RTTI (.?AVCDropDown@panorama@@, .?AVCDropDownMenu@panorama@@);
//      event symbol 0x104cde0 (CUIEvent0), panel event string 0x104ce00.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include "include/panorama_dispatch_event.h"
#include "source2/panorama/dropdown.h"

namespace panorama {

extern const char* g_pchOnInputSubmit; // src: client.dll:0x104ce00 // guess: name

// guess: name. Event dispatched when drop-down selection changes (src: client.dll:0x104cde0).
struct DropDownSelectionChanged {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cde0
    static CUIEventType s_EventType;   // src: client.dll:0x104cde0
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0xb60a20 (1,293 B)
void CDropDown::UpdateSelection(bool bSkipNotify, bool bForce) {
    CPanel2D* pSelected = m_pDropDownMenu.Get()->m_pSelectedOption;
    if (!m_pOption.Get() && !pSelected)
        return;

    if (m_pOption.Get() && pSelected && !bForce) {
        const char* pchSelected = pSelected->m_pPanel->GetID();
        const char* pchCurrent = m_pOption.Get()->m_pPanel->GetID();
        if (strcmp(pchCurrent, pchSelected) == 0)
            return;
    }

    if (m_pOption.Get()) {
        delete m_pOption.Get();
        m_pOption.m_Handle = g_InvalidPanelHandle;
    }

    if (pSelected) {
        m_pOption.Assign(pSelected->Clone());
        m_pOption.Get()->m_pPanel->SetAcceptsFocus(false);
    }

    if (m_pOption.Get()) {
        CPanel2D* pOption = m_pOption.Get();
        CPanel2D* pParent = this;
        pOption->SetParent(pParent ? pParent->UIPanel() : nullptr);
    }

    if (!bSkipNotify) {
        DispatchPanelEvent(CPanoramaSymbol(g_pchOnInputSubmit));
        DispatchEvent(DropDownSelectionChanged(), this);
    }
}

} // namespace panorama
