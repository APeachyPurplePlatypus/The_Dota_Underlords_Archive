// src: RTTI (.?AVCHTML@panorama@@, vtable client.dll:0xcd4b68 slot 7 OnLayoutTraverse);
//      event str "HTMLUpdatePageSize" (client.dll:0x104d0b0), RTTI .?AV?$CUIPanelEvent2@HH@panorama@@.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include <float.h>

#include "include/panorama_dispatch_event.h"
#include "source2/client_panorama_html.h"
#include "source2/panorama/iuipanelstyle.h"

namespace panorama {

struct HTMLUpdatePageSize {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d0b0
    static CUIEventType s_EventType;   // src: client.dll:0x104d0b0
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int32_t nWidth, int32_t nHeight) {
        return new CUIPanelEvent2<int32_t, int32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nWidth, nHeight);
    }
};

static inline void ConvertPercentToPixels(CUILength& length, float flTotal) {
    if (length.m_eType == 2) {
        length.m_flValue = length.m_flValue * flTotal / 100.0f;
        length.m_eType = 1;
    }
}

// client.dll:0xb82f30 (1,403 B, 6 chunks)
void CHTML::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);

    {
        float flPadLeft, flPadTop, flPadRight, flPadBottom;
        m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(
            static_cast<float>(m_nContentWidth),
            static_cast<float>(m_nContentHeight),
            false,
            &flPadLeft,
            &flPadTop,
            &flPadRight,
            &flPadBottom);

        float flPageHeight = flFinalHeight - flPadTop - flPadBottom;
        float flPageWidth = flFinalWidth - flPadLeft - flPadRight;
        DispatchEventAsync(0.0f, HTMLUpdatePageSize(), this, static_cast<int32_t>(flPageWidth), static_cast<int32_t>(flPageHeight));
    }

    if (m_pTexture != nullptr) {
        UpdateScrollBar(true, flFinalWidth);
        UpdateScrollBar(false, flFinalHeight);
    }

    if (m_pVertScrollBar != nullptr) {
        CUILength marginLeft = { FLT_MIN, 0 };
        CUILength marginTop = { FLT_MIN, 0 };
        CUILength marginRight = { FLT_MIN, 0 };
        CUILength marginBottom = { FLT_MIN, 0 };
        m_pVertScrollBar->m_pPanel->AccessIUIStyle()->GetMargin(&marginLeft, &marginTop, &marginRight, &marginBottom);
        ConvertPercentToPixels(marginLeft, flFinalWidth);
        ConvertPercentToPixels(marginRight, flFinalWidth);
        ConvertPercentToPixels(marginTop, flFinalHeight);
        ConvertPercentToPixels(marginBottom, flFinalHeight);

        m_pVertScrollBar->m_pPanel->DesiredLayoutSizeTraverse(flFinalWidth, flFinalHeight);
        m_pVertScrollBar->m_pPanel->LayoutTraverse(
            0.0f,
            0.0f,
            flFinalWidth - marginLeft.GetValue() - marginRight.GetValue(),
            flFinalHeight - marginTop.GetValue() - marginBottom.GetValue());

        if (m_pVertScrollBar->GetScrollPos() != m_flLastVertScrollPos) {
            m_flLastVertScrollPos = m_pVertScrollBar->GetScrollPos();
            int32_t nScrollPos = static_cast<int32_t>(m_pVertScrollBar->GetScrollPos());
            if (g_pHTMLUIEngine->GetHTMLSurface()) {
                g_pHTMLUIEngine->GetHTMLSurface()->SetVerticalScroll(m_unBrowserHandle, nScrollPos);
            }
            m_nVertScrollPos = nScrollPos;
        }
    }

    if (m_pHorizScrollBar != nullptr) {
        CUILength marginLeft = { FLT_MIN, 0 };
        CUILength marginTop = { FLT_MIN, 0 };
        CUILength marginRight = { FLT_MIN, 0 };
        CUILength marginBottom = { FLT_MIN, 0 };
        m_pHorizScrollBar->m_pPanel->AccessIUIStyle()->GetMargin(&marginLeft, &marginTop, &marginRight, &marginBottom);
        ConvertPercentToPixels(marginLeft, flFinalWidth);
        ConvertPercentToPixels(marginRight, flFinalWidth);
        ConvertPercentToPixels(marginTop, flFinalHeight);
        ConvertPercentToPixels(marginBottom, flFinalHeight);

        m_pHorizScrollBar->m_pPanel->DesiredLayoutSizeTraverse(flFinalWidth, flFinalHeight);
        m_pHorizScrollBar->m_pPanel->LayoutTraverse(
            0.0f,
            0.0f,
            flFinalWidth - marginLeft.GetValue() - marginRight.GetValue(),
            flFinalHeight - marginTop.GetValue() - marginBottom.GetValue());

        if (m_pHorizScrollBar->GetScrollPos() != m_flLastHorizScrollPos) {
            m_flLastHorizScrollPos = m_pHorizScrollBar->GetScrollPos();
            int32_t nScrollPos = static_cast<int32_t>(m_pHorizScrollBar->GetScrollPos());
            if (g_pHTMLUIEngine->GetHTMLSurface()) {
                g_pHTMLUIEngine->GetHTMLSurface()->SetHorizontalScroll(m_unBrowserHandle, nScrollPos);
            }
            m_nHorizScrollPos = nScrollPos;
        }
    }
}

} // namespace panorama
