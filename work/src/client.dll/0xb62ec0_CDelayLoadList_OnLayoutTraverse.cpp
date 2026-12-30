// src: RTTI (.?AVCDelayLoadList@panorama@@ in client.dll, vtable 0xcd08a0, slot 7 -> client.dll:0xb62ec0, 1121 B, 4 chunks);
//      str "item_index" @ 0xcd0848.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/delay_load_list.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/panel_children.h"

namespace panorama {

// src: client.dll:0xb63a60 (returns static default CUILength at 0x104ce30); guess: name
const CUILength& GetDefaultUILength();

static inline float ResolveMetric(const DelayLoadMetric& metric, float flContainer) {
    return (metric.m_nUnit == 2) ? (metric.m_flValue * flContainer * 0.01f) : metric.m_flValue;
}

static inline void GetDelayLoadItemSize(CDelayLoadList* pThis, float flMaxWidth, float flMaxHeight, float* pflItemWidth, float* pflItemHeight) {
    *pflItemWidth = 0.0f;
    *pflItemHeight = 0.0f;

    if (pThis->m_Metric2C.m_nUnit == 0 || pThis->m_Metric34.m_nUnit == 0 ||
        pThis->m_Metric2C.m_nUnit == 6 || pThis->m_Metric34.m_nUnit == 5 ||
        (pThis->m_Metric2C.m_nUnit == 5 && pThis->m_Metric34.m_nUnit == 6) ||
        pThis->m_Metric2C.m_nUnit == 3 || pThis->m_Metric2C.m_nUnit == 4 ||
        pThis->m_Metric34.m_nUnit == 3 || pThis->m_Metric34.m_nUnit == 4) {
        return;
    }

    if (pThis->m_Metric2C.m_nUnit == 5) {
        float flH = ResolveMetric(pThis->m_Metric34, flMaxHeight);
        *pflItemHeight = flH;
        *pflItemWidth = flH * pThis->m_Metric2C.m_flValue * 0.01f;
    } else if (pThis->m_Metric34.m_nUnit == 6) {
        float flW = ResolveMetric(pThis->m_Metric2C, flMaxWidth);
        *pflItemWidth = flW;
        *pflItemHeight = flW * pThis->m_Metric34.m_flValue * 0.01f;
    } else {
        *pflItemWidth = ResolveMetric(pThis->m_Metric2C, flMaxWidth);
        *pflItemHeight = ResolveMetric(pThis->m_Metric34, flMaxHeight);
    }

    *pflItemWidth *= pThis->m_pPanel->GetActualUIScaleX();
    *pflItemHeight *= pThis->m_pPanel->GetActualUIScaleY();
}

float CDelayLoadList::GetGroupMargin(float flContainerWidth, float flContainerHeight) {
    if (m_Metric40.m_nUnit == 0)
        return 0.0f;
    if (m_Metric40.m_nUnit == 3 || m_Metric40.m_nUnit == 4)
        return 0.0f;
    if (m_Metric40.m_nUnit == 5) {
        float flScale = m_pPanel->GetActualUIScaleY();
        return ResolveMetric(m_Metric40, flContainerHeight) * flScale;
    }
    float flScale = m_pPanel->GetActualUIScaleX();
    return ResolveMetric(m_Metric40, flContainerWidth) * flScale;
}

// client.dll:0xb62ec0 (1121 B)
void CDelayLoadList::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);

    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flFinalWidth, flFinalWidth, false, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);
    flFinalWidth -= flPadLeft;
    flFinalHeight -= flPadTop;
    flFinalWidth -= flPadRight;
    flFinalHeight -= flPadBottom;

    uint8_t eFlow = 1;
    m_pPanel->AccessIUIStyle()->GetFlowChildren(&eFlow);

    float flItemWidth, flItemHeight;
    GetDelayLoadItemSize(this, flFinalWidth, flFinalHeight, &flItemWidth, &flItemHeight);
    float flGroupMargin = GetGroupMargin(flFinalWidth, flFinalHeight);

    for (CPanel2D* pChild : PanelChildren<CPanel2D>{ this }) {
        int nItemIndex = pChild->m_pPanel->GetAttribute("item_index", -1);
        if (nItemIndex < 0)
            continue;

        int nGroupSize = m_nField3C;
        float flMargin = flGroupMargin;
        float flX = 0.0f;
        float flY = 0.0f;
        if (nGroupSize <= 0) {
            nGroupSize = 1;
            flMargin = 0.0f;
        }
        switch (eFlow) {
        case 2:
            flY = static_cast<float>(nItemIndex) * flItemHeight + static_cast<float>(nItemIndex / nGroupSize) * flMargin;
            break;
        case 3:
            flX = static_cast<float>(nItemIndex) * flItemWidth + static_cast<float>(nItemIndex / nGroupSize) * flMargin;
            break;
        case 6:
        case 10: {
            float flDiv = flFinalHeight / flItemHeight;
            int nRows = static_cast<int>(flDiv > 1.0f ? flDiv : 1.0f);
            int nCol = nItemIndex / nRows;
            int nRow = nItemIndex % nRows;
            flX = static_cast<float>(nCol) * flItemWidth + static_cast<float>(nCol / nGroupSize) * flMargin;
            flY = static_cast<float>(nRow) * flItemHeight;
            break;
        }
        case 7: {
            float flDiv = flFinalWidth / flItemWidth;
            int nCols = static_cast<int>(flDiv > 1.0f ? flDiv : 1.0f);
            int nRow = nItemIndex / nCols;
            int nCol = nItemIndex % nCols;
            flX = static_cast<float>(nCol) * flItemWidth + static_cast<float>(nRow / nGroupSize) * flMargin;
            flY = static_cast<float>(nRow) * flItemHeight;
            break;
        }
        default:
            break;
        }

        CUILength x{ flX, 1 };
        CUILength y{ flY, 1 };
        pChild->SetPositionWithoutTransition(x, y, GetDefaultUILength(), true);
    }

    if (m_pOwned) {
        UIEngine()->DispatchEventAsync(0.0f, static_cast<IUIEvent*>(m_pOwned));
        m_pOwned = nullptr;
    }
}

} // namespace panorama
