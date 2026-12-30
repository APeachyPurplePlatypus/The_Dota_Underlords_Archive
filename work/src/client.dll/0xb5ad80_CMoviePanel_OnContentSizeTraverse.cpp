// src: RTTI (.?AVCMoviePanel@panorama@@, vtable client.dll:0xccf3e0 slot 6 OnContentSizeTraverse).
// panorama::CMoviePanel::OnContentSizeTraverse (client.dll:0xb5ad80, 485 B, 3 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/movie_player.h"

namespace panorama {

// client.dll:0xb5ad80 (485 B, 3 chunks)
void CMoviePanel::OnContentSizeTraverse(float* pflWidth, float* pflHeight, float flMaxWidth, float flMaxHeight, bool bFinalDimensions) {
    m_pPanel->OnContentSizeTraverse(pflWidth, pflHeight, flMaxWidth, flMaxHeight, bFinalDimensions);
    if (!m_pVideoPlayer.IsValid())
        return;

    uint32_t unWidth = 0;
    uint32_t unHeight = 0;
    m_pVideoPlayer->GetVideoDimensions(&unWidth, &unHeight);

    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    IUIPanelStyle* pStyle = m_pPanel->AccessIUIStyle();
    float flScaleY = m_pPanel->GetActualUIScaleY();
    float flScaleX = m_pPanel->GetActualUIScaleX();
    pStyle->GetPaddingAndBorder(
        static_cast<float>(unWidth) * flScaleX,
        static_cast<float>(unHeight) * flScaleY,
        bFinalDimensions,
        &flPadLeft,
        &flPadTop,
        &flPadRight,
        &flPadBottom);

    *pflWidth = (static_cast<float>(unWidth) * m_pPanel->GetActualUIScaleX() + flPadLeft + flPadRight > *pflWidth)
                    ? (static_cast<float>(unWidth) * m_pPanel->GetActualUIScaleX() + flPadLeft + flPadRight)
                    : *pflWidth;
    *pflHeight = (static_cast<float>(unHeight) * m_pPanel->GetActualUIScaleY() + flPadTop + flPadBottom > *pflHeight)
                     ? (static_cast<float>(unHeight) * m_pPanel->GetActualUIScaleY() + flPadTop + flPadBottom)
                     : *pflHeight;
}

} // namespace panorama
