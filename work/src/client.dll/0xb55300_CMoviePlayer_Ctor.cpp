// src: RTTI (.?AVCMoviePlayer@panorama@@, vtable client.dll:0xccf8e0),
//      str "file://{resources}/layout/movie.xml" @ 0xccfb98, "MoviePanel" @ 0xcce8d8,
//      "PlayIndicator" @ 0xccfbc0, "LoadingThrobber" @ 0xccfbd0, "ErrorMessage" @ 0xccfbe0,
//      "PlaybackControls" @ 0xccfbf0, "VolumeControl" @ 0xccfc08, "PlaybackProgress" @ 0xccfc18,
//      "Timeline" @ 0xccfc30, "ControlBarRow" @ 0xccfc40, "PlayPause" @ 0xccfc50,
//      "PlaybackSpeed" @ 0xccfc60, "PlaybackTitleAndControls" @ 0xccfc70,
//      "PlaybackTitle" @ 0xccfc90, "VideoQualityBtn" @ 0xccfca0.
// panorama::CMoviePlayer::CMoviePlayer (client.dll:0xb55300, 1926 B).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/movie_player.h"

namespace panorama {

extern CPanoramaSymbol g_Event_Activated;                        // src: client.dll:0x104c120
extern CPanoramaSymbol g_Event_Cancelled;                        // src: client.dll:0x104c124
extern CPanoramaSymbol g_Event_InputFocusSet;                    // src: client.dll:0x104c130
extern CPanoramaSymbol g_Event_InputFocusLost;                   // src: client.dll:0x104c134
extern CPanoramaSymbol g_Event_VideoPlayerInitalized;            // src: client.dll:0x104c35c
extern CPanoramaSymbol g_Event_VideoPlayerPlaybackStateChange;   // src: client.dll:0x104c368
extern CPanoramaSymbol g_Event_VideoPlayerChangedRepresentation; // src: client.dll:0x104c36c
extern CPanoramaSymbol g_Event_MoviePlayerTogglePlayPause;       // src: client.dll:0x104cd84
extern CPanoramaSymbol g_Event_MoviePlayerFastForward;           // src: client.dll:0x104cd88
extern CPanoramaSymbol g_Event_VideoPlayerEnded;                 // src: client.dll:0x104c364
extern CPanoramaSymbol g_Event_MoviePlayerJumpBack;              // src: client.dll:0x104cd90
extern CPanoramaSymbol g_Event_MoviePlayerVolumeControl;         // src: client.dll:0x104cd94
extern CPanoramaSymbol g_Event_MoviePlayerSelectVideoQuality;    // src: client.dll:0x104cda0
extern CPanoramaSymbol g_Event_MoviePlayerSetRepresentation;     // src: client.dll:0x104cd9c
extern CPanoramaSymbol g_Event_MoviePlayerVolumeChanged;         // src: client.dll:0x104cda4
extern CPanoramaSymbol g_Event_SoundVolumeChanged;               // src: client.dll:0x104c304
extern CPanoramaSymbol g_Event_AudioVolumeChanged;               // src: client.dll:0x104c300

static inline CPanoramaSymbol InvalidPanoramaSymbol() {
    CPanoramaSymbol sym;
    sym.m_nId = 0xffff;
    return sym;
}

// client.dll:0xb55300 (1926 B)
CMoviePlayer::CMoviePlayer(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID, 2),
      m_pMovieDebug(),
      m_symUnk40(InvalidPanoramaSymbol()),
      m_pUnkA0(),
      m_pUnkA8(),
      m_hideControlsTimer(UtlMakeDelegate(this, &CMoviePlayer::OnHideControlsTimer)) {
    m_nUnkCC = -1;
    m_nAutoPlay = 0;
    m_eControlState = 0;
    m_bIgnoreSpaceKey = false;
    m_bPinControlsWindowed = false;
    m_bAudioStopPending = false;
    m_bPlaybackStopPending = false;
    m_bUnkBB = false;
    m_bUnkBC = false;
    m_bUnk58 = false;
    m_pMoviePanel = nullptr;
    m_bLoadingLayout = true;
    m_pPanel->BLoadLayout("file://{resources}/layout/movie.xml", true, false);
    m_bLoadingLayout = false;

    m_pMoviePanel = static_cast<CMoviePanel*>(FindChildInLayoutFile("MoviePanel"));
    m_pPlayIndicator = FindChildInLayoutFile("PlayIndicator");
    m_pLoadingThrobber = FindChildInLayoutFile("LoadingThrobber");
    m_pErrorMessage = FindChildInLayoutFile("ErrorMessage");
    m_pPlaybackControls = FindChildInLayoutFile("PlaybackControls");
    m_pVolumeControl = FindChildInLayoutFile("VolumeControl");
    m_pPlaybackProgress = FindChildInLayoutFile("PlaybackProgress");
    m_pTimeline = FindChildInLayoutFile("Timeline");
    m_pControlBarRow = FindChildInLayoutFile("ControlBarRow");
    m_pPlayPause = FindChildInLayoutFile("PlayPause");
    m_pPlaybackSpeed = FindChildInLayoutFile("PlaybackSpeed");
    m_pPlaybackTitleAndControls = FindChildInLayoutFile("PlaybackTitleAndControls");
    m_pPlaybackTitle = static_cast<CLabel*>(FindChildInLayoutFile("PlaybackTitle"));
    m_pVideoQualityBtn = FindChildInLayoutFile("VideoQualityBtn");

    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_Activated, this, UtlMakeDelegate(this, &CMoviePlayer::OnActivated));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_Cancelled, this, UtlMakeDelegate(this, &CMoviePlayer::OnCloseControls));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_InputFocusSet, this, UtlMakeDelegate(this, &CMoviePlayer::OnInputFocusSet));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_InputFocusLost, this, UtlMakeDelegate(this, &CMoviePlayer::OnInputFocusLost));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_VideoPlayerInitalized, this, UtlMakeDelegate(this, &CMoviePlayer::OnVideoPlayerInitialized));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_VideoPlayerPlaybackStateChange, this, UtlMakeDelegate(this, &CMoviePlayer::OnVideoPlayerPlaybackStateChange));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_VideoPlayerChangedRepresentation, this, UtlMakeDelegate(this, &CMoviePlayer::OnVideoPlayerChangedRepresentation));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_MoviePlayerTogglePlayPause, this, UtlMakeDelegate(this, &CMoviePlayer::OnTogglePlayPause));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_MoviePlayerFastForward, this, UtlMakeDelegate(this, &CMoviePlayer::OnFastForward));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_VideoPlayerEnded, this, UtlMakeDelegate(this, &CMoviePlayer::OnVideoPlayerEnded));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_MoviePlayerJumpBack, this, UtlMakeDelegate(this, &CMoviePlayer::OnJumpBack));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_MoviePlayerVolumeControl, this, UtlMakeDelegate(this, &CMoviePlayer::OnVolumeControl));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_MoviePlayerSelectVideoQuality, this, UtlMakeDelegate(this, &CMoviePlayer::OnSelectVideoQuality));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_MoviePlayerSetRepresentation, this, UtlMakeDelegate(this, &CMoviePlayer::OnSetRepresentation));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(g_Event_MoviePlayerVolumeChanged, this, UtlMakeDelegate(this, &CMoviePlayer::OnMovieVolumeChanged));
    }
    if (UIEngine()) {
        UIEngine()->RegisterForUnhandledEvent(g_Event_SoundVolumeChanged, UtlMakeDelegate(this, &CMoviePlayer::OnSoundVolumeChanged));
    }
    if (UIEngine()) {
        UIEngine()->RegisterForUnhandledEvent(g_Event_AudioVolumeChanged, UtlMakeDelegate(this, &CMoviePlayer::OnAudioVolumeChanged));
    }

    SetVolume(UIEngine()->UISoundSystem()->GetMovieVolume(true));
    m_pPanel->SetAcceptsFocus(true);
}

} // namespace panorama
