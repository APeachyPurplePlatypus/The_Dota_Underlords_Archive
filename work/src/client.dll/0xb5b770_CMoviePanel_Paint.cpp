// src: RTTI (.?AVCMoviePanel@panorama@@, vtable client.dll:0xccf3e0),
//      str "CMoviePanel::Paint" @ client.dll:0xccfde8, "PanoramaUI" @ client.dll:0xd00b10.
// panorama::CMoviePanel::Paint (client.dll:0xb5b770, 463 B, 4 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/movie_player.h"
#include "source2/tier0/vprof.h"

namespace panorama {

// client.dll:0xb5b770 (463 B, 4 chunks)
void CMoviePanel::Paint() {
    VPROF_BUDGET("CMoviePanel::Paint", "PanoramaUI");
    CPanel2D::Paint();
    if (!m_pVideoPlayer.IsValid())
        return;

    if (m_pVideoPlayer->m_VideoRenderer.m_pSurf) {
        float flLeft, flTop, flRight, flBottom;
        IUIPanelStyle* pStyle = m_pPanel->AccessIUIStyle();
        float flHeight = m_pPanel->GetActualLayoutHeight();
        float flWidth = m_pPanel->GetActualLayoutWidth();
        pStyle->GetPaddingAndBorder(flWidth, flHeight, false, &flLeft, &flTop, &flRight, &flBottom);

        IUIRenderEngine* pRenderEngine = AccessRenderingEngine();
        float flHeight2 = m_pPanel->GetActualLayoutHeight();
        float flWidth2 = m_pPanel->GetActualLayoutWidth();
        pRenderEngine->DrawTexturedRect(
            m_pVideoPlayer->m_VideoRenderer.m_pSurf,
            0,
            flLeft,
            flTop,
            flWidth2 - flRight,
            flHeight2 - flBottom,
            0.0f, 0.0f, 1.0f, 1.0f);
    }

    if (m_pVideoPlayer->GetPlaybackState() != 2) {
        SetRepaint(0);
    }
}

} // namespace panorama
