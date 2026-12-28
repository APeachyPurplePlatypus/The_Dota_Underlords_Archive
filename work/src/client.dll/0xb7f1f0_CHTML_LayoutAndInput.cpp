// src: RTTI (.?AVCHTML@panorama@@, vtable client.dll:0xcd4b68 slot 6 OnContentSizeTraverse).
// panorama::CHTML zoom, content-size traverse, and gamepad analog handling:
//   CHTML::AdjustZoom (client.dll:0xb7f1f0, 300 B, 5 chunks)
//   CHTML::OnContentSizeTraverse (client.dll:0xb7fcd0, 461 B, 3 chunks)
//   CHTML::HandleHTMLGamePadAnalog (client.dll:0xb80360, 444 B, 5 chunks)
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>

#include "source2/client_panorama_html.h"
#include "source2/panorama/iuiinputengine.h"
#include "source2/panorama/iuipanelstyle.h"

namespace panorama {

// client.dll:0xb7f1f0 (300 B, 5 chunks)
void CHTML::AdjustZoom(float flDelta, bool bCenter) {
    if (m_bZoomPending)
        return;
    if (fabsf(flDelta) < 0.005f)
        return;
    float flOldZoom = m_flZoom;
    float flNewZoom = flOldZoom + flDelta;
    if (flNewZoom < 0.8f)
        flNewZoom = 0.8f;
    if (flNewZoom > 2.0f)
        flNewZoom = 2.0f;
    if (flNewZoom == flOldZoom)
        return;
    m_bZoomPending = true;
    float flX;
    float flY;
    if (bCenter) {
        flX = m_pPanel->GetActualLayoutWidth() * 0.5f;
        flY = m_pPanel->GetActualLayoutHeight() * 0.5f;
    } else {
        flX = m_flMouseX - m_ScrollHoriz.m_flOffset;
        flY = m_flMouseY - m_ScrollVert.m_flOffset;
    }
    if (g_pHTMLUIEngine->GetHTMLSurface()) {
        g_pHTMLUIEngine->GetHTMLSurface()->SetPageScaleFactor(
            m_unBrowserHandle,
            flNewZoom,
            static_cast<int>(flX),
            static_cast<int>(flY));
    }
}

// client.dll:0xb7fcd0 (461 B, 3 chunks)
void CHTML::OnContentSizeTraverse(float* pflWidth, float* pflHeight, float flMaxWidth, float flMaxHeight, bool bFinalDimensions) {
    m_pPanel->OnContentSizeTraverse(pflWidth, pflHeight, flMaxWidth, flMaxHeight, bFinalDimensions);
    if (m_nContentWidth == 0 || m_nContentHeight == 0)
        return;

    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    IUIPanelStyle* pStyle = m_pPanel->AccessIUIStyle();
    float flScaleY = m_pPanel->GetActualUIScaleY();
    float flScaleX = m_pPanel->GetActualUIScaleX();
    pStyle->GetPaddingAndBorder(
        static_cast<float>(m_nContentWidth) * flScaleX,
        static_cast<float>(m_nContentHeight) * flScaleY,
        bFinalDimensions,
        &flPadLeft,
        &flPadTop,
        &flPadRight,
        &flPadBottom);

    *pflWidth = (static_cast<float>(m_nContentWidth) * m_pPanel->GetActualUIScaleX() + flPadLeft + flPadRight > *pflWidth)
                    ? (static_cast<float>(m_nContentWidth) * m_pPanel->GetActualUIScaleX() + flPadLeft + flPadRight)
                    : *pflWidth;
    *pflHeight = (static_cast<float>(m_nContentHeight) * m_pPanel->GetActualUIScaleY() + flPadTop + flPadBottom > *pflHeight)
                     ? (static_cast<float>(m_nContentHeight) * m_pPanel->GetActualUIScaleY() + flPadTop + flPadBottom)
                     : *pflHeight;
}

// client.dll:0xb80360 (444 B, 5 chunks)
bool CHTML::HandleHTMLGamePadAnalog(const GamePadData_t& code, bool* pbResult) {
    int nAction = 0;
    if (m_bScalePageToUI) {
        switch (code.m_eCode) {
        case 25:
            nAction = 0;
            break;
        case 26:
            nAction = 1;
            break;
        case 43:
            nAction = 2;
            break;
        }
    } else {
        switch (code.m_eCode) {
        case 25:
            nAction = 1;
            break;
        case 26:
            nAction = 3;
            break;
        case 43:
            nAction = 2;
            break;
        }
    }

    if (nAction == 0)
        return false;

    if (nAction == 1 || nAction == 2) {
        bool bFast = (nAction != 2);
        IUIInputEngine* pInput = UIEngine() ? UIEngine()->UIInputEngine() : nullptr;
        float flDeadZone = pInput->GetAnalogDeadZone(code.m_eCode) * 0.5f;
        float flY = code.m_flAnalogY;
        float flX = code.m_flAnalogX;
        if (fabsf(flY) > flDeadZone) {
            ScrollBy(false, flY * (-15.0f * 0.001f), 1.0f, bFast, nullptr);
        }
        if (fabsf(flX) > flDeadZone) {
            ScrollBy(true, flX * (15.0f * 0.001f), 1.0f, bFast, nullptr);
        }
    } else if (nAction == 3) {
        IUIInputEngine* pInput = UIEngine() ? UIEngine()->UIInputEngine() : nullptr;
        float flDeadZone = pInput->GetAnalogDeadZone(code.m_eCode);
        AnalogMoveCursor(code.m_flAnalogX, code.m_flAnalogY, flDeadZone);
    }

    if (pbResult)
        *pbResult = true;
    return true;
}

} // namespace panorama
