#pragma once
// panorama::CMoviePanel and panorama::CMoviePlayer (panorama.lib inside client.dll).
// src: RTTI .?AVCMoviePanel@panorama@@ (vtable client.dll:0xccf3e0; bases CPanel2D, IUIPanelClient),
//      .?AVCMoviePlayer@panorama@@ (vtable client.dll:0xccf8e0; bases CPanel2D, IUIPanelClient),
//      .?AVCPanoramaVideoPlayer@panorama@@ (bases CRefCounted1<IVideoPlayer>, IVideoPlayer, CRefCountServiceBase<true,CRefMT>).
#include "../../../src/client.dll/include/w252_refcount.h"
#include "backgroundvideo.h"
#include "../panorama_panel2d.h"
#include "../tier1/utlbuffer.h"
#include "iuirenderengine.h"
#include "iuisoundsystem.h"
#include "panelptr.h"

// src: RTTI .?AVEVideoPlayerPlaybackError in .?AV?$CUIPanelEvent1@W4EVideoPlayerPlaybackError@@@panorama@@
enum EVideoPlayerPlaybackError : int;

// src: RTTI .?AVIVideoPlayer@@ (vtable slot 0 is the deleting destructor, client.dll:0xbb1680)
class IVideoPlayer {
public:
    virtual ~IVideoPlayer() {}
    virtual void Unk_01() = 0;
    virtual bool Load(const char* url) = 0; // src: client.dll:0xbb17b0
    virtual void Play() = 0;                  // slot 3 (+0x18) guess: name (client.dll:0xb5b059)
    virtual void Unk_04() = 0;
    virtual void Unk_05() = 0;
    virtual void SetPlaybackRate(float flRate) = 0; // slot 6 (+0x30) guess: name (client.dll:0xb5b050)
    virtual void Unk_07() = 0;
    virtual void SetRepeat(bool bRepeat) = 0; // slot 8 (+0x40) guess: name (client.dll:0xb569ea)
    virtual void Unk_09() = 0;
    virtual int GetPlaybackState() = 0; // slot 10 (+0x50) guess: name; 2 = playing (client.dll:0xb5b90a)
    virtual void Unk_11() = 0;
    virtual float GetPlaybackRate() = 0;      // slot 12 (+0x60) guess: name (client.dll:0xb5b00f)
    virtual void Unk_13() = 0;
    virtual void Unk_14() = 0;
    virtual EVideoPlayerPlaybackError GetPlaybackError() = 0; // slot 15 (+0x78) guess: name, from the event it feeds (client.dll:0xb59cd0)
};

namespace panorama {

// src: RTTI .?AVCPanoramaVideoPlayer@panorama@@ (sizeof 0x40c0 from its deleting destructor client.dll:0xbb1680)
// Layout from ~CPanoramaVideoPlayer (client.dll:0xbb1260): +0x18 video64 player, +0x20 frame-sink subobject, +0x30 render texture.
class CPanoramaVideoPlayer : public CRefCounted1<IVideoPlayer> {
public:
    explicit CPanoramaVideoPlayer(void* renderer); // src: client.dll:0xbb1050
    ~CPanoramaVideoPlayer() override;
    void Unk_01() override;
    bool Load(const char* url) override;
    void Play() override;
    void Unk_04() override;
    void Unk_05() override;
    void SetPlaybackRate(float flRate) override;
    void Unk_07() override;
    void SetRepeat(bool repeat) override;
    void Unk_09() override;
    int GetPlaybackState() override;
    void Unk_11() override;
    float GetPlaybackRate() override;
    void Unk_13() override;
    void Unk_14() override;
    EVideoPlayerPlaybackError GetPlaybackError() override;

    void GetVideoDimensions(uint32_t* punWidth, uint32_t* punHeight); // src: client.dll:0xbb2330 guess: name

    void* m_pStream;
    CVideoPlayerVideoRenderer m_VideoRenderer;
    CVideoPlayerAudioRenderer m_AudioRenderer;
    CVideoPlayerEventDispatcher m_Events;
};
static_assert(offsetof(CPanoramaVideoPlayer, m_pStream) == 0x18, "stream");
static_assert(offsetof(CPanoramaVideoPlayer, m_VideoRenderer) == 0x20, "video renderer");
static_assert(offsetof(CPanoramaVideoPlayer, m_VideoRenderer) + offsetof(CVideoPlayerVideoRenderer, m_pSurf) == 0x30, "video surface");
static_assert(offsetof(CPanoramaVideoPlayer, m_AudioRenderer) == 0x38, "audio renderer");
static_assert(offsetof(CPanoramaVideoPlayer, m_Events) == 0x4078, "event dispatcher");
static_assert(sizeof(CPanoramaVideoPlayer) == 0x40c0, "background video allocation");

class CMoviePanel : public CPanel2D {
public:
    virtual void Paint() override; // slot 3; src: str "CMoviePanel::Paint" (client.dll:0xb5b770)
    virtual void OnContentSizeTraverse(float* pflWidth, float* pflHeight, float flMaxWidth, float flMaxHeight, bool bFinalDimensions) override; // slot 6; src: client.dll:0xb5ad80
    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override; // slot 25; src: client.dll:0xb562e0

