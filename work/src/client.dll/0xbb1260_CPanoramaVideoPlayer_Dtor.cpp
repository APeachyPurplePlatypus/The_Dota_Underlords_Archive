// src: RTTI (.?AVCPanoramaVideoPlayer@panorama@@, .?AVCVideoPlayerAudioRenderer@panorama@@,
//      .?AVCVideoPlayerVideoRenderer@panorama@@, .?AVIVideoPlayer@@,
//      .?AV?$CRefCounted1@VIVideoPlayer@@V?$CRefCountServiceBase@$00VCRefMT@@@@@@)
//      imp video64.dll!DeleteVideoPlayer, tier0.dll!CThreadEvent::Set/Reset, ~CThreadSyncObject
// Reconstructed panorama::CPanoramaVideoPlayer::~CPanoramaVideoPlayer (client.dll:0xbb1260, 508 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuiengine.h"
#include <intrin.h>

extern "C" __declspec(dllimport) void DeleteVideoPlayer(void* pPlayer);

class __declspec(dllimport) CThreadSyncObject {
public:
    ~CThreadSyncObject();

    void* m_hSyncObject;
    bool m_bInited;
};

class __declspec(dllimport) CThreadEvent : public CThreadSyncObject {
public:
    bool Set();
    bool Reset();
};

class IVideoPlayer {
public:
    virtual ~IVideoPlayer() {}
};

class CRefMT {};

template <int N, class T>
class CRefCountServiceBase {
public:
    virtual ~CRefCountServiceBase() = default;
    int32_t m_nRefCount; // +0x08
};

template <class TBase, class TService>
class CRefCounted1 : public TBase, public TService {};

namespace panorama {

extern CPanoramaSymbol g_symVideoAudioA; // src: client.dll:0x104dcb8
extern CPanoramaSymbol g_symVideoAudioB; // src: client.dll:0x104dcbc

class IVideoPlayerObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Shutdown(); // slot 4 (+0x20)
};

class IVideoTextureRef {
public:
    virtual void v0();
    virtual void Release(); // slot 1 (+0x08)
};

class IAudioOutput {
public:
    virtual void v0();
    virtual void DestroyStream(void* pStream); // slot 1 (+0x08)
};

class IUISoundSystemAudio {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void DestroyStream(void* pStream); // slot 9 (+0x48)
    virtual void v10();
    virtual void StopAudio(); // slot 11 (+0x58)
};

template <class T>
class CVideoTextureSmartPtr {
public:
    ~CVideoTextureSmartPtr() {
        if (m_pObject) {
            m_pObject->Release();
        }
    }
    T* m_pObject;
};

// src: RTTI .?AVCVideoPlayerVideoRenderer@panorama@@
class CVideoPlayerVideoRenderer {
public:
    virtual ~CVideoPlayerVideoRenderer() {
        m_pDevice = nullptr;
    }

    void* m_pDevice;                                     // +0x08
    CVideoTextureSmartPtr<IVideoTextureRef> m_pTexture;  // +0x10
};

struct CInterlockedInt {
    volatile long m_value; // volatile: matches xchg + reload
    long operator=(long n) {
        _InterlockedExchange(&m_value, n);
        return m_value;
    }
};

// src: RTTI .?AVCVideoPlayerAudioRenderer@panorama@@
class CVideoPlayerAudioRenderer {
public:
    bool OnAudioEventA(void* pEvent); // src: guess - client.dll:0xbb2520
    bool OnAudioEventB(void* pEvent); // src: guess - client.dll:0xbb2490

    void Stop() {
        m_nStop = 1;
        m_Event.Set();
    }

    void Resume() {
        m_nStop = 0;
        m_Event.Reset();
    }

    void DestroyStream() {
        if (m_pStream) {
            reinterpret_cast<IUISoundSystemAudio*>(UIEngine()->UISoundSystem())->StopAudio();
            if (m_pOutput) {
                m_pOutput->DestroyStream(m_pStream);
            } else {
                reinterpret_cast<IUISoundSystemAudio*>(UIEngine()->UISoundSystem())->DestroyStream(m_pStream);
            }
            m_pStream = nullptr;
        }
    }

    void ShutdownStream() {
        DestroyStream();
        Resume();
    }

    virtual ~CVideoPlayerAudioRenderer() {
        if (UIEngine()) {
            UIEngine()->UnregisterForUnhandledEvent(
                g_symVideoAudioA, UtlMakeDelegate(this, &CVideoPlayerAudioRenderer::OnAudioEventA));
        }
        if (UIEngine()) {
            UIEngine()->UnregisterForUnhandledEvent(
                g_symVideoAudioB, UtlMakeDelegate(this, &CVideoPlayerAudioRenderer::OnAudioEventB));
        }
        DestroyStream();
    }

    CInterlockedInt m_nStop;  // +0x08
    CThreadEvent m_Event;     // +0x10
    IAudioOutput* m_pOutput;  // +0x20
    void* m_pStream;          // +0x28
    bool m_bInitialized;      // +0x30
    float m_flVolume;         // +0x34
    uint32_t m_arrPcm[0x1000];
    int32_t m_nWritePos;
    int32_t m_nSampleRate;
};

class CVideoPlayerEventDispatcher {
public:
    ~CVideoPlayerEventDispatcher(); // src: client.dll:0xbb1560

    void* m_pVtable;
    void* m_pOwner;
    void* m_pVecAMem;
    int32_t m_nVecAAlloc;
    int32_t m_nVecAGrow;
    int32_t m_nVecASize;
    int32_t m_nVecAPad;
    void* m_pVecBMem;
    int32_t m_nVecBAlloc;
    int32_t m_nVecBGrow;
    int32_t m_nVecBSize;
    int32_t m_nVecBPad;
    void* m_pField40;
};

// src: RTTI .?AVCPanoramaVideoPlayer@panorama@@
class CPanoramaVideoPlayer : public CRefCounted1<IVideoPlayer, CRefCountServiceBase<1, CRefMT>> {
public:
    ~CPanoramaVideoPlayer() override;

    IVideoPlayerObj* m_pVideoPlayer;             // +0x18
    CVideoPlayerVideoRenderer m_VideoRenderer;   // +0x20
    CVideoPlayerAudioRenderer m_AudioRenderer;   // +0x38
    CVideoPlayerEventDispatcher m_Events;        // +0x4078
};

// client.dll:0xbb1260 (508 B)
CPanoramaVideoPlayer::~CPanoramaVideoPlayer() {
    m_AudioRenderer.Stop();

    if (m_pVideoPlayer) {
        m_pVideoPlayer->Shutdown();
    }

    m_AudioRenderer.ShutdownStream();

    if (m_pVideoPlayer) {
        DeleteVideoPlayer(m_pVideoPlayer);
    }
    m_pVideoPlayer = nullptr;
}

} // namespace panorama
