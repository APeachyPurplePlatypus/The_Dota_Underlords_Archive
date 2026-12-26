// src: RTTI (.?AVCVideoPlayerEventDispatcher@panorama@@ in client.dll)
// Reconstructed panorama::CVideoPlayerEventDispatcher::~CVideoPlayerEventDispatcher (client.dll:0xbb1560, 270 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <stdint.h>

extern "C" {
struct IMemAlloc_t {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Free(void* pMem); // slot 5 (+0x28)
};
__declspec(dllimport) extern IMemAlloc_t* g_pMemAlloc;
}

namespace panorama {

struct EventType_t {
    uint16_t m_unType;
};

struct EventDelegate_t {
    void* m_pObj;
    void* m_pFunc;
};

class IUIEngineDispatcher {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45();
    virtual void UnregisterEventHandler(const EventType_t& type, const EventDelegate_t& del); // slot 46 (+0x170)
};

extern IUIEngineDispatcher* g_pUIEngine; // src: client.dll:0x1121670
extern EventType_t g_Event_VideoEvent;   // src: client.dll:0x104dcc0

struct VideoUtlMemory {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~VideoUtlMemory() { Purge(); }
};

struct VideoUtlVector {
    int32_t m_Size;
    VideoUtlMemory m_Memory;

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~VideoUtlVector() { Purge(); }
};

class CVideoPlayerEventDispatcher {
public:
    virtual ~CVideoPlayerEventDispatcher();
    bool OnVideoEvent(void* pEvent); // src: guess - client.dll:0xbb29f0

    void* m_pField08;            // +0x08
    VideoUtlVector m_vecEventsA; // +0x10
    VideoUtlVector m_vecEventsB; // +0x28
};

// client.dll:0xbb1560 (270 B)
CVideoPlayerEventDispatcher::~CVideoPlayerEventDispatcher() {
    if (g_pUIEngine) {
        EventDelegate_t del;
        del.m_pObj = this;
        bool (CVideoPlayerEventDispatcher::*pfn)(void*) = &CVideoPlayerEventDispatcher::OnVideoEvent;
        del.m_pFunc = *reinterpret_cast<void**>(&pfn);
        EventType_t type = g_Event_VideoEvent;
        g_pUIEngine->UnregisterEventHandler(type, del);
    }
}

} // namespace panorama
