#pragma once
// panorama::CMoviePanel and panorama::CMoviePlayer (panorama.lib inside client.dll).
// src: RTTI .?AVCMoviePanel@panorama@@ (vtable client.dll:0xccf3e0; bases CPanel2D, IUIPanelClient),
//      .?AVCMoviePlayer@panorama@@ (vtable client.dll:0xccf8e0; bases CPanel2D, IUIPanelClient),
//      .?AVCPanoramaVideoPlayer@panorama@@ (bases CRefCounted1<IVideoPlayer>, IVideoPlayer, CRefCountServiceBase<true,CRefMT>).
#include "../../../src/client.dll/include/w252_refcount.h"
#include "../panorama_panel2d.h"
#include "panelptr.h"

// src: RTTI .?AVEVideoPlayerPlaybackError in .?AV?$CUIPanelEvent1@W4EVideoPlayerPlaybackError@@@panorama@@
enum EVideoPlayerPlaybackError : int;

// src: RTTI .?AVIVideoPlayer@@ (vtable slot 0 is the deleting destructor, client.dll:0xbb1680)
class IVideoPlayer {
public:
    virtual ~IVideoPlayer() {}
    virtual void Unk_01() = 0;
    virtual void Unk_02() = 0;
    virtual void Play() = 0;                  // slot 3 (+0x18) guess: name (client.dll:0xb5b059)
    virtual void Unk_04() = 0;
    virtual void Unk_05() = 0;
    virtual void SetPlaybackRate(float flRate) = 0; // slot 6 (+0x30) guess: name (client.dll:0xb5b050)
    virtual void Unk_07() = 0;
    virtual void Unk_08() = 0;
    virtual void Unk_09() = 0;
    virtual int GetPlaybackState() = 0; // slot 10 (+0x50) guess: name; 2 = playing (client.dll:0xb5b90a)
    virtual void Unk_11() = 0;
    virtual float GetPlaybackRate() = 0;      // slot 12 (+0x60) guess: name (client.dll:0xb5b00f)
    virtual void Unk_13() = 0;
    virtual void Unk_14() = 0;
    virtual EVideoPlayerPlaybackError GetPlaybackError() = 0; // slot 15 (+0x78) guess: name, from the event it feeds (client.dll:0xb59cd0)
};

namespace panorama {

class IUIRenderEngine {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    // slot 2 (+0x10) client.dll:0xb5b8f2; guess: method and parameter names
    virtual void DrawTexturedRect(void* pTexture, uint32_t unFlags, float flLeft, float flTop, float flRight, float flBottom,
                                  float flU0, float flV0, float flU1, float flV1) = 0;
    // slots 3..11 (+0x18..+0x58) uncalled render primitives; guess: names
    virtual void DrawTexturedRectEx() = 0;    // slot 3 (+0x18)
    virtual void DrawColoredRect() = 0;       // slot 4 (+0x20)
    virtual void DrawGradientRect() = 0;      // slot 5 (+0x28)
    virtual void DrawBorder() = 0;            // slot 6 (+0x30)
    virtual void DrawBoxShadow() = 0;         // slot 7 (+0x38)
    virtual void DrawTextLayout() = 0;        // slot 8 (+0x40)
    virtual void PushClipRect() = 0;          // slot 9 (+0x48)
    virtual void PopClipRect() = 0;           // slot 10 (+0x50)
    virtual void FlushDrawCommands() = 0;     // slot 11 (+0x58)
    // slot 12 (+0x60) client.dll:0xb612a2 (CRenderPanel::Paint); guess: method and parameter names
    virtual void DrawRenderTexture(void* pRenderTexture, float flLeft, float flTop, float flRight, float flBottom,
                                   float flPadLeft, float flPadRight, float flPadTop, float flPadBottom,
                                   uint8_t unFlags) = 0;
};

// src: RTTI .?AVCPanoramaVideoPlayer@panorama@@ (sizeof 0x40c0 from its deleting destructor client.dll:0xbb1680)
// Layout from ~CPanoramaVideoPlayer (client.dll:0xbb1260): +0x18 video64 player, +0x20 frame-sink subobject, +0x30 render texture.
class CPanoramaVideoPlayer : public CRefCounted1<IVideoPlayer> {
public:
    struct FrameSink_t { // src: client.dll:0xbb141f (vtable 0xcdc2a8 at +0x20, pointer at +0x28); guess: name
        void* m_pVTable;
        void* m_pContext;
    };

    void GetVideoDimensions(uint32_t* punWidth, uint32_t* punHeight); // src: client.dll:0xbb2330 guess: name

    IVideoPlayer* m_pVideoPlayer; // +0x18
    FrameSink_t m_FrameSink;      // +0x20
    void* m_pTexture;             // +0x30
};
static_assert(offsetof(CPanoramaVideoPlayer, m_pTexture) == 0x30, "CPanoramaVideoPlayer::m_pTexture");

class CMoviePanel : public CPanel2D {
public:
    virtual void Paint() override; // slot 3; src: str "CMoviePanel::Paint" (client.dll:0xb5b770)
    virtual void OnContentSizeTraverse(float* pflWidth, float* pflHeight, float flMaxWidth, float flMaxHeight, bool bFinalDimensions) override; // slot 6; src: client.dll:0xb5ad80

    // Called by client.dll:0xb5b4f0, expanded in 0xb59cd0 and 0xb59c30: a source that expands it defines it itself.
    CSmartPtr<CPanoramaVideoPlayer> GetVideoPlayer(); // src: client.dll:0xb5a0f0

    CSmartPtr<CPanoramaVideoPlayer> m_pVideoPlayer; // +0x20 (released by "CMoviePanel::Clear", client.dll:0xb56ca0)
};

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
    bool OnMouseButtonDown(const MouseData_t& code) override; // slot 14: client.dll:0xb5b4f0
    // src: str "VideoPlayerEnded" (handler registered by the constructor at client.dll:0xb5d26b)
    bool OnVideoPlayerEnded(IVideoPlayer* pPlayer);  // src: client.dll:0xb59cd0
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

    CMoviePanel* m_pMoviePanel; // +0x20, child "MoviePanel" found by the constructor (client.dll:0xb553c3)
    CPanelPtr<CMovieDebug> m_pMovieDebug; // +0x28 the statistics panel of the convar @panorama_debug_movies (client.dll:0xb5b4f0)
    uint8_t m_Opaque30[0x89];   // +0x30 RULE-EXCEPTION: filler-member, player state not used here
    bool m_bAudioStopPending;    // +0xb9 guess: name (sends MoviePlayerAudioStop)
    bool m_bPlaybackStopPending; // +0xba guess: name (sends MoviePlayerPlaybackStop)
    uint8_t m_Opaquebb[0x09];    // +0xbb RULE-EXCEPTION: filler-member, player state not used here
    int32_t m_eControlState;     // +0xc4 guess: name (2 = fullscreen/playback controls active, client.dll:0xb5af70)
    bool m_bIgnoreSpaceKey;      // +0xc8 guess: name (client.dll:0xb5b1c0; the space key does nothing when set)
    bool m_bPinControlsWindowed; // +0xc9 guess: name (outside full screen the controls stay)
};
static_assert(offsetof(CMoviePlayer, m_bAudioStopPending) == 0xb9, "CMoviePlayer::m_bAudioStopPending");
static_assert(offsetof(CMoviePlayer, m_bPinControlsWindowed) == 0xc9, "CMoviePlayer::m_bPinControlsWindowed");

} // namespace panorama
