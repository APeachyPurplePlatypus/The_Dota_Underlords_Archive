// src: RTTI (.?AVCPanoramaVideoPlayer@panorama@@; client.dll:0xbb27b0, 174 B);
//      imp:tier0.dll!?Set@CThreadEvent@@QEAA_NXZ, imp:tier0.dll!?Reset@CThreadEvent@@QEAA_NXZ;
//      uses canonical source2/panorama/iuiengine.h and source2/tier0_threadtools.h.
// guess: method, member, and helper interface names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuiengine.h"
#include "source2/tier0_threadtools.h"

namespace panorama {

class IUISoundSystem {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void ReleaseResource(void* pResource) = 0; // slot 9 (+0x48)
    virtual void Slot10() = 0;
    virtual void LockOrFlush() = 0;                    // slot 11 (+0x58)
};

class IVideoStreamSource {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Stop() = 0; // slot 4 (+0x20)
};

class IVideoResourceOwner {
public:
    virtual void Slot0() = 0;
    virtual void ReleaseResource(void* pResource) = 0; // slot 1 (+0x08)
};

class CPanoramaVideoPlayer {
public:
    bool ShutdownMedia(); // src: client.dll:0xbb27b0 (174 B)

    uint64_t m_pUnk00;              // +0x00
    uint64_t m_pUnk08;              // +0x08
    uint64_t m_pUnk10;              // +0x10
    IVideoStreamSource* m_pStream;  // +0x18
    uint64_t m_pUnk20;              // +0x20
    uint64_t m_pUnk28;              // +0x28
    uint64_t m_pUnk30;              // +0x30
    uint64_t m_pUnk38;              // +0x38
    CInterlockedIntT<int> m_bBusy;  // +0x40
    uint32_t m_nUnk44;              // +0x44
    CThreadEvent m_Event;           // +0x48
    IVideoResourceOwner* m_pOwner;  // +0x58
    void* m_pResource;              // +0x60
};
static_assert(offsetof(CPanoramaVideoPlayer, m_pStream) == 0x18, "m_pStream");
static_assert(offsetof(CPanoramaVideoPlayer, m_bBusy) == 0x40, "m_bBusy");
static_assert(offsetof(CPanoramaVideoPlayer, m_Event) == 0x48, "m_Event");
static_assert(offsetof(CPanoramaVideoPlayer, m_pOwner) == 0x58, "m_pOwner");
static_assert(offsetof(CPanoramaVideoPlayer, m_pResource) == 0x60, "m_pResource");

bool CPanoramaVideoPlayer::ShutdownMedia() {
    m_bBusy = 1;
    m_Event.Set();

    if (m_pStream) {
        m_pStream->Stop();
    }

    if (m_pResource) {
        g_pUIEngine->UISoundSystem()->LockOrFlush();
        if (m_pOwner) {
            m_pOwner->ReleaseResource(m_pResource);
        } else {
            g_pUIEngine->UISoundSystem()->ReleaseResource(m_pResource);
        }
        m_pResource = nullptr;
    }

    m_bBusy = 0;
    return m_Event.Reset();
}

} // namespace panorama
