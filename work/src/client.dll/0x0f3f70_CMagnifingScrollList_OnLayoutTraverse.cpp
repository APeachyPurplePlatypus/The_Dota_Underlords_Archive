// src: RTTI .?AVCMagnifingScrollList@panorama@@ (vtable slot 7, client.dll:0x0f3f70); str "item_index" @ 0xd1ef98
#include "source2/client_magnifing_scroll_list.h"
#include "source2/panorama/panel_children.h"

namespace panorama {

// src: client.dll:0xb63a60 (returns static default CUILength at 0x104ce30); guess: name
const CUILength& GetDefaultUILength();

static float ResolveLength(const CStyleLength& len, float flParent, float flScale) {
    float flVal = len.m_flValue;
    if (len.m_eUnits == 2) {
        flVal = flVal * flParent * 0.01f;
    }
    return flVal * flScale;
}

static float CalcLength(const CStyleLength& len, CPanel2D* pPanel, float flWidth, float flHeight) {
    if (len.m_eUnits == 0) {
        return 0.0f;
    }
    if (len.m_eUnits == 3 || len.m_eUnits == 4) {
        return 0.0f;
    }
    if (len.m_eUnits == 5) {
        return ResolveLength(len, flHeight, pPanel->m_pPanel->GetActualUIScaleY());
    }
    return ResolveLength(len, flWidth, pPanel->m_pPanel->GetActualUIScaleX());
}

// client.dll:0x0f3f70 (887 B)
void CMagnifingScrollList::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);
    float flLeft, flTop, flRight, flBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flFinalWidth, flFinalWidth, false, &flLeft, &flTop, &flRight, &flBottom);
    flFinalWidth -= flLeft;
    flFinalHeight -= flTop;
    flFinalWidth -= flRight;
    flFinalHeight -= flBottom;

    float flSpacer = CalcLength(m_SpacerSize, this, flFinalWidth, flFinalHeight);

    for (CPanel2D* pChild : PanelChildren<CPanel2D>{this}) {
        int nItemIndex = pChild->m_pPanel->GetAttribute("item_index", -1);
        if (nItemIndex >= 0) {
            float flW = pChild->m_pPanel->GetDesiredLayoutWidth();
            float flH = pChild->m_pPanel->GetDesiredLayoutHeight();
            m_vecBounds[nItemIndex].m_flWidth = flW;
            m_vecBounds[nItemIndex].m_flHeight = flH;
        }
    }

    float flCurX = 0.0f;
    for (int i = 0; i < m_nItemCount; ++i) {
        m_vecBounds[i].m_flX = flCurX;
        flCurX += m_vecBounds[i].m_flWidth + flSpacer;
    }

    float flOverflow = (m_vecBounds.Tail().m_flWidth + m_vecBounds.Tail().m_flX) - m_ContentRect.m_flWidth;
    for (CPanel2D* pChild : PanelChildren<CPanel2D>{this}) {
        int nItemIndex = pChild->m_pPanel->GetAttribute("item_index", -1);
        if (nItemIndex >= 0) {
            float flPosX = m_vecBounds[nItemIndex].m_flX;
            float flPosY = m_vecBounds[nItemIndex].m_flY;
            if (flOverflow > 0.0f) {
                flPosX += flOverflow * -0.5f;
            }
            CUILength x{ flPosX, 1 };
            CUILength y{ flPosY, 1 };
            pChild->SetPositionWithoutTransition(x, y, GetDefaultUILength(), true);
        }
    }

    if (m_pPendingScrollEvent) {
        UIEngine()->DispatchEventAsync(0.0f, m_pPendingScrollEvent);
        m_pPendingScrollEvent = nullptr;
    }
}

} // namespace panorama
