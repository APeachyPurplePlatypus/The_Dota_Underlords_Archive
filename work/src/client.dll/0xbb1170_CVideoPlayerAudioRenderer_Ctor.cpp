// src: RTTI (.?AVCVideoPlayerAudioRenderer@panorama@@ in client.dll)
// Reconstructed panorama::CVideoPlayerAudioRenderer::CVideoPlayerAudioRenderer (client.dll:0xbb1170, 235 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <stdint.h>

class __declspec(dllimport) CThreadEvent {
public:
    CThreadEvent(bool bManualReset = false);
    void* m_hSyncObject;
    bool m_bManualReset;
    uint8_t m_bInited;
};

namespace panorama {

struct AudioEventType_t {
    uint16_t m_unType;
};

struct AudioEventDelegate_t {
    void* m_pObj;
    void* m_pFunc;
};

class IAudioSettings {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual float GetVolume(bool bMuted); // slot 5 (+0x28)
};

class IUIEngineAudio {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual IAudioSettings* GetAudioSettings(); // slot 21 (+0xa8)
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44();
    virtual void RegisterEventHandler(const AudioEventType_t& type, const AudioEventDelegate_t& del); // slot 45 (+0x168)
};

extern IUIEngineAudio* g_pUIEngine;      // src: client.dll:0x1121670
extern AudioEventType_t g_Event_AudioA;  // src: client.dll:0x104dcb8
extern AudioEventType_t g_Event_AudioB;  // src: client.dll:0x104dcbc

class CVideoPlayerAudioRenderer {
public:
    CVideoPlayerAudioRenderer();
    virtual ~CVideoPlayerAudioRenderer();
    bool OnAudioEventA(void* pEvent); // src: guess - client.dll:0xbb2520
    bool OnAudioEventB(void* pEvent); // src: guess - client.dll:0xbb2490

    int32_t m_nField08;            // +0x08
    CThreadEvent m_Event;          // +0x10
    void* m_pField20;              // +0x20
    void* m_pField28;              // +0x28
    bool m_bInitialized;           // +0x30
    float m_flVolume;              // +0x34
    uint32_t m_arrPcm[0x1000];     // +0x38 (0x4000 B ring buffer)
    int32_t m_nWritePos;           // +0x4038
    int32_t m_nSampleRate;         // +0x403c
};

// client.dll:0xbb1170 (235 B)
CVideoPlayerAudioRenderer::CVideoPlayerAudioRenderer()
    : m_nField08(0),
      m_Event(false),
      m_bInitialized(false),
      m_nWritePos(0),
      m_nSampleRate(44100) {
    m_flVolume = g_pUIEngine->GetAudioSettings()->GetVolume(true);
    m_pField28 = nullptr;
    m_pField20 = nullptr;
    if (g_pUIEngine) {
        AudioEventDelegate_t delA;
        delA.m_pObj = this;
        bool (CVideoPlayerAudioRenderer::*pfnA)(void*) = &CVideoPlayerAudioRenderer::OnAudioEventA;
        delA.m_pFunc = *reinterpret_cast<void**>(&pfnA);
        AudioEventType_t type = g_Event_AudioA;
        g_pUIEngine->RegisterEventHandler(type, delA);
        if (g_pUIEngine) {
            AudioEventDelegate_t delB;
            delB.m_pObj = this;
            bool (CVideoPlayerAudioRenderer::*pfnB)(void*) = &CVideoPlayerAudioRenderer::OnAudioEventB;
            delB.m_pFunc = *reinterpret_cast<void**>(&pfnB);
            type = g_Event_AudioB;
            g_pUIEngine->RegisterEventHandler(type, delB);
        }
    }
}

} // namespace panorama
