// src: RTTI (.?AVCDelayLoadList@panorama@@ in client.dll, vtable 0xcd08a0, slot 6 -> client.dll:0xb62a60, 1116 B, 7 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/delay_load_list.h"
#include "source2/panorama/iuipanelstyle.h"

namespace panorama {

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

// client.dll:0xb62a60 (1116 B)
void CDelayLoadList::OnContentSizeTraverse(float* pflWidth, float* pflHeight, float flMaxWidth, float flMaxHeight, bool bFinalDimensions) {
    m_pPanel->OnContentSizeTraverse(pflWidth, pflHeight, flMaxWidth, flMaxHeight, bFinalDimensions);

    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flMaxWidth, flMaxHeight, bFinalDimensions, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);

    *pflWidth = flPadLeft + flPadRight;
    *pflHeight = flPadTop + flPadBottom;

    if (m_nField28 == 0)
        return;

    float flItemWidth, flItemHeight;
    GetDelayLoadItemSize(this, flMaxWidth, flMaxHeight, &flItemWidth, &flItemHeight);

    if (flItemWidth == 0.0f || flItemHeight == 0.0f)
        return;

    float flGroupMargin = GetGroupMargin(flMaxWidth, flMaxHeight);
    float flAvailWidth = flMaxWidth - flPadLeft - flPadRight;
    float flAvailHeight = flMaxHeight - flPadTop - flPadBottom;

    uint8_t eFlow = 1;
    m_pPanel->AccessIUIStyle()->GetFlowChildren(&eFlow);

    switch (eFlow) {
    case 1:
        *pflWidth += flItemWidth;
        *pflHeight += flItemHeight;
        break;
    case 2: {
        *pflWidth += flItemWidth;
        int nGroupSize = m_nField3C < 1 ? 1 : m_nField3C;
        *pflHeight += static_cast<float>(m_nField28) * flItemHeight + static_cast<float>(m_nField28 / nGroupSize) * flGroupMargin;
        break;
    }
    case 3: {
        int nGroupSize = m_nField3C < 1 ? 1 : m_nField3C;
        *pflWidth += static_cast<float>(m_nField28) * flItemWidth + static_cast<float>(m_nField28 / nGroupSize) * flGroupMargin;
        *pflHeight += flItemHeight;
        break;
    }
    case 6:
    case 10: {
        int nPerCol = static_cast<int>(flAvailHeight / flItemHeight);
        if (nPerCol < 1)
            nPerCol = 1;
        int nRows = m_nField28 < nPerCol ? m_nField28 : nPerCol;
        int nCols = (m_nField28 + nRows - 1) / nRows;
        *pflWidth += static_cast<float>(nCols) * flItemWidth;
        if (m_nField3C > 0) {
            *pflWidth += static_cast<float>(nCols / m_nField3C) * flGroupMargin;
        }
        *pflHeight += static_cast<float>(nRows) * flItemHeight;
        break;
    }
    case 7: {
        int nPerRow = static_cast<int>(flAvailWidth / flItemWidth);
        if (nPerRow < 1)
            nPerRow = 1;
        int nCols = m_nField28 < nPerRow ? m_nField28 : nPerRow;
        int nRows = (m_nField28 + nCols - 1) / nCols;
        *pflWidth += static_cast<float>(nCols) * flItemWidth;
        *pflHeight += static_cast<float>(nRows) * flItemHeight;
        if (m_nField3C > 0) {
            *pflHeight += static_cast<float>(nRows / m_nField3C) * flGroupMargin;
        }
        break;
    }
    default:
        break;
    }
}

} // namespace panorama
