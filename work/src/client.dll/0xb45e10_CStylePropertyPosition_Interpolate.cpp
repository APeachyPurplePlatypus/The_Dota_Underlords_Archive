// src: RTTI .?AVCStylePropertyPosition@panorama@@ slot 3.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

// client.dll:0xb45e10 (500 B)
void CStylePropertyPosition::Interpolate(IUIPanel* pPanel, const CStyleProperty* pTargetProperty, float flProgress) {
    if (pTargetProperty->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    const CStylePropertyPosition* pTarget = static_cast<const CStylePropertyPosition*>(pTargetProperty);

    IUIWindow* pWindow = pPanel->GetParentWindow();
    float flWidth = static_cast<float>(pWindow->GetSurfaceWidth());
    float flHeight = static_cast<float>(pWindow->GetSurfaceHeight());
    float flPerspective = pPanel->GetActualUIScaleZ() * 1000.0f;
    if (IUIPanel* pParent = pPanel->GetParent()) {
        flWidth = pParent->GetActualRenderWidth();
        flHeight = pParent->GetActualRenderHeight();
        pParent->AccessIUIStyle()->GetPerspective(&flPerspective);

        float flLeft, flTop, flRight, flBottom;
        pParent->AccessIUIStyle()->GetPaddingAndBorder(flWidth, flHeight, false, &flLeft, &flTop, &flRight, &flBottom);
        flWidth -= flLeft - flRight;
        flHeight -= flTop - flBottom;
    }

    m_X = CStyleLength::Interpolate(flProgress, m_X, pTarget->m_X, flWidth);
    m_Y = CStyleLength::Interpolate(flProgress, m_Y, pTarget->m_Y, flHeight);
    m_Z = CStyleLength::Interpolate(flProgress, m_Z, pTarget->m_Z, flPerspective);
}

} // namespace panorama
