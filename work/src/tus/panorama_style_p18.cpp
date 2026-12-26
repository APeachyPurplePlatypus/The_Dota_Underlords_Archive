// Reconstructed Source 2 Translation Unit: panorama/styleproperty_length_interpolate.cpp (Phase 18 Milestone 3)
// src: RTTI (.?AVCStylePropertyHeight@panorama@@, .?AVCStylePropertyWidth@panorama@@,
//            .?AVCStylePropertyMaxHeight@panorama@@, .?AVCStylePropertyMaxWidth@panorama@@ in client.dll);
//      verified against client.dll:0xb43ea0 (5ch, 380 B), 0xb43bd0 (5ch, 381 B),
//      0xb444a0 (5ch, 380 B), and 0xb44320 (5ch, 381 B).
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/include/source2`,
//                   0 `/d2`, 0 `/fp:fast`, 0 `/Ob3`).

#include "source2/panorama_style_p18.h"

namespace panorama {

void CStylePropertyHeight::Interpolate(IUIPanelStyleContextP18* pPanel, const CStylePropertyHeight* pTarget, float flProgress) {
    IUIStyleWindowSizeP18* pWin = pPanel->GetUIWindow();
    (void)pWin->GetScreenWidth();
    float flBasis = static_cast<float>(pWin->GetScreenHeight());
    float flScale = pPanel->GetUIScale() * 1000.0f;
    IUIPanelStyleContextP18* pParent = pPanel->GetParent();
    if (pParent) {
        float flW = pParent->GetActualLayoutWidth();
        float flH = pParent->GetActualLayoutHeight();
        flBasis = flH;
        pParent->GetStyle()->SetScale(&flScale);
        float flLeft, flTop, flRight, flBottom;
        pParent->GetStyle()->GetPadding(flW, flH, nullptr, &flLeft, &flTop, &flRight, &flBottom);
        flBasis -= (flTop - flBottom);
    }
    m_Length = CStyleLength::Interpolate(flProgress, m_Length, pTarget->m_Length, flBasis);
}

void CStylePropertyWidth::Interpolate(IUIPanelStyleContextP18* pPanel, const CStylePropertyWidth* pTarget, float flProgress) {
    IUIStyleWindowSizeP18* pWin = pPanel->GetUIWindow();
    float flBasis = static_cast<float>(pWin->GetScreenWidth());
    (void)pWin->GetScreenHeight();
    float flScale = pPanel->GetUIScale() * 1000.0f;
    IUIPanelStyleContextP18* pParent = pPanel->GetParent();
    if (pParent) {
        float flW = pParent->GetActualLayoutWidth();
        float flH = pParent->GetActualLayoutHeight();
        flBasis = flW;
        pParent->GetStyle()->SetScale(&flScale);
        float flLeft, flTop, flRight, flBottom;
        pParent->GetStyle()->GetPadding(flW, flH, nullptr, &flLeft, &flTop, &flRight, &flBottom);
        flBasis -= (flLeft - flRight);
    }
    m_Length = CStyleLength::Interpolate(flProgress, m_Length, pTarget->m_Length, flBasis);
}

void CStylePropertyMaxHeight::Interpolate(IUIPanelStyleContextP18* pPanel, const CStylePropertyMaxHeight* pTarget, float flProgress) {
    IUIStyleWindowSizeP18* pWin = pPanel->GetUIWindow();
    (void)pWin->GetScreenWidth();
    float flBasis = static_cast<float>(pWin->GetScreenHeight());
    float flScale = pPanel->GetUIScale() * 1000.0f;
    IUIPanelStyleContextP18* pParent = pPanel->GetParent();
    if (pParent) {
        float flW = pParent->GetActualLayoutWidth();
        float flH = pParent->GetActualLayoutHeight();
        flBasis = flH;
        pParent->GetStyle()->SetScale(&flScale);
        float flLeft, flTop, flRight, flBottom;
        pParent->GetStyle()->GetPadding(flW, flH, nullptr, &flLeft, &flTop, &flRight, &flBottom);
        flBasis -= (flTop - flBottom);
    }
    m_Length = CStyleLength::Interpolate(flProgress, m_Length, pTarget->m_Length, flBasis);
}

void CStylePropertyMaxWidth::Interpolate(IUIPanelStyleContextP18* pPanel, const CStylePropertyMaxWidth* pTarget, float flProgress) {
    IUIStyleWindowSizeP18* pWin = pPanel->GetUIWindow();
    float flBasis = static_cast<float>(pWin->GetScreenWidth());
    (void)pWin->GetScreenHeight();
    float flScale = pPanel->GetUIScale() * 1000.0f;
    IUIPanelStyleContextP18* pParent = pPanel->GetParent();
    if (pParent) {
        float flW = pParent->GetActualLayoutWidth();
        float flH = pParent->GetActualLayoutHeight();
        flBasis = flW;
        pParent->GetStyle()->SetScale(&flScale);
        float flLeft, flTop, flRight, flBottom;
        pParent->GetStyle()->GetPadding(flW, flH, nullptr, &flLeft, &flTop, &flRight, &flBottom);
        flBasis -= (flLeft - flRight);
    }
    m_Length = CStyleLength::Interpolate(flProgress, m_Length, pTarget->m_Length, flBasis);
}

} // namespace panorama
