// src: client.dll batch 35 (gem-w4 r21) - panorama::CVideoPlayerAudioRenderer::InitStream (0xbb2390, 186 B)
// Canonical panorama recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panelptr.h"

struct CUIEventType {
    uint16_t m_nValue;
};

class __declspec(dllimport) CThreadSyncObject {
public:
    bool Wait(uint32_t dwTimeout);
};

extern CUIEventType g_EventType_104dcb8; // src: client.dll:0x104dcb8

namespace panorama {

class IUIEvent {
public:
    virtual ~IUIEvent() {}
    virtual const CPanelPtr<IUIPanel>& GetTargetPanelPtr() const = 0;
    virtual void GetEventDetails() = 0;
    virtual CUIEventType GetEventType() const = 0;
    virtual bool CanBubble() const = 0;
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const = 0;
    virtual IUIEvent* Clone() const = 0;
};

class CUIEventBase : public IUIEvent {
public:
    CUIEventType m_EventType;          // +0x08
    CPanelPtr<IUIPanel> m_TargetPanel; // +0x0c

    CUIEventBase(CUIEventType eventType, const IUIPanel* pTarget) {
        m_EventType = eventType;
        m_TargetPanel = pTarget;
    }

    virtual ~CUIEventBase() override {}
    virtual const CPanelPtr<IUIPanel>& GetTargetPanelPtr() const override { return m_TargetPanel; }
    virtual void GetEventDetails() override {}
    virtual CUIEventType GetEventType() const override { return m_EventType; }
    virtual bool CanBubble() const override { return false; }
};

template <typename T0, typename T1, typename T2>
class CUIEvent3 : public CUIEventBase {
public:
    T0 m_Arg0;
    T1 m_Arg1;
    T2 m_Arg2;

    CUIEvent3(CUIEventType eventType, T0 a0, T1 a1, T2 a2)
        : CUIEventBase(eventType, nullptr), m_Arg0(a0), m_Arg1(a1), m_Arg2(a2) {}

    virtual ~CUIEvent3() override {}
    virtual IUIEvent* Clone() const override {
        return new CUIEvent3<T0, T1, T2>(GetEventType(), m_Arg0, m_Arg1, m_Arg2);
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2)> fn(del);
        return fn(m_Arg0, m_Arg1, m_Arg2);
    }
};

// src: RTTI .?AVCVideoPlayerAudioRenderer@panorama@@
class CVideoPlayerAudioRenderer {
public:
    virtual ~CVideoPlayerAudioRenderer() = 0; // +0x00
    volatile int32_t m_nState; // volatile: cross-thread state flag checked before CThreadSyncObject::Wait
    uint32_t m_nReservedFlags;                // +0x0c
    CThreadSyncObject m_Event;                // +0x10
    uint64_t m_nEventParam0;                  // +0x18
    uint64_t m_nEventParam1;                  // +0x20
    void* m_pAudioStream;                     // +0x28

    // src: guess - dispatches audio init event to UI thread and waits for stream creation (client.dll:0xbb2390)
    bool InitStream(int nSampleRate, int nChannels);
};

bool CVideoPlayerAudioRenderer::InitStream(int nSampleRate, int nChannels) {
    if (m_nState != 0) {
        return false;
    }
    IUIEngine* pEngine = g_pUIEngine;
    pEngine->DispatchEventAsync(
        0.0f, new CUIEvent3<CVideoPlayerAudioRenderer*, int, int>(g_EventType_104dcb8, this, nSampleRate, nChannels));
    m_Event.Wait(0xFFFFFFFFu);
    return m_pAudioStream != nullptr;
}

} // namespace panorama