    // Called by client.dll:0xb5b4f0, expanded in 0xb59cd0 and 0xb59c30: a source that expands it defines it itself.
    CSmartPtr<CPanoramaVideoPlayer> GetVideoPlayer(); // src: client.dll:0xb5a0f0
    void SetMovie(const char* pchSrc, int eLoadMode); // src: client.dll:0xb5c170; guess: name
    void SetRepeat(bool bRepeat) { // src: client.dll:0xb569ce (inlined); guess: name
        m_bRepeat = bRepeat;
        if (m_pVideoPlayer.IsValid()) {
            m_pVideoPlayer->SetRepeat(bRepeat);
        }
    }
    void SetMuted(bool bMuted) { // src: client.dll:0xb56a3e (inlined); guess: name
        m_bMuted = bMuted;
        if (m_pVideoPlayer.IsValid()) {
            m_pVideoPlayer->m_AudioRenderer.SetVolume(m_bMuted ? 0.0f : m_flVolume);
        }
    }

    CSmartPtr<CPanoramaVideoPlayer> m_pVideoPlayer; // +0x20 (released by "CMoviePanel::Clear", client.dll:0xb56ca0)
    bool m_bPausedOnHide;                           // +0x28 guess: name (client.dll:0xb5ac30)
    bool m_bAutoPlayPending;                        // +0x29 guess: name
    CUtlBuffer m_bufMovie;                          // +0x30..+0x70 (client.dll:0xb5ac30)
    void* m_pMovieFile;                             // +0x70 guess: name
    int32_t m_nAutoPlay;                            // +0x78 0=off, 1=onload, 2=onfocus (client.dll:0xb5636e)
    bool m_bRepeat;                                 // +0x7c (client.dll:0xb5652f)
    bool m_bMuted;                                  // +0x7d (client.dll:0xb56577)
    float m_flVolume;                               // +0x80 (client.dll:0xb565b8)
    uint32_t m_nReservedFlags;                      // +0x84 guess: name
};
static_assert(offsetof(CMoviePanel, m_nAutoPlay) == 0x78, "CMoviePanel::m_nAutoPlay");
static_assert(offsetof(CMoviePanel, m_flVolume) == 0x80, "CMoviePanel::m_flVolume");
static_assert(sizeof(CMoviePanel) == 0x88, "CMoviePanel size");

// A delegate the engine calls after a delay; the same object as CUIScheduledDel of panorama_panel2d.h, with its constructor.
// guess: name (as in work/src/tus/client_panorama_batch25.cpp)
class CUIScheduledCallback {
public:
    CUIScheduledCallback(const CUtlAbstractDelegate& del); // src: client.dll:0xb63a70

    double m_flTime;            // +0x00
    int32_t m_nScheduledID;     // +0x08
    CUtlAbstractDelegate m_del; // +0x10
};
static_assert(sizeof(CUIScheduledCallback) == 0x20, "CUIScheduledCallback size");

// src: RTTI .?AVCMovieDebug@panorama@@ (vtable client.dll:0xccf660); constructor inlined in client.dll:0xb5b4f0 (0x70 bytes)
class CMovieDebug : public CPanel2D {
public:
    CMovieDebug(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID), m_updateTimer(UtlMakeDelegate(this, &CMovieDebug::UpdateLabels)) {
        m_pPanel->BLoadLayout("file://{resources}/layout/moviedebug.xml", true, false);
        m_pDimensions = FindChildInLayoutFile("Dimensions");
        m_pResolution = FindChildInLayoutFile("Resolution");
        m_pVideoSegment = FindChildInLayoutFile("VideoSegment");
        m_pVideoBandwidth = FindChildInLayoutFile("VideoBandwidth");
    }
    virtual ~CMovieDebug();

    void SetVideoPlayer(CSmartPtr<CPanoramaVideoPlayer> pVideoPlayer); // src: client.dll:0xb5c990 guess: name
    void UpdateLabels();                                              // src: client.dll:0xb5cf40 guess: name

