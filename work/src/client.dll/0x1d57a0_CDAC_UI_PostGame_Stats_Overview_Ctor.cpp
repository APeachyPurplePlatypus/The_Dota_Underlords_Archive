// src: RTTI (.?AVCDAC_UI_PostGame_Stats_Overview@@, .?AVCMsgIndividualPostMatchStats@@, .?AVFunctionClosure0@internal@protobuf@google@@) + str "file://{resources}/layout/dac_ui_postgame_stats_overview.xml", "HeroesContainer", "SynergiesContainer", "ItemsContainer", "TalentsContainer"
// client.dll:0x1d57a0 (494 B) - CDAC_UI_PostGame_Stats_Overview::CDAC_UI_PostGame_Stats_Overview
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include <string.h>
#include "include/p5_dac_ui_panels.h"

struct IUIPanelLayoutFindView {
    panorama::IUIPanel* FindChildInLayoutFile(const char* pszID) {
        using Fn = panorama::IUIPanel* (*)(IUIPanelLayoutFindView*, const char*);
        return (*reinterpret_cast<Fn**>(this))[48](this, pszID); // slot 48 (+0x180)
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

inline void GoogleOnceInit_1d57a0(int64_t* pOnceState, void (*pfnInit)()) {
    if (*const_cast<const volatile int64_t*>(pOnceState) != 2) { // volatile: protobuf Acquire_Load
        google::protobuf::internal::FunctionClosure0 closure(pfnInit, false);
        GoogleOnceInitImpl_9bea60(pOnceState, &closure);
    }
}

extern int64_t g_MsgOnce_118a3e8;       // src: client.dll:0x118a3e8
extern void InitMsgDefaults_36a180();   // src: client.dll:0x36a180

// src: RTTI .?AVCMsgIndividualPostMatchStats@@ (client.dll:0x1135020 / vtable 0xdc1018, dac_gamemessages.pb.cc, sizeof 0x80)
class CMsgIndividualPostMatchStats {
public:
    static CMsgIndividualPostMatchStats s_DefaultInstance; // src: client.dll:0x1135020

    virtual ~CMsgIndividualPostMatchStats();

    uintptr_t m_InternalMetadata; // +0x08
    uint32_t m_HasBits[1];        // +0x10
    int32_t m_nCachedSize;        // +0x14
    void* m_pField18;             // +0x18
    void* m_pField20;             // +0x20
    void* m_pField28;             // +0x28
    void* m_pField30;             // +0x30
    void* m_pField38;             // +0x38
    void* m_pField40;             // +0x40
    uint32_t m_aScalarFields[13]; // +0x48..+0x7c

    CMsgIndividualPostMatchStats()
        : m_InternalMetadata(0)
    {
        memset(m_HasBits, 0, sizeof(m_HasBits));
        m_pField18 = nullptr;
        m_pField20 = nullptr;
        m_pField28 = nullptr;
        m_pField30 = nullptr;
        m_pField38 = nullptr;
        m_pField40 = nullptr;
        if (this != &s_DefaultInstance) {
            GoogleOnceInit_1d57a0(&g_MsgOnce_118a3e8, &InitMsgDefaults_36a180);
        }
        m_nCachedSize = 0;
        memset(m_aScalarFields, 0, sizeof(m_aScalarFields));
    }
};
static_assert(sizeof(CMsgIndividualPostMatchStats) == 0x80, "CMsgIndividualPostMatchStats size");

extern panorama::CPanoramaSymbol g_SymPostgameOverviewEvt; // src: client.dll:0x10aecac

class CDAC_UI_PostGame_Stats_Overview : public panorama::CPanel2D {
public:
    CDAC_UI_PostGame_Stats_Overview(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_PostGame_Stats_Overview() override {}

    bool OnOverviewEvent(); // src: client.dll:0x1d6bd0

    panorama::CPanel2D* m_pHeroesContainer;    // +0x20 "HeroesContainer"
    panorama::CPanel2D* m_pSynergiesContainer; // +0x28 "SynergiesContainer"
    panorama::CPanel2D* m_pItemsContainer;     // +0x30 "ItemsContainer"
    panorama::CPanel2D* m_pTalentsContainer;   // +0x38 "TalentsContainer"
    CMsgIndividualPostMatchStats m_StatsMsg;   // +0x40..+0xc0
};
static_assert(sizeof(CDAC_UI_PostGame_Stats_Overview) == 0xc0, "CDAC_UI_PostGame_Stats_Overview size");

CDAC_UI_PostGame_Stats_Overview::CDAC_UI_PostGame_Stats_Overview(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_pHeroesContainer(nullptr)
    , m_pSynergiesContainer(nullptr)
    , m_pItemsContainer(nullptr)
    , m_pTalentsContainer(nullptr)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_postgame_stats_overview.xml", false, false);
    RegisterForUnhandledEvent(g_SymPostgameOverviewEvt, this, &CDAC_UI_PostGame_Stats_Overview::OnOverviewEvent);

    IUIPanelLayoutFindView* pFind = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel);
    panorama::IUIPanel* pHeroes = pFind->FindChildInLayoutFile("HeroesContainer");
    m_pHeroesContainer = pHeroes ? static_cast<panorama::CPanel2D*>(pHeroes->ClientPtr()) : nullptr;

    panorama::IUIPanel* pSynergies = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("SynergiesContainer");
    m_pSynergiesContainer = pSynergies ? static_cast<panorama::CPanel2D*>(pSynergies->ClientPtr()) : nullptr;

    panorama::IUIPanel* pItems = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("ItemsContainer");
    m_pItemsContainer = pItems ? static_cast<panorama::CPanel2D*>(pItems->ClientPtr()) : nullptr;

    panorama::IUIPanel* pTalents = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("TalentsContainer");
    m_pTalentsContainer = pTalents ? static_cast<panorama::CPanel2D*>(pTalents->ClientPtr()) : nullptr;
}
