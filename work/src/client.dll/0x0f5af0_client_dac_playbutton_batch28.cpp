// src: client.dll batch 28 (gem-w4 r16) - CDAC_PlayButton::OnLaunchTraining (0x0f5af0)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include <string.h>
#include "source2/panorama_event_parse.h"
#include "source2/tier0/dbg.h"

class DACEvent_10a8f34 {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8f34
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint32_t nValue) {
        return new panorama::CUIEvent1<uint32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nValue);
    }
};

namespace google {
namespace protobuf {

class Closure {
public:
    virtual ~Closure(); // src: client.dll:0x996ec0
    virtual void Run() = 0;
};

namespace internal {

// src: RTTI .?AVFunctionClosure0@internal@protobuf@google@@ (client.dll:0xc94ce8)
class FunctionClosure0 : public Closure {
public:
    void (*m_pfnFunction)();
    bool m_bSelfDeleting;

    FunctionClosure0(void (*pfn)(), bool bSelfDeleting)
        : m_pfnFunction(pfn), m_bSelfDeleting(bSelfDeleting) {}
    virtual void Run() override {
        void (*pfn)() = m_pfnFunction;
        if (m_bSelfDeleting) {
            delete this;
        }
        pfn();
    }
};

} // namespace internal
} // namespace protobuf
} // namespace google

extern void GoogleOnceInitImpl_9bea60(int64_t* pOnceState, google::protobuf::Closure* pClosure); // src: client.dll:0x9bea60

inline void GoogleOnceInit_0f5af0(int64_t* pOnceState, void (*pfnInit)()) {
    if (*const_cast<const volatile int64_t*>(pOnceState) != 2) { // volatile: protobuf atomicops_internals_x86_msvc.h Acquire_Load
        google::protobuf::internal::FunctionClosure0 closure(pfnInit, false);
        GoogleOnceInitImpl_9bea60(pOnceState, &closure);
    }
}

extern int64_t g_MsgOnce_118ac00;     // src: client.dll:0x118ac00
extern void InitMsgDefaults_42fe50(); // src: client.dll:0x42fe50
extern void* g_pMsgVtbl_dd6fd0;       // src: client.dll:0xdd6fd0

struct InternalMetadata_0f5af0 {
    uintptr_t m_Ptr;
    void Clear() { m_Ptr = 0; }
};

// src: RTTI .?AVCMsgGameModeSettings@@ (client.dll:0xdd6fd0)
class CMsgGameModeSettings {
public:
    void* m_pVtbl;
    InternalMetadata_0f5af0 m_InternalMetadata; // +0x08
    uint32_t m_HasBits[1];                      // +0x10
    int32_t m_nDifficulty;                      // +0x14
    void* m_pSubMsg;                            // +0x18
    int32_t m_nMode;                            // +0x20
    int32_t m_nCachedSize;                      // +0x24

    CMsgGameModeSettings() {
        m_pVtbl = &g_pMsgVtbl_dd6fd0;
        m_InternalMetadata.m_Ptr = 0;
        memset(m_HasBits, 0, sizeof(m_HasBits));
        GoogleOnceInit_0f5af0(&g_MsgOnce_118ac00, &InitMsgDefaults_42fe50);
        m_nDifficulty = 0;
        m_nMode = 0;
    }

    ~CMsgGameModeSettings(); // src: client.dll:0x43e6f0
};

extern void* g_pMain_1131b80; // src: client.dll:0x1131b80
extern void StartMatch_17f140(void* pMain, int32_t nArg1, int32_t nArg2, const CMsgGameModeSettings* pMsg); // src: client.dll:0x17f140

class CDAC_PlayButton {
public:
    uint8_t m_Lead[0x30];
    int32_t m_eState; // +0x30

    bool OnLaunchTraining();
};

// src: str "CDAC_PlayButton::OnLaunchTraining" (client.dll:0x0f5af0, 374 B)
bool CDAC_PlayButton::OnLaunchTraining() {
    if (m_eState == 5) {
        void* pMain = g_pMain_1131b80;
        if (!pMain) {
            AssertAt(pMain, "dac_ui_playbutton.cpp", 0);
            return true;
        }
        CMsgGameModeSettings msg;
        StartMatch_17f140(pMain, -2, 5, &msg);
    } else if (m_eState == 7) {
        panorama::UIEngine()->DispatchEvent(DACEvent_10a8f34::MakeEvent(nullptr, 0));
    }
    return true;
}
