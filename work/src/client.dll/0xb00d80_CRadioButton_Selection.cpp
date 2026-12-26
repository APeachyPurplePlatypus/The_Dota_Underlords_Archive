// src: RTTI .?AVCRadioButton@panorama@@ (client.dll): SetSelected (vtable slot 68) and the "RadioSelected" handler
//      registered by the constructor 0xaff720.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/p5_panorama_buttons.h"

namespace panorama {

// client.dll:0xb00d80
bool CRadioButton::EventRadioSelected(const CPanelPtr<IUIPanel>& pPanel, const char* pchGroup) {
    if (pPanel.Get() == UIPanel())
        return false;
    IUIPanel* pSelectedPanel = pPanel.Get();
    CPanel2D* pSelected = pSelectedPanel ? static_cast<CPanel2D*>(pSelectedPanel->ClientPtr()) : nullptr;
    if (BRadioSelectionAffectsPanel(this, m_sGroup.Get(), pSelected, pchGroup, m_bSelected)) {
        SetSelected(false);
        m_pGroupSelection.Set(pPanel.Get());
    }
    return false;
}

// client.dll:0xb01070
void CRadioButton::SetSelected(bool bSelected) {
    if (bSelected) {
        m_pGroupSelection.SetClient(this);
        m_pPanel->AddStyleFlag(k_EStyleFlagSelected);
        const char* pchGroup = m_sGroup.Get();
        if (g_pUIEngine->AnyHandlerRegisteredForEvent(g_Event_RadioSelected))
            UIEngine()->DispatchEvent(MakeEvent_RadioSelected(this, pchGroup));
    } else {
        m_pPanel->RemoveStyleFlag(k_EStyleFlagSelected);
    }
}

} // namespace panorama
