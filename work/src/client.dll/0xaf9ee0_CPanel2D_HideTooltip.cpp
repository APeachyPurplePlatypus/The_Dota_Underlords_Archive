// src: RTTI (.?AVCPanel2D@panorama@@, .?AVCTooltip@panorama@@), str "ShowTooltip" (event of the handler 0xaf8890). The
//      tooltip of a panel: 0xaff1c0, 0xaf8890, 0xaf9ee0 (vtable slot 45), 0xaf9f90 (vtable slot 76).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_tooltip_base.h"

namespace panorama {

extern CPanoramaSymbol g_Event_ShowTooltip; // src: client.dll:0x104c144 (registrar 0x695c0, str "ShowTooltip")

// client.dll:0xaff1c0
void CPanel2D::SetTooltip(CPanel2D* pTooltip) {
    bool bHadTooltip = m_pTooltip.m_Handle != g_InvalidPanelHandle;
    if (bHadTooltip && !pTooltip && UIEngine())
        UIEngine()->UnregisterEventHandler(g_Event_ShowTooltip, this, UtlMakeDelegate(this, &CPanel2D::EventShowTooltip));

    delete m_pTooltip.Get();
    m_pTooltip.SetClient(pTooltip);

    if (!bHadTooltip && pTooltip && UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_ShowTooltip, this, UtlMakeDelegate(this, &CPanel2D::EventShowTooltip));
}

// client.dll:0xaf8890
bool CPanel2D::EventShowTooltip(const CPanelPtr<IUIPanel>& pPanel) {
    CPanel2D* pTooltipPanel = m_pTooltip.Get();
    if (!pTooltipPanel)
        return false;
    if (CTooltip* pTooltip = dynamic_cast<CTooltip*>(pTooltipPanel)) {
        pTooltip->CalculatePosition();
        pTooltip->SetVisible(true);
    } else {
        pTooltipPanel->m_pPanel->SetVisible(true);
    }
    return true;
}

// client.dll:0xaf9ee0
void CPanel2D::HideTooltip() {
    CPanel2D* pTooltipPanel = m_pTooltip.Get();
    if (!pTooltipPanel)
        return;
    if (CTooltip* pTooltip = dynamic_cast<CTooltip*>(pTooltipPanel))
        pTooltip->SetVisible(false);
    else
        pTooltipPanel->m_pPanel->SetVisible(false);
}

// client.dll:0xaf9f90
void CPanel2D::InitClonedPanel(CPanel2D* pOther) {
    m_pPanel->InitClonedPanel(pOther->UIPanel());
    CPanel2D* pTooltip = m_pTooltip.Get();
    if (pTooltip && pTooltip->IsClonable())
        pOther->SetTooltip(pTooltip->Clone());

    for (int i = 0; i < m_pPanel->GetChildCount(); ++i) {
        if (ToPanel2D(m_pPanel->GetChild(i))->IsClonable()) {
            CPanel2D* pClone = ToPanel2D(m_pPanel->GetChild(i))->Clone();
            pClone->SetParent(pOther->UIPanel());
        }
    }
}

} // namespace panorama
