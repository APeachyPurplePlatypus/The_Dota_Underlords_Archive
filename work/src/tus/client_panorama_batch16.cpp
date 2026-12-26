// Reconstructed Source 2 panorama batch 16 (gem-w1, r10)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"

extern "C" __declspec(dllimport) int V_iswspace(int c); // src: tier0.dll!V_iswspace

class CThreadEvent {
public:
    void* m_pHandle; // +0x00
    __declspec(dllimport) bool Set();
};

namespace panorama {

// =============================================================================
// 1. CDebugPanelStyle factory/ctor (client.dll:0xb95670, 252 B) [MATCHED]
// =============================================================================
extern CPanoramaSymbol g_SymPanelSelected; // src: client.dll:0x104ba00
extern CPanoramaSymbol g_SymStyleChanged;  // src: client.dll:0x104c150

class CDebugPanelStyleBase : public CPanel2D {
public:
    CDebugPanelStyleBase(CPanel2D* pParent, const char* pchID); // src: client.dll:0xaf5d30
    virtual ~CDebugPanelStyleBase();                            // src: client.dll:0xaf5df0
};

// src: RTTI (.?AVCDebugPanelStyle@panorama@@, vtable client.dll:0xcd6f90)
class CDebugPanelStyle : public CDebugPanelStyleBase {
public:
    CDebugPanelStyle(const char* pchID, IUIPanel* pParent)
        : CDebugPanelStyleBase(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchID) {
        if (g_pUIEngine) {
            g_pUIEngine->RegisterForUnhandledEvent(
                g_SymPanelSelected,
                UtlMakeDelegate(this, &CDebugPanelStyle::OnPanelSelected));
        }
        if (g_pUIEngine) {
            g_pUIEngine->RegisterForUnhandledEvent(
                g_SymStyleChanged,
                UtlMakeDelegate(this, &CDebugPanelStyle::OnStyleChanged));
        }
    }

    void OnPanelSelected(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xb98110
    void OnStyleChanged(const CPanelPtr<IUIPanel>& pPanel);  // src: client.dll:0xb98010

    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    CPanelPtr<IUIPanel> m_TargetPanel; // +0x20
};
static_assert(sizeof(CDebugPanelStyle) == 0x28, "CDebugPanelStyle size");

// src: RTTI (.?AVCDebugPanelStyle@panorama@@)
CDebugPanelStyle* CreateDebugPanelStyle(const char* pchID, IUIPanel* pParent) {
    return new CDebugPanelStyle(pchID, pParent);
}

// =============================================================================
// 2. CMouseScrollRegion::BeginScrollHold (client.dll:0xbad110, 76 B)
// =============================================================================
class CScrollHoldTimer {
public:
    bool IsActive();                // src: client.dll:0xb63af0
    void Start(float flTargetRate); // src: client.dll:0xb63b30
    void Cancel();                  // src: client.dll:0xb63aa0
};

// src: RTTI (.?AVCMouseScrollRegion@panorama@@)
class CMouseScrollRegion : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x20]; // +0x20..+0x40 // RULE-EXCEPTION: filler-member, opaque CMouseScrollRegion prefix before +0x40
    CScrollHoldTimer m_Timer;   // +0x40
    uint8_t m_OpaqueMid[0x1f];  // +0x41..+0x60 // RULE-EXCEPTION: filler-member, opaque CMouseScrollRegion timer state before +0x60
    double m_flStartTime;       // +0x60
    int32_t m_nScrollState;     // +0x68

    // src: guess - starts scroll hold timer if not already active (client.dll:0xbad110)
    bool BeginScrollHold();
};
static_assert(offsetof(CMouseScrollRegion, m_Timer) == 0x40, "CMouseScrollRegion::m_Timer");
static_assert(offsetof(CMouseScrollRegion, m_flStartTime) == 0x60, "CMouseScrollRegion::m_flStartTime");
static_assert(offsetof(CMouseScrollRegion, m_nScrollState) == 0x68, "CMouseScrollRegion::m_nScrollState");

