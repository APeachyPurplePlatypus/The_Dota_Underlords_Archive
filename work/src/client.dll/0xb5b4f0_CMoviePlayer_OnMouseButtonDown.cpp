// src: RTTI .?AVCMoviePlayer@panorama@@ (vtable client.dll:0xccf8e0 slot 14); str "file://{resources}/layout/moviedebug.xml"
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#include "source2/panorama/movie_player.h"
#include "source2/tier1/convar.h"

extern ConVar panorama_debug_movies; // src: client.dll:0x11235a0 str "@panorama_debug_movies"

namespace panorama {

// client.dll:0xb5b4f0. A click opens the statistics of the movie, the next one closes them.
bool CMoviePlayer::OnMouseButtonDown(const MouseData_t& code) {
    if (!panorama_debug_movies.GetBool() || code.m_nRepeats || code.m_nButton != 1)
        return false;

    if (CMovieDebug* pOpenPanel = m_pMovieDebug.Get()) {
        delete pOpenPanel;
        return true;
    }

    CMovieDebug* pMovieDebug = m_pMovieDebug.Assign(new CMovieDebug(this, nullptr));
    MoveChildBefore(pMovieDebug, m_pMoviePanel);
    pMovieDebug->SetVideoPlayer(m_pMoviePanel->GetVideoPlayer());
    return true;
}

} // namespace panorama
