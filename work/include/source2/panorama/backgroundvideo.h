#pragma once
#include "../panorama_panel_ops_p21.h"
#include "../tier0_threadtools.h"
#include "panelptr.h"

class IVideoPlayer;

extern "C" __declspec(dllimport) const char* V_GetFileExtension(const char* path);
extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char*, const char*, int);
__declspec(dllimport) void DevWarning(const char*, ...);

namespace panorama {
// src: RTTI and client.dll:0xbb1260_CPanoramaVideoPlayer_Dtor.cpp, 0xbb1170.
class CVideoPlayerAudioRenderer {
public:
    virtual ~CVideoPlayerAudioRenderer();
    void SetVolume(float flVolume); // src: client.dll:0xbb2770 guess: name
    CInterlockedIntT<int> m_nStop;
    CThreadEvent m_Event;
    void* m_pOutput;
    void* m_pStream;
    bool m_bInitialized;
    float m_flVolume;
    uint32_t m_arrPcm[0x1000];
    int32_t m_nWritePos;
    int32_t m_nSampleRate;
};
static_assert(sizeof(CVideoPlayerAudioRenderer) == 0x4040, "audio renderer size");

// src: RTTI and client.dll:0xbb2630, 0xbb1050. Last two fields inferred.
class CVideoPlayerEventDispatcher {
public:
    virtual ~CVideoPlayerEventDispatcher();
    IVideoPlayer* m_pVideoPlayer;
    CUtlVector<CPanelPtr<IUIPanel>> m_vecListenerPanels;
    CUtlVector<void*> m_PendingListeners;
    void* m_pEvent;
};
static_assert(offsetof(CVideoPlayerEventDispatcher, m_vecListenerPanels) == 0x10, "panel listeners");

// src: guess - URL and alternatives in client.dll:0xbb2ad0, 0xbb2b20, 0xbb2bf0.
class CMediaSource {
public:
    explicit CMediaSource(const char* url);
    ~CMediaSource();
    int ClassifyMediaExtension() const;
    int m_nSourceType;
    CUtlString m_Path;
    CUtlVector<CUtlString> m_Alternatives;
};
static_assert(offsetof(CMediaSource, m_Path) == 8, "media path");
static_assert(offsetof(CMediaSource, m_Alternatives) == 0x10, "media alternatives");
static_assert(sizeof(CMediaSource) == 0x28, "media source size");
} // namespace panorama
