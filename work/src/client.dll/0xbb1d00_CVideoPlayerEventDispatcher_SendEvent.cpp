// src: event names from the registrars of the event types below; event classes from RTTI (.?AV?$CUIEvent1@PEAVIVideoPlayer@@@panorama@@).
//      .?AV?$CUIEvent2@PEAVCVideoPlayerEventDispatcher@panorama@@W4EVideoPlayerEvent@@@panorama@@ (the queued form, client.dll:0xbb2997).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"

class IVideoPlayer;

// src: RTTI name W4EVideoPlayerEvent; guess: enumerator names, from the panel events they select.
enum EVideoPlayerEvent : int {
    k_EVideoPlayerEventInitalized = 0,
    k_EVideoPlayerEventRepeated = 1,
    k_EVideoPlayerEventEnded = 2,
    k_EVideoPlayerEventPlaybackStateChange = 3,
    k_EVideoPlayerEventChangedRepresentation = 4,
};

namespace panorama {

struct VideoPlayerInitalized {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c35c
    static CUIEventType s_EventType;   // src: client.dll:0x104c35c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, IVideoPlayer* arg0) {
        return new CUIEvent1<IVideoPlayer*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

struct VideoPlayerRepeated {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c360
    static CUIEventType s_EventType;   // src: client.dll:0x104c360
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, IVideoPlayer* arg0) {
        return new CUIEvent1<IVideoPlayer*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

struct VideoPlayerEnded {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c364
    static CUIEventType s_EventType;   // src: client.dll:0x104c364
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, IVideoPlayer* arg0) {
        return new CUIEvent1<IVideoPlayer*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

struct VideoPlayerPlaybackStateChange {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c368
    static CUIEventType s_EventType;   // src: client.dll:0x104c368
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, IVideoPlayer* arg0) {
        return new CUIEvent1<IVideoPlayer*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

struct VideoPlayerChangedRepresentation {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c36c
    static CUIEventType s_EventType;   // src: client.dll:0x104c36c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, IVideoPlayer* arg0) {
        return new CUIEvent1<IVideoPlayer*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

class CVideoPlayerEventDispatcher {
public:
    void SendEvent(EVideoPlayerEvent eEvent, IUIPanel* pPanel); // guess: name

    void* m_pUnk00;
    IVideoPlayer* m_pVideoPlayer; // +0x08 (argument of every event)
};

// client.dll:0xbb1d00
void CVideoPlayerEventDispatcher::SendEvent(EVideoPlayerEvent eEvent, IUIPanel* pPanel) {
    if (eEvent == k_EVideoPlayerEventInitalized)
        DispatchEvent(VideoPlayerInitalized(), pPanel->ClientPtr(), m_pVideoPlayer);
    else if (eEvent == k_EVideoPlayerEventEnded)
        DispatchEvent(VideoPlayerEnded(), pPanel->ClientPtr(), m_pVideoPlayer);
    else if (eEvent == k_EVideoPlayerEventRepeated)
        DispatchEvent(VideoPlayerRepeated(), pPanel->ClientPtr(), m_pVideoPlayer);
    else if (eEvent == k_EVideoPlayerEventPlaybackStateChange)
        DispatchEvent(VideoPlayerPlaybackStateChange(), pPanel->ClientPtr(), m_pVideoPlayer);
    else if (eEvent == k_EVideoPlayerEventChangedRepresentation)
        DispatchEvent(VideoPlayerChangedRepresentation(), pPanel->ClientPtr(), m_pVideoPlayer);
}

} // namespace panorama
