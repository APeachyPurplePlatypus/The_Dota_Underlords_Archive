// src: RTTI .?AVCMagnifingScrollList@panorama@@ (vtable slot 4); str "debug_val",
//      " flScale: %f  left: %f  right: %f (paint width: %f) scrollX: %f"
#include "source2/client_magnifing_scroll_list.h"
#include "source2/panorama_event.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/tier0/basetypes.h"
#include "source2/tier1/fmtstr.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACMagnifingScrollListLoadVisiblePanels {
public:
    static panorama::CPanoramaSymbol s_EventType; // src: client.dll:0x10a8870

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1, int a2); // src: client.dll:0xf2b80 (out of line)
};

namespace panorama {

const float k_flPreloadDistance = 250.0f; // guess: name


// client.dll:0xf3bb0 (958 B), real neighbour, does not match yet (ours 986 B): the shipped code divides twice by the scale, ours
// multiplies by one reciprocal, and the distance test in the loop differs. It is in this source because it does not read the width
// and the height. Control: with this function only declared, OnVisibleRectChanged passes both and differs.
void CMagnifingScrollList::GetVisibleRange(const PanelRect_t& rect, float flWidth, float flHeight, int* pnFirst, int* pnCount) {
    int nFirst = m_nItemCount;
    int nLast = 0;

    IUIWindow* pWindow = m_pPanel->GetParentWindow();
    float flScale = GetParentClient()->m_pPanel->GetActualUIScaleX();
    flScale /= pWindow->GetScaleFactor();
    float flRectLeft = rect.m_flX;
    float flRectWidth = rect.m_flWidth;
    float flViewWidth = GetParentClient()->m_pPanel->GetActualLayoutWidth() / flScale;
    float flScrollX = GetParentClient()->m_pPanel->Unk_114() * (-1.0f / flScale);
    float flLeft = Min(flScrollX, flRectLeft) - flScale * k_flPreloadDistance;
    float flRight = Max(flScrollX, flRectLeft) + Max(flViewWidth, flRectWidth) + flScale * k_flPreloadDistance;

    CFmtStr strDebug(" flScale: %f  left: %f  right: %f (paint width: %f) scrollX: %f", flScale, flLeft, flRight, rect.m_flWidth, flScrollX);
    GetParentClient()->GetParentClient()->SetDialogVariable("debug_val", strDebug.Access());

    for (int i = 0; i < m_nItemCount; i++) {
        float flDistance = Max(flLeft - (m_vecItemRects[i].m_flX + m_vecItemRects[i].m_flWidth), m_vecItemRects[i].m_flX - flRight);
        if (flDistance < 0.0f)
            flDistance = 0.0f;
        if (flDistance > 0.0f)
            continue;
        nLast = Max(nLast, i);
        nFirst = Min(nFirst, i);
    }

    *pnCount = nLast - nFirst;
    *pnFirst = nFirst;
    *pnCount = Max(Min(*pnCount, m_nItemCount - *pnFirst) + 1, 0);
}

// client.dll:0xf39d0 (409 B)
void CMagnifingScrollList::OnVisibleRectChanged(const PanelRect_t& rect) {
    int nFirst = 0;
    int nCount = 0;
    if (m_pPanel->BReadyForDisplay()) {
        float flWidth = m_pPanel->GetActualLayoutWidth();
        float flHeight = m_pPanel->GetActualLayoutHeight();
        float flLeft, flTop, flRight, flBottom;
        m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flWidth, flHeight, false, &flLeft, &flTop, &flRight, &flBottom);
        PanelRect_t contentRect = rect;
        contentRect.m_flX -= flLeft;
        contentRect.m_flY -= flTop;
        GetVisibleRange(contentRect, flWidth, flHeight, &nFirst, &nCount);
    }

    if (m_VisibleRange.m_nFirst != nFirst || m_VisibleRange.m_nLast != nCount) {
        int nRequestID = m_nRequestID;
        if (UIEngine()->AnyHandlerRegisteredForEvent(DACMagnifingScrollListLoadVisiblePanels::s_EventType))
            UIEngine()->DispatchEventAsync(0.0f, DACMagnifingScrollListLoadVisiblePanels::MakeEvent(this, nRequestID, nFirst, nCount));
    }
}

} // namespace panorama
