// src: RTTI .?AVCMoviePlayer@panorama@@ (vtable client.dll:0xccf8e0 slot 11);
//      panorama::CPanel2D::OnGamePadDown (client.dll:0x74440), CMoviePanel::GetVideoPlayer (0xb5a0f0),
//      HideControls (0xb58560), SetTitleVisible (0xb587c0), StepPlaybackFaster (0xb59fe0), UpdatePlaybackRateUI (0xb5d4b0).
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#include "source2/panorama/movie_player.h"

namespace panorama {

inline CSmartPtr<CPanoramaVideoPlayer> CMoviePanel::GetVideoPlayer() {
    return m_pVideoPlayer;
}

static const float s_flPlaybackRates[] = { 1.0f, 2.0f, 8.0f, 16.0f, 32.0f };

// client.dll:0xb5af70 (307 B)
bool CMoviePlayer::OnGamePadDown(const GamePadData_t& code) {
    switch (code.m_eCode) {
    case 12:
        if (m_eControlState == 2) {
            HideControls(true);
            SetTitleVisible(true);
            return true;
        }
        break;
    case 15:
        if (m_eControlState == 2) {
            IVideoPlayer* pPlayer = m_pMoviePanel->GetVideoPlayer().GetObject();
            if (pPlayer) {
                float flCurRate = pPlayer->GetPlaybackRate();
                float flNewRate = 1.0f;
                for (int i = 4; i > 0; --i) {
                    if (flCurRate > s_flPlaybackRates[i]) {
                        flNewRate = s_flPlaybackRates[i];
                        break;
                    }
                }
                pPlayer->SetPlaybackRate(flNewRate);
                pPlayer->Play();
                UpdatePlaybackRateUI();
            }
            return true;
        }
        break;
    case 16:
        if (m_eControlState == 2) {
            StepPlaybackFaster();
            return true;
        }
        break;
    default:
        break;
    }
    return CPanel2D::OnGamePadDown(code);
}

} // namespace panorama
