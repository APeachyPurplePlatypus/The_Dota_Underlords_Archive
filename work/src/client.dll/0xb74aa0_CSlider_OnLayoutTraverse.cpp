// src: RTTI (.?AVCSlider@panorama@@ in client.dll, vtable 0xcd29f0 slot 7 = 0xb74aa0, 1052 B, 3 chunks);
//      header source2/panorama/slider.h.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>
#include "source2/panorama/slider.h"

namespace panorama {

// client.dll:0xb74aa0 (1052 B, 3 chunks: 0xb74aa0 + 0xb74b52 + 0xb74d02)
void CSlider::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);
    float flPct = (m_flValue - m_flMin) / (m_flMax - m_flMin);
    bool bShowDefault = m_bDirectionFlag && (fabsf(m_flValue - m_flDefaultValue) > m_flIncrement * 0.5f);
    m_pSliderDefault->m_pPanel->SetVisible(bShowDefault);

    if (m_eDirection == 0) {
        float flThumbHeight = m_pSliderThumb->m_pPanel->GetActualRenderHeight();
        float flTrackRange = m_pSliderTrack->m_pPanel->GetActualLayoutHeight() - flThumbHeight;
        float flTrackY = m_pSliderTrack->m_pPanel->GetActualYOffset();
        float flThumbY = (1.0f - flPct) * flTrackRange + flTrackY;

        float flThumbH = m_pSliderThumb->m_pPanel->GetActualRenderHeight();
        float flThumbW = m_pSliderThumb->m_pPanel->GetActualLayoutWidth();
        float flThumbX = m_pSliderThumb->m_pPanel->GetActualXOffset();
        m_pSliderThumb->m_pPanel->LayoutTraverse(flThumbX, flThumbY, flThumbW, flThumbH);

        float flDefaultRange = m_pSliderTrack->m_pPanel->GetActualLayoutHeight() -
                               m_pSliderDefault->m_pPanel->GetActualRenderHeight();
        float flDefaultY = (1.0f - m_flDefaultValue) * flDefaultRange + flTrackY;
        float flDefaultH = m_pSliderDefault->m_pPanel->GetActualRenderHeight();
        float flDefaultW = m_pSliderDefault->m_pPanel->GetActualLayoutWidth();
        float flDefaultX = m_pSliderDefault->m_pPanel->GetActualXOffset();
        m_pSliderDefault->m_pPanel->LayoutTraverse(flDefaultX, flDefaultY, flDefaultW, flDefaultH);

        float flProgressW = m_pSliderTrackProgress->m_pPanel->GetActualLayoutWidth();
        float flProgressX = m_pSliderTrackProgress->m_pPanel->GetActualXOffset();
        m_pSliderTrackProgress->m_pPanel->LayoutTraverse(
            flProgressX, flThumbY + flThumbHeight, flProgressW, flTrackRange * flPct);
    } else {
        float flThumbWidth = m_pSliderThumb->m_pPanel->GetActualRenderWidth();
        float flTrackRange = m_pSliderTrack->m_pPanel->GetActualLayoutWidth() - flThumbWidth;
        float flTrackX = m_pSliderTrack->m_pPanel->GetActualXOffset();
        float flThumbX = flTrackRange * flPct + flTrackX;

        float flThumbH = m_pSliderThumb->m_pPanel->GetActualRenderHeight();
        float flThumbW = m_pSliderThumb->m_pPanel->GetActualLayoutWidth();
        float flThumbY = m_pSliderThumb->m_pPanel->GetActualYOffset();
        m_pSliderThumb->m_pPanel->LayoutTraverse(flThumbX, flThumbY, flThumbW, flThumbH);

        float flDefaultRange = m_pSliderTrack->m_pPanel->GetActualLayoutWidth() -
                               m_pSliderDefault->m_pPanel->GetActualRenderWidth();
        float flDefaultX = flDefaultRange * m_flDefaultValue + flTrackX;
        float flDefaultH = m_pSliderDefault->m_pPanel->GetActualRenderHeight();
        float flDefaultW = m_pSliderDefault->m_pPanel->GetActualLayoutWidth();
        float flDefaultY = m_pSliderDefault->m_pPanel->GetActualYOffset();
        m_pSliderDefault->m_pPanel->LayoutTraverse(flDefaultX, flDefaultY, flDefaultW, flDefaultH);

        float flProgressH = m_pSliderTrackProgress->m_pPanel->GetActualLayoutHeight();
        float flProgressY = m_pSliderTrackProgress->m_pPanel->GetActualYOffset();
        float flProgressX = m_pSliderTrackProgress->m_pPanel->GetActualXOffset();
        m_pSliderTrackProgress->m_pPanel->LayoutTraverse(flProgressX, flProgressY, flThumbX, flProgressH);
    }
}

} // namespace panorama
