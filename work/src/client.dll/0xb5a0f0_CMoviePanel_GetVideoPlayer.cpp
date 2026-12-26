// src: RTTI .?AVCMoviePanel@panorama@@ (vtable client.dll:0xccf3e0; bases CPanel2D, IUIPanelClient),
//      .?AVCPanoramaVideoPlayer@panorama@@ (bases CRefCounted1<IVideoPlayer>, IVideoPlayer, CRefCountServiceBase<true,CRefMT>);
//      str "CMoviePanel::Clear" (client.dll:0xb56ca0 releases and clears the player held at +0x20).
// client.dll:0xb5a0f0 returns CMoviePanel's video player smart pointer by value (caller CMoviePlayer 0xb5b6eb,
// str "file://{resources}/layout/moviedebug.xml", hands it to the CMovieDebug panel).
// client.dll:0xb59c30 is CMoviePlayer's "VideoPlayerChangedRepresentation" handler; it inlines GetVideoPlayer.
#include "include/w252_refcount.h"
#include "../../include/source2/panorama_panel2d.h"

// src: RTTI .?AVIVideoPlayer@@ (vtable slot 0 is the deleting destructor, client.dll:0xbb1680)
class IVideoPlayer {
public:
    virtual ~IVideoPlayer() {}
};

namespace panorama {

// src: RTTI .?AVCPanoramaVideoPlayer@panorama@@ (sizeof 0x40c0 from its deleting destructor client.dll:0xbb1680)
class CPanoramaVideoPlayer : public CRefCounted1<IVideoPlayer> {
};

// src: RTTI .?AVCMoviePanel@panorama@@
class CMoviePanel : public CPanel2D {
public:
    // guess: name. FUN_00b5a0f0
    CSmartPtr<CPanoramaVideoPlayer> GetVideoPlayer();

    CSmartPtr<CPanoramaVideoPlayer> m_pVideoPlayer; // +0x20 (released by "CMoviePanel::Clear")
};

CSmartPtr<CPanoramaVideoPlayer> CMoviePanel::GetVideoPlayer() {
    return m_pVideoPlayer;
}

// src: RTTI .?AVCMoviePlayer@panorama@@ (vtable client.dll:0xccf8e0; bases CPanel2D, IUIPanelClient)
class CMoviePlayer : public CPanel2D {
public:
    // src: str "VideoPlayerChangedRepresentation" (handler registered by the constructor, client.dll:0xb557b1)
    bool OnVideoPlayerChangedRepresentation(IVideoPlayer* pPlayer);

    CMoviePanel* m_pMoviePanel; // +0x20, child "MoviePanel" found by the constructor (client.dll:0xb553c3)
};

bool CMoviePlayer::OnVideoPlayerChangedRepresentation(IVideoPlayer* pPlayer) {
    if (!pPlayer || pPlayer != m_pMoviePanel->GetVideoPlayer().GetObject())
        return false;
    return true;
}

} // namespace panorama
