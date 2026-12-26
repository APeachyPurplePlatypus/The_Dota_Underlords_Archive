// src: RTTI .?AVCStylePropertyTransformOrigin@panorama@@ slot 3.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuipanel.h"
#include "source2/panorama_style_p16.h"

namespace panorama {

static const uint32_t k_eLengthPixels = 1;  // guess: name
static const uint32_t k_eLengthPercent = 2; // guess: name

// guess: name
static inline void ConvertPercentToPixels(CStyleLength& length, float flBasis) {
    if (length.m_eUnits == k_eLengthPercent) {
        length.m_flValue = flBasis * length.m_flValue * 0.01f;
        length.m_eUnits = k_eLengthPixels;
    }
}

// client.dll:0xb46530 (861 B)
void CStylePropertyTransformOrigin::Interpolate(IUIPanel* pPanel, const CStyleProperty* pTargetProperty, float flProgress) {
    if (pTargetProperty->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    const CStylePropertyTransformOrigin* pTarget = static_cast<const CStylePropertyTransformOrigin*>(pTargetProperty);

    float flParentWidth = pPanel->GetActualRenderWidth();
    float flParentHeight = pPanel->GetActualRenderHeight();
    if (pPanel->GetParent()) {
        flParentWidth = pPanel->GetParent()->GetActualRenderWidth();
        flParentHeight = pPanel->GetParent()->GetActualLayoutHeight();
    }

    if (pTarget->m_bParentRelative != m_bParentRelative) {
        CStyleLength xFrom = m_X;
        CStyleLength yFrom = m_Y;
        ConvertPercentToPixels(xFrom, m_bParentRelative ? pPanel->GetActualRenderWidth() : flParentWidth);
        ConvertPercentToPixels(yFrom, m_bParentRelative ? pPanel->GetActualRenderHeight() : flParentHeight);
        CStyleLength xTo = pTarget->m_X;
        CStyleLength yTo = pTarget->m_Y;
        ConvertPercentToPixels(xTo, pTarget->m_bParentRelative ? pPanel->GetActualRenderWidth() : flParentWidth);
        ConvertPercentToPixels(yTo, pTarget->m_bParentRelative ? pPanel->GetActualRenderHeight() : flParentHeight);
        m_X = CStyleLength::Interpolate(flProgress, xFrom, xTo, pPanel->GetActualRenderWidth());
        m_Y = CStyleLength::Interpolate(flProgress, yFrom, yTo, pPanel->GetActualRenderHeight());
    } else {
        m_X = CStyleLength::Interpolate(flProgress, m_X, pTarget->m_X, m_bParentRelative ? pPanel->GetActualRenderWidth() : flParentWidth);
        // the height falls back to the parent's width in the shipped code
        m_Y = CStyleLength::Interpolate(flProgress, m_Y, pTarget->m_Y, m_bParentRelative ? pPanel->GetActualRenderHeight() : flParentWidth);
    }
}

} // namespace panorama