    CSmartPtr<CPanoramaVideoPlayer> m_pVideoPlayer; // +0x20
    CPanel2D* m_pDimensions;                        // +0x28 child "Dimensions"
    CPanel2D* m_pResolution;                        // +0x30 child "Resolution"
    CPanel2D* m_pUnk38;                             // +0x38 not set by the constructor
    CPanel2D* m_pVideoSegment;                      // +0x40 child "VideoSegment"
    CPanel2D* m_pVideoBandwidth;                    // +0x48 child "VideoBandwidth"
    CUIScheduledCallback m_updateTimer;             // +0x50 calls UpdateLabels
};
static_assert(sizeof(CMovieDebug) == 0x70, "CMovieDebug size");

class CMoviePlayer : public CPanel2D {
public:
    CMoviePlayer(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xb55300
    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override; // slot 25: client.dll:0xb56660
    bool OnMouseButtonDown(const MouseData_t& code) override; // slot 14: client.dll:0xb5b4f0
    // src: str "VideoPlayerEnded" (handler registered by the constructor at client.dll:0xb5d26b)
    bool OnVideoPlayerEnded(IVideoPlayer* pPlayer);  // src: client.dll:0xb59cd0
    bool OnActivated(const CPanelPtr<IUIPanel>& pPanel, EPanelEventSource_t eSource); // src: client.dll:0xb58a10 (event "Activated")
    bool OnInputFocusSet(const CPanelPtr<IUIPanel>& pPanel);          // src: client.dll:0xb58fe0 (event "InputFocusSet")
    bool OnInputFocusLost(const CPanelPtr<IUIPanel>& pPanel);         // src: client.dll:0xb58e30 (event "InputFocusLost")
    bool OnVideoPlayerInitialized(IVideoPlayer* pPlayer);             // src: client.dll:0xb59090 (event "VideoPlayerInitalized")
    bool OnVideoPlayerPlaybackStateChange(IVideoPlayer* pPlayer);     // src: client.dll:0xb59eb0 (event "VideoPlayerPlaybackStateChange")
    bool OnVideoPlayerChangedRepresentation(IVideoPlayer* pPlayer);   // src: client.dll:0xb59c30 (event "VideoPlayerChangedRepresentation")
    bool OnTogglePlayPause(const CPanelPtr<IUIPanel>& pPanel);        // src: client.dll:0xb597c0 (event "MoviePlayerTogglePlayPause")
    bool OnFastForward(const CPanelPtr<IUIPanel>& pPanel);            // src: client.dll:0xb59170 (event "MoviePlayerFastForward")
    bool OnJumpBack(const CPanelPtr<IUIPanel>& pPanel);               // src: client.dll:0xb59230 (event "MoviePlayerJumpBack")
    bool OnVolumeControl(const CPanelPtr<IUIPanel>& pPanel);          // src: client.dll:0xb59640 (event "MoviePlayerVolumeControl")
    bool OnSelectVideoQuality(const CPanelPtr<IUIPanel>& pPanel);     // src: client.dll:0xb59330 (event "MoviePlayerSelectVideoQuality")
    bool OnSetRepresentation(const CPanelPtr<IUIPanel>& pPanel, int nRep); // src: client.dll:0xb598b0 (event "MoviePlayerSetRepresentation")
    bool OnMovieVolumeChanged(float flVolume);                        // src: client.dll:0xb59fa0 guess: name
    bool OnSoundVolumeChanged();                                      // src: client.dll:0xb59b90 guess: name
    bool OnAudioVolumeChanged(uint8_t eChannel, float flVolume);      // src: client.dll:0xb59bd0 guess: name
    void OnHideControlsTimer();                                       // src: client.dll:0xb5d1b0 guess: name
    void SetVolume(float flVolume);                                   // src: client.dll:0xb5c810 guess: name
    void SendPendingStopEvents();                    // src: client.dll:0xb5bdb0 guess: name
    void ShowPlaybackStopped();                      // src: client.dll:0xb5d370 guess: name
    bool OnKeyTyped(const KeyData_t& code) override;      // slot 10: client.dll:0xb5b1c0
    bool OnGamePadDown(const GamePadData_t& code) override; // slot 11: client.dll:0xb5af70
    void TogglePlayback();                                // src: client.dll:0xb5ce90 guess: name (the space key; plays or pauses the player)
    void StepPlaybackFaster();                            // src: client.dll:0xb59fe0 guess: name
    void UpdatePlaybackRateUI();                          // src: client.dll:0xb5d4b0 guess: name

    // guess: name. Hides the controls, or leaves full screen; for events sent to this panel or to one of its children.
    bool OnCloseControls(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xb58b50
    bool BControlsVisible();                         // src: client.dll:0xb561d0 guess: name
    void HideControls(bool bForce);                  // src: client.dll:0xb58560 guess: name and parameter name
    void SetTitleVisible(bool bVisible);             // src: client.dll:0xb587c0 guess: name and parameter name
    void SetMovie(const char* pchSrc, int eLoadMode); // src: client.dll:0xb5c610 guess: name
    void SetControls(int eControlState);              // src: client.dll:0xb5c030 guess: name

    CMoviePanel* m_pMoviePanel;               // +0x20, child "MoviePanel" found by the constructor (client.dll:0xb553c3)
    CPanelPtr<CMovieDebug> m_pMovieDebug;     // +0x28 the statistics panel of the convar @panorama_debug_movies (client.dll:0xb5b4f0)
    CPanel2D* m_pLoadingThrobber;             // +0x30 child "LoadingThrobber" (client.dll:0xb5544e)
    CPanel2D* m_pPlayIndicator;               // +0x38 child "PlayIndicator" (client.dll:0xb55423)
    CPanoramaSymbol m_symUnk40;               // +0x40 init 0xffff (client.dll:0xb55349)
    CPanel2D* m_pPlaybackTitleAndControls;    // +0x48 child "PlaybackTitleAndControls" (client.dll:0xb555dd)
    CLabel* m_pPlaybackTitle;                 // +0x50 child "PlaybackTitle" (client.dll:0xb55608, SetText at 0xb56b0c)
    bool m_bUnk58;                            // +0x58 init false (client.dll:0xb553aa)
    CPanel2D* m_pPlaybackControls;            // +0x60 child "PlaybackControls" (client.dll:0xb554a7)
    CPanel2D* m_pPlaybackProgress;            // +0x68 child "PlaybackProgress" (client.dll:0xb55500)
    CPanel2D* m_pPlayPause;                   // +0x70 child "PlayPause" (client.dll:0xb55587)
    CPanel2D* m_pPlaybackSpeed;               // +0x78 child "PlaybackSpeed" (client.dll:0xb555b2)
    CPanel2D* m_pTimeline;                    // +0x80 child "Timeline" (client.dll:0xb5552b)
    CPanel2D* m_pControlBarRow;               // +0x88 child "ControlBarRow" (client.dll:0xb55559)
    CPanel2D* m_pVolumeControl;               // +0x90 child "VolumeControl" (client.dll:0xb554d2)
    CPanel2D* m_pErrorMessage;                // +0x98 child "ErrorMessage" (client.dll:0xb55479)
    CPanelPtr<IUIPanel> m_pUnkA0;             // +0xa0 init invalid handle (client.dll:0xb55354)
    CPanelPtr<IUIPanel> m_pUnkA8;             // +0xa8 init invalid handle (client.dll:0xb55362)
    CPanel2D* m_pVideoQualityBtn;             // +0xb0 child "VideoQualityBtn" (client.dll:0xb55626)
    bool m_bLoadingLayout;                    // +0xb8 set true during BLoadLayout("movie.xml") (client.dll:0xb553b2)
    bool m_bAudioStopPending;                 // +0xb9 guess: name (sends MoviePlayerAudioStop)
    bool m_bPlaybackStopPending;              // +0xba guess: name (sends MoviePlayerPlaybackStop)
    bool m_bUnkBB;                            // +0xbb zeroed with +0xb9..+0xbc in ctor
    bool m_bUnkBC;                            // +0xbc zeroed with +0xb9..+0xbc in ctor
    int32_t m_nAutoPlay;                      // +0xc0 0=off, 1=onload, 2=onfocus (client.dll:0xb5675d)
    int32_t m_eControlState;                  // +0xc4 guess: name (0=none, 1=minimal, 2=full, client.dll:0xb56971, 0xb5af70)
    bool m_bIgnoreSpaceKey;                   // +0xc8 guess: name ("disableactivatepause", client.dll:0xb5b1c0)
    bool m_bPinControlsWindowed;              // +0xc9 guess: name ("controlsnotfullscreen", outside full screen the controls stay)
    int32_t m_nUnkCC;                         // +0xcc init -1 (client.dll:0xb55386)
    CUIScheduledCallback m_hideControlsTimer; // +0xd0 calls OnHideControlsTimer (client.dll:0xb5532e -> 0xb5d1b0)
};
static_assert(offsetof(CMoviePlayer, m_pPlaybackTitle) == 0x50, "CMoviePlayer::m_pPlaybackTitle");
static_assert(offsetof(CMoviePlayer, m_bLoadingLayout) == 0xb8, "CMoviePlayer::m_bLoadingLayout");
static_assert(offsetof(CMoviePlayer, m_bAudioStopPending) == 0xb9, "CMoviePlayer::m_bAudioStopPending");
static_assert(offsetof(CMoviePlayer, m_nAutoPlay) == 0xc0, "CMoviePlayer::m_nAutoPlay");
static_assert(offsetof(CMoviePlayer, m_bPinControlsWindowed) == 0xc9, "CMoviePlayer::m_bPinControlsWindowed");
static_assert(offsetof(CMoviePlayer, m_hideControlsTimer) == 0xd0, "CMoviePlayer::m_hideControlsTimer");
static_assert(sizeof(CMoviePlayer) == 0xf0, "CMoviePlayer size");

} // namespace panorama
