// src: RTTI .?AV?$_Func_impl_no_alloc@V<lambda_...>@@_NPEAVCPanel2D@panorama@@@std@@ (visitor signature of the callers)
// Panel tree walkers: call a visitor for every child (0xafb650) or every descendant (0xafb720) until it returns false.
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#include "../../include/source2/client_panel_visitors.h"

using panorama::CPanel2D;
using panorama::IUIPanel;

// client.dll:0xafb650
bool ForEachChildPanel(CPanel2D* pPanel, PanelVisitor_t fnVisit)
{
    int nChildCount = pPanel->m_pPanel->GetChildCount();
    for (int i = 0; i < nChildCount; i++) {
        IUIPanel* pChild = pPanel->m_pPanel->GetChild(i);
        if (!fnVisit(pChild ? static_cast<CPanel2D*>(pChild->ClientPtr()) : nullptr))
            return false;
    }
    return true;
}

// client.dll:0xafb720
bool ForEachDescendantPanel(CPanel2D* pPanel, PanelVisitor_t fnVisit)
{
    int nChildCount = pPanel->m_pPanel->GetChildCount();
    for (int i = 0; i < nChildCount; i++) {
        IUIPanel* pChildPanel = pPanel->m_pPanel->GetChild(i);
        CPanel2D* pChild = pChildPanel ? static_cast<CPanel2D*>(pChildPanel->ClientPtr()) : nullptr;
        if (!fnVisit(pChild))
            return false;
        if (!ForEachDescendantPanel(pChild, fnVisit))
            return false;
    }
    return true;
}
