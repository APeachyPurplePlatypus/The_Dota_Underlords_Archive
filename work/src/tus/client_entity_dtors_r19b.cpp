// src: RTTI (.?AVCEnvCubemapFogSystem@@, .?AVCTempEnts@@, .?AVITempEnts@@,
//            .?AVCClientThinkList@@,
//            .?AVIGameSystem@@, .?AVCVideoPlayerEventDispatcher@panorama@@)
//      in client.dll (build 552)
// Wave 2: clean single-chunk client.dll destructors (CUtlVector + CUtlLinkedList + Panorama).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/tier1/utllinkedlist.h"

// ---- Shared minimal bases (same layouts as client_entity_dtors_r19.cpp) ----
class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_nReserved08; // +0x08
};

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2R19b {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void RemoveListener(IGameEventListener2* pListener) = 0; // slot 5 (+0x28)
};

extern IGameEventManager2R19b* g_pGameEventManager2; // src: client.dll:0x118d6a0

class CGameEventListener : public IGameEventListener2 {
public:
    bool m_bRegisteredForEvents; // +0x08
    int32_t m_nDebugID;          // +0x0c

    ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager2) {
                g_pGameEventManager2->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
};

// --- client.dll:0x266e60 (217 B) ---
// src: RTTI (.?AVCEnvCubemapFogSystem@@)
struct CubemapFogStrongHandle {
    uint8_t m_State[0x30]; // RULE-EXCEPTION: filler-member, opaque resource handle state destroyed at client.dll:0x2864a0
    ~CubemapFogStrongHandle(); // src: client.dll:0x2864a0
};

class CEnvCubemapFogSystem : public IGameSystem, public CGameEventListener {
public:
    uint64_t m_nReserved20;            // +0x20
    CUtlVector<void*> m_vecEntries;    // +0x28..+0x3f
    CubemapFogStrongHandle m_hTexture; // +0x40

    virtual ~CEnvCubemapFogSystem(); // src: client.dll:0x266e60
};
static_assert(offsetof(CEnvCubemapFogSystem, m_vecEntries) == 0x28, "m_vecEntries offset");
static_assert(offsetof(CEnvCubemapFogSystem, m_hTexture) == 0x40, "m_hTexture offset");

CEnvCubemapFogSystem::~CEnvCubemapFogSystem() {}

// --- client.dll:0x8c3ab0 (250 B) & client.dll:0xc83210 (235 B atexit) ---
// src: RTTI (.?AVITempEnts@@, .?AVCTempEnts@@)
class ITempEnts {
public:
    virtual ~ITempEnts() {}
};

struct TempEntElem8_t {
    uint64_t m_nValue;
};
static_assert(sizeof(UtlLinkedListElem_t<TempEntElem8_t, uint16_t>) == 0x10, "TempEnt list elem size");

class CTempEnts : public ITempEnts {
public:
    CUtlLinkedList<TempEntElem8_t, uint16_t, false, uint16_t,
                   CUtlMemory<UtlLinkedListElem_t<TempEntElem8_t, uint16_t>, uint16_t> >
        m_TempEntList; // +0x08

    virtual ~CTempEnts(); // src: client.dll:0x8c3ab0
};
static_assert(offsetof(CTempEnts, m_TempEntList.m_Memory) == 0x08, "CTempEnts::m_Memory offset");
static_assert(offsetof(CTempEnts, m_TempEntList.m_Head) == 0x18, "CTempEnts::m_Head offset");
static_assert(offsetof(CTempEnts, m_TempEntList.m_FirstFree) == 0x1c, "CTempEnts::m_FirstFree offset");
static_assert(offsetof(CTempEnts, m_TempEntList.m_ElementCount) == 0x1e, "CTempEnts::m_ElementCount offset");
static_assert(offsetof(CTempEnts, m_TempEntList.m_LastAlloc) == 0x22, "CTempEnts::m_LastAlloc offset");

CTempEnts::~CTempEnts() {
    m_TempEntList.RemoveAll();
}

// Static instance for atexit dtor check (client.dll:0xc83210)
CTempEnts g_TempEntsR19b;

