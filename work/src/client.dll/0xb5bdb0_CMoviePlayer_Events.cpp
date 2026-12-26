// src: event names from the registrars of the event types below; event classes from RTTI (.?AVCUIPanelEvent0@panorama@@, .?AVCUIEvent0@panorama@@,
//      .?AV?$CUIPanelEvent1@W4EVideoPlayerPlaybackError@@@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "../../include/source2/panorama/movie_player.h"

namespace panorama {

struct MoviePlayerAudioStop {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cd74
    static CUIEventType s_EventType;   // src: client.dll:0x104cd74
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct MoviePlayerPlaybackStop {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cd7c
    static CUIEventType s_EventType;   // src: client.dll:0x104cd7c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct MoviePlayerPlaybackEnded {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cd80
    static CUIEventType s_EventType;   // src: client.dll:0x104cd80
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, EVideoPlayerPlaybackError arg0) {
        return new CUIPanelEvent1<EVideoPlayerPlaybackError>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

struct MoviePlayerFullscreenControl {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cd98
    static CUIEventType s_EventType;   // src: client.dll:0x104cd98
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// guess: name. True when pPanel is below pAncestor in the panel tree.
inline bool IsPanelDescendantOf(CPanel2D* pPanel, const CPanel2D* pAncestor) {
    return pPanel->m_pPanel->IsDescendantOf(pAncestor ? pAncestor->m_pPanel : nullptr);
}

// client.dll:0xb5a0f0, expanded in 0xb59cd0
inline CSmartPtr<CPanoramaVideoPlayer> CMoviePanel::GetVideoPlayer() { return m_pVideoPlayer; }

// client.dll:0xb58b50
bool CMoviePlayer::OnCloseControls(const CPanelPtr<IUIPanel>& pPanel) {
    CPanel2D* pTarget = ToPanel2D(pPanel.Get());
    if (pTarget == this || IsPanelDescendantOf(pTarget, this)) {
        bool bKeepControls = m_bPinControlsWindowed && !m_pPanel->HasClass("Fullscreen");
        if (BControlsVisible() && !bKeepControls) {
            HideControls(false);
            SetTitleVisible(false);
            return true;
        }
        if (m_pPanel->HasClass("Fullscreen")) {
            DispatchEvent(MoviePlayerFullscreenControl(), this);
            return true;
        }
    }
    return false;
}

// client.dll:0xb5bdb0
void CMoviePlayer::SendPendingStopEvents() {
    if (m_bAudioStopPending) {
        m_bAudioStopPending = false;
        DispatchEvent(MoviePlayerAudioStop(), this);
    }
    if (m_bPlaybackStopPending) {
        m_bPlaybackStopPending = false;
        DispatchEvent(MoviePlayerPlaybackStop(), this);
    }
}

// client.dll:0xb59cd0
bool CMoviePlayer::OnVideoPlayerEnded(IVideoPlayer* pPlayer) {
    if (!pPlayer || pPlayer != m_pMoviePanel->GetVideoPlayer().GetObject())
        return false;
    ShowPlaybackStopped();
    DispatchEvent(MoviePlayerPlaybackEnded(), this, pPlayer->GetPlaybackError());
    m_pPanel->RemoveClass("IsPlaying");
    return false;
}

} // namespace panorama