bool CMouseScrollRegion::BeginScrollHold() {
    if (!m_Timer.IsActive()) {
        m_nScrollState = 0;
        m_flStartTime = g_pUIEngine->GetCurrentFrameTime();
        m_Timer.Start(0.0f);
    }
    return true;
}

// =============================================================================
// 3-4. CVideoPlayerAudioRenderer stream stop/start callbacks
//      (client.dll:0xbb2490, 135 B; client.dll:0xbb2520, 206 B)
// =============================================================================
class IUIAudioStream {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void SetVolume(float flVolume) = 0; // slot 2 (+0x10)
};

class IUIAudioOutput {
public:
    virtual IUIAudioStream* CreateStream(int32_t nSampleRate, int32_t nChannels, int32_t nBitsPerSample) = 0; // slot 0 (+0x00)
    virtual void DestroyStream(IUIAudioStream* pStream) = 0;                                                   // slot 1 (+0x08)
};

class IUISoundSystemExt {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual IUIAudioStream* CreateStream(int32_t nSampleRate, int32_t nChannels, int32_t nBitsPerSample) = 0; // slot 8 (+0x40)
    virtual void DestroyStream(IUIAudioStream* pStream) = 0;                                                   // slot 9 (+0x48)
    virtual void LockMixer() = 0;                                                                              // slot 10 (+0x50)
    virtual void UnlockMixer() = 0;                                                                            // slot 11 (+0x58)
};

class CVideoAudioOutput {
public:
    uint8_t m_OpaqueHead[0x10];   // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque prefix before CThreadEvent (+0x10)
    CThreadEvent m_ReadyEvt;      // +0x10
    uint8_t m_OpaqueMid1[0x08];   // +0x18..+0x20 // RULE-EXCEPTION: filler-member, opaque state before m_pOutput (+0x20)
    IUIAudioOutput* m_pOutput;    // +0x20
    IUIAudioStream* m_pStream;    // +0x28
    uint32_t m_nUnk30;            // +0x30
    float m_flVolume;             // +0x34
    uint8_t m_OpaqueMid2[0x4000]; // +0x38..+0x4038 // RULE-EXCEPTION: filler-member, embedded audio ring buffer before +0x4038
    int32_t m_nChannels;          // +0x4038
    int32_t m_nSampleRate;        // +0x403c

    // src: guess - stops and destroys the active audio stream if target matches this (client.dll:0xbb2490)
    bool OnStopAudioStream(CVideoAudioOutput* pTarget);

    // src: guess - creates the audio stream, sets volume, and signals ready event (client.dll:0xbb2520)
    bool OnStartAudioStream(CVideoAudioOutput* pTarget, int32_t nSampleRate, int32_t nChannels);
};
static_assert(offsetof(CVideoAudioOutput, m_ReadyEvt) == 0x10, "m_ReadyEvt");
static_assert(offsetof(CVideoAudioOutput, m_pOutput) == 0x20, "m_pOutput");
static_assert(offsetof(CVideoAudioOutput, m_pStream) == 0x28, "m_pStream");
static_assert(offsetof(CVideoAudioOutput, m_flVolume) == 0x34, "m_flVolume");
static_assert(offsetof(CVideoAudioOutput, m_nChannels) == 0x4038, "m_nChannels");
static_assert(offsetof(CVideoAudioOutput, m_nSampleRate) == 0x403c, "m_nSampleRate");

bool CVideoAudioOutput::OnStopAudioStream(CVideoAudioOutput* pTarget) {
    if (pTarget != this) {
        return false;
    }
    if (m_pStream) {
        IUISoundSystemExt* pSound = reinterpret_cast<IUISoundSystemExt*>(g_pUIEngine->UISoundSystem());
        pSound->UnlockMixer();
        if (m_pOutput) {
            m_pOutput->DestroyStream(m_pStream);
        } else {
            IUISoundSystemExt* pSound2 = reinterpret_cast<IUISoundSystemExt*>(g_pUIEngine->UISoundSystem());
            pSound2->DestroyStream(m_pStream);
        }
        m_pStream = nullptr;
    }
    return true;
}