// --- client.dll:0x823af0 (281 B) ---
// src: RTTI (.?AVIGameSystem@@, .?AVCClientThinkList@@)
struct ClientThinkElem32_t {
    uint64_t m_nWord0; // opaque 0x20-byte think entry payload (m_Prev @ +0x20, m_Next @ +0x22, elem size 0x28)
    uint64_t m_nWord1;
    uint64_t m_nWord2;
    uint64_t m_nWord3;
};
static_assert(sizeof(UtlLinkedListElem_t<ClientThinkElem32_t, uint16_t>) == 0x28, "Think list elem size");

class CClientThinkList : public IGameSystem {
public:
    uint64_t m_nReserved10; // +0x10
    CUtlLinkedList<ClientThinkElem32_t, uint16_t, false, uint16_t,
                   CUtlMemory<UtlLinkedListElem_t<ClientThinkElem32_t, uint16_t>, uint16_t> >
        m_ThinkEntities; // +0x18..+0x3f (m_Memory at +0x18)
    CUtlVector<void*> m_vecEntries; // +0x40..+0x57

    virtual ~CClientThinkList(); // src: client.dll:0x823af0
};
static_assert(offsetof(CClientThinkList, m_ThinkEntities.m_Memory) == 0x18, "CClientThinkList::m_Memory offset");
static_assert(offsetof(CClientThinkList, m_ThinkEntities.m_Head) == 0x28, "CClientThinkList::m_Head offset");
static_assert(offsetof(CClientThinkList, m_ThinkEntities.m_FirstFree) == 0x2c, "CClientThinkList::m_FirstFree offset");
static_assert(offsetof(CClientThinkList, m_ThinkEntities.m_ElementCount) == 0x2e, "CClientThinkList::m_ElementCount offset");
static_assert(offsetof(CClientThinkList, m_ThinkEntities.m_LastAlloc) == 0x32, "CClientThinkList::m_LastAlloc offset");
static_assert(offsetof(CClientThinkList, m_vecEntries) == 0x40, "CClientThinkList::m_vecEntries offset");

CClientThinkList::~CClientThinkList() {}

// --- client.dll:0xbb1560 (270 B) ---
// src: RTTI (.?AVCVideoPlayerEventDispatcher@panorama@@)
namespace panorama {

class CVideoPlayerEventDispatcher;

struct EventHandlerPairR19b {
    CVideoPlayerEventDispatcher* m_pObj;
    void (*m_pfnHandler)(CVideoPlayerEventDispatcher*);
};

class IUIEngineR19b {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void UnregisterEventHandler(uint16_t* pEventSym, const EventHandlerPairR19b& handler) = 0; // slot 46 (+0x170)
};

extern IUIEngineR19b* g_pUIEngineR19b; // src: client.dll:0x1121670
extern uint16_t g_VideoPlayerEventSymR19b; // src: client.dll:0x104dcc0

class CVideoPlayerEventDispatcher {
public:
    uint64_t m_nReserved08;           // +0x08
    CUtlVector<void*> m_vecA;         // +0x10..+0x27
    CUtlVector<void*> m_vecB;         // +0x28..+0x3f

    static void OnVideoEvent(CVideoPlayerEventDispatcher* pThis); // src: client.dll:0xbb29f0
    virtual ~CVideoPlayerEventDispatcher(); // src: client.dll:0xbb1560
};
static_assert(offsetof(CVideoPlayerEventDispatcher, m_vecA) == 0x10, "m_vecA offset");
static_assert(offsetof(CVideoPlayerEventDispatcher, m_vecB) == 0x28, "m_vecB offset");

CVideoPlayerEventDispatcher::~CVideoPlayerEventDispatcher() {
    if (g_pUIEngineR19b) {
        EventHandlerPairR19b pair;
        pair.m_pObj = this;
        pair.m_pfnHandler = &CVideoPlayerEventDispatcher::OnVideoEvent;
        uint16_t sym = g_VideoPlayerEventSymR19b;
        g_pUIEngineR19b->UnregisterEventHandler(&sym, pair);
    }
}

} // namespace panorama

void ForceEmitWave2R19b(
    CEnvCubemapFogSystem* pFog,
    CTempEnts* pTE,
    CClientThinkList* pThink,
    panorama::CVideoPlayerEventDispatcher* pVid) {
    pFog->~CEnvCubemapFogSystem();
    pTE->~CTempEnts();
    pThink->~CClientThinkList();
    pVid->~CVideoPlayerEventDispatcher();
}
