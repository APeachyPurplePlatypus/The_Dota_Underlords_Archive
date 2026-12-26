// src: client.dll panorama::CMoviePlayer (see the header). Area panorama.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/movie_player.h"

namespace panorama {

// client.dll:0xb5b1c0
bool CMoviePlayer::OnKeyTyped(const KeyData_t& code) {
    if (code.m_unCode == ' ' && !m_bIgnoreSpaceKey)
        TogglePlayback();
    return false;
}

} // namespace panorama