bool CVideoAudioOutput::OnStartAudioStream(CVideoAudioOutput* pTarget, int32_t nSampleRate, int32_t nChannels) {
    if (pTarget != this) {
        return false;
    }
    if (!m_pStream) {
        IUISoundSystemExt* pSound = reinterpret_cast<IUISoundSystemExt*>(g_pUIEngine->UISoundSystem());
        pSound->LockMixer();
        if (m_pOutput) {
            m_pStream = m_pOutput->CreateStream(nSampleRate, nChannels, 16);
        } else {
            IUISoundSystemExt* pSound2 = reinterpret_cast<IUISoundSystemExt*>(g_pUIEngine->UISoundSystem());
            m_pStream = pSound2->CreateStream(nSampleRate, nChannels, 16);
        }
        if (m_pStream) {
            m_pStream->SetVolume(m_flVolume);
        }
        m_nChannels = nChannels;
        m_nSampleRate = nSampleRate;
    }
    m_ReadyEvt.Set();
    return true;
}

// =============================================================================
// 5. CPanelPtr<IUIPanel> list FindAndFastRemove (client.dll:0xbb2870, 149 B)
// =============================================================================
class CPanelHandleList {
public:
    uint8_t m_OpaqueHead[0x10];       // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque prefix before vector (+0x10)
    int32_t m_nCount;                 // +0x10
    uint32_t m_nPad14;                // +0x14
    CPanelPtr<IUIPanel>* m_pElements; // +0x18

    // src: guess - finds handle for pPanel and fast-removes it from list (client.dll:0xbb2870)
    void RemovePanel(const IUIPanel* pPanel);
};
static_assert(offsetof(CPanelHandleList, m_nCount) == 0x10, "m_nCount");
static_assert(offsetof(CPanelHandleList, m_pElements) == 0x18, "m_pElements");

void CPanelHandleList::RemovePanel(const IUIPanel* pPanel) {
    CPanelPtr<IUIPanel> hTarget;
    hTarget = pPanel;
    int32_t iFound = -1;
    for (int32_t i = 0; i < m_nCount; ++i) {
        if (m_pElements[i].m_Handle == hTarget.m_Handle) {
            iFound = i;
            break;
        }
    }
    if (iFound != -1) {
        if (iFound != m_nCount - 1) {
            m_pElements[iFound].m_Handle = m_pElements[m_nCount - 1].m_Handle;
        }
        --m_nCount;
    }
}

// =============================================================================
// 6. EndsWithSentencePunctuation (client.dll:0xbba340, 194 B)
// =============================================================================
class IWideTextSource {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0;
    virtual int32_t GetLength() = 0;          // slot 5 (+0x28)
    virtual void v06() = 0; virtual void v07() = 0;
    virtual const wchar_t* GetBuffer() = 0;   // slot 8 (+0x40)
};

class CSentenceTextPanel : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x148]; // +0x20..+0x168 // RULE-EXCEPTION: filler-member, opaque prefix before +0x168
    IWideTextSource* m_pText;    // +0x168

    // src: guess - returns true if text ends with '.', '!', or '?' (skipping trailing whitespace) (client.dll:0xbba340)
    bool EndsWithSentencePunctuation();
};
static_assert(offsetof(CSentenceTextPanel, m_pText) == 0x168, "m_pText");

bool CSentenceTextPanel::EndsWithSentencePunctuation() {
    const uint32_t* pText = reinterpret_cast<const uint32_t*>(m_pText->GetBuffer());
    if (!pText) {
        return false;
    }
    int32_t nLen = m_pText->GetLength();
    if (nLen == 0) {
        return true;
    }
    --nLen;
    if (!V_iswspace(pText[nLen])) {
        return false;
    }
    while (--nLen > 0) {
        uint32_t ch = pText[nLen];
        if (!V_iswspace(ch)) {
            return ch == '!' || ch == '.' || ch == '?';
        }
    }
    return true;
}

// =============================================================================
// 9-10. CRevealTextPanel::StopIfActive & SetState
//       (client.dll:0xbba410, 120 B; client.dll:0xbbea20, 115 B)
// =============================================================================
class CRevealTextPanel : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0xd8]; // +0x20..+0xf8 // RULE-EXCEPTION: filler-member, opaque prefix before +0xf8
    double m_flStateTime;       // +0xf8
    double m_flEndTime;         // +0x100
    int32_t m_nState;           // +0x108
    int32_t m_nSubState;        // +0x10c
    CScrollHoldTimer m_Timer;   // +0x110

    // src: guess - resets active reveal state to 0 and cancels timer (client.dll:0xbba410)
    void ResetIfActive();

    // src: guess - sets reveal state and starts/cancels timer (client.dll:0xbbea20)
    void SetState(int32_t nState);
};
static_assert(offsetof(CRevealTextPanel, m_flStateTime) == 0xf8, "m_flStateTime");
static_assert(offsetof(CRevealTextPanel, m_flEndTime) == 0x100, "m_flEndTime");
static_assert(offsetof(CRevealTextPanel, m_nState) == 0x108, "m_nState");
static_assert(offsetof(CRevealTextPanel, m_nSubState) == 0x10c, "m_nSubState");
static_assert(offsetof(CRevealTextPanel, m_Timer) == 0x110, "m_Timer");

void CRevealTextPanel::ResetIfActive() {
    if (m_nState == 0) {
        return;
    }
    m_nState = 0;
    double flNow = g_pUIEngine->GetCurrentFrameTime();
    m_flStateTime = flNow;
    m_flEndTime = flNow + static_cast<double>(0.35f);
    m_nSubState = 0;
    if (m_nState != 0) {
        m_Timer.Start(0.0f);
    } else {
        m_Timer.Cancel();
    }
}

void CRevealTextPanel::SetState(int32_t nState) {
    if (nState == m_nState) {
        return;
    }
    m_nState = nState;
    double flNow = g_pUIEngine->GetCurrentFrameTime();
    m_flStateTime = flNow;
    m_flEndTime = flNow + static_cast<double>(0.35f);
    m_nSubState = 0;
    if (m_nState != 0) {
        m_Timer.Start(0.0f);
    } else {
        m_Timer.Cancel();
    }
}

// =============================================================================
// 11-12. CDualLabelPanel::ClearAll & ClearLabels
//        (client.dll:0xbba490, 95 B; client.dll:0xbba4f0, 83 B)
// =============================================================================
class CUtlStringClearable {
public:
    char* m_pString;
    void Clear(); // src: client.dll:0xbf6cc0
};

class CDualLabelPanel : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x120];  // +0x20..+0x140 // RULE-EXCEPTION: filler-member, opaque prefix before +0x140
    CUtlStringClearable m_Text;   // +0x140
    CLabel* m_pLabelA;            // +0x148
    CLabel* m_pLabelB;            // +0x150

    // src: guess - clears stored text string and both child labels (client.dll:0xbba490)
    void ClearAll();

    // src: guess - clears text on both child labels (client.dll:0xbba4f0)
    void ClearLabels();
};
static_assert(offsetof(CDualLabelPanel, m_Text) == 0x140, "m_Text");
static_assert(offsetof(CDualLabelPanel, m_pLabelA) == 0x148, "m_pLabelA");
static_assert(offsetof(CDualLabelPanel, m_pLabelB) == 0x150, "m_pLabelB");

void CDualLabelPanel::ClearAll() {
    m_Text.Clear();
    if (m_pLabelA) {
        m_pLabelA->SetText("", 0);
    }
    if (m_pLabelB) {
        m_pLabelB->SetText("", 0);
    }
}

void CDualLabelPanel::ClearLabels() {
    if (m_pLabelA) {
        m_pLabelA->SetText("", 0);
    }
    if (m_pLabelB) {
        m_pLabelB->SetText("", 0);
    }
}

} // namespace panorama
