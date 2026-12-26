#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utllinkedlist.h"
#include "source2/tier1/utlobjectreference.h"
#include "source2/anim_tag_listener.h"
#include "source2/anim_tag_listener_helper.h"

extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

// ============================================================================
// 1. client.dll:0x096930 (443 B)
// src: RTTI .?AVCDAC_DB_Control_BattlePass_RewardLine@@
// ============================================================================
class CRewardLineRefTarget;

class CRewardLineRef : public CUtlReference<CRewardLineRefTarget> {
public:
    ~CRewardLineRef() {
        Disconnect();
    }
    void Disconnect();
};

class CRewardLineRefTarget {
public:
    void* m_pOwner;
    CUtlReferenceList<CRewardLineRefTarget> m_References;
};

inline void CRewardLineRef::Disconnect() {
    if (m_pObject) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (m_pObject->m_References.m_pHead == this) {
            CUtlReference<CRewardLineRefTarget>* pNext = m_pNext;
            m_pObject->m_References.m_pHead = pNext;
            if (pNext) {
                pNext->m_pPrev = nullptr;
            }
        }
        m_pPrev = nullptr;
        m_pNext = nullptr;
        m_pObject = nullptr;
    }
}

struct CRewardLineHashMap {
    struct HashBucket_t {
        int m_iNode;
    };
    struct Node_t {
        uint64_t m_key;
        uint64_t m_elem;
        int m_iNextNode;
    };

    CUtlVector<HashBucket_t> m_vecHashBuckets;
    CBitVecT<CVarBitVecBase<int> > m_bitsMigratedBuckets;
    CUtlMemory<Node_t> m_memNodes;

    void RemoveAll_0b9ec0();
    ~CRewardLineHashMap() {
        RemoveAll_0b9ec0();
    }
};
static_assert(offsetof(CRewardLineHashMap, m_bitsMigratedBuckets) == 0x18, "m_bitsMigratedBuckets");
static_assert(offsetof(CRewardLineHashMap, m_memNodes) == 0x30, "m_memNodes");

struct CRewardLineSub50 {
    uint64_t m_aFields[11];
    ~CRewardLineSub50();
};

struct CRewardLineSub38 {
    int m_nCount;
    CUtlMemory<uint64_t> m_memItems;

    void RemoveAll_0b9a90();
    ~CRewardLineSub38() {
        RemoveAll_0b9a90();
        m_memItems.Purge();
    }
};

class CDAC_DB_Control_Base_096930 {
public:
    virtual ~CDAC_DB_Control_Base_096930();
    uint64_t m_aBaseFields[6];
};

extern void* g_pRewardLineType_1052a50;

class CDAC_DB_Control_BattlePass_RewardLine : public CDAC_DB_Control_Base_096930 {
public:
    ~CDAC_DB_Control_BattlePass_RewardLine() override;
    void UnregisterType_097500(void** ppType);

    CRewardLineSub38 m_sub38;
    CRewardLineSub50 m_sub50;
    CRewardLineSub50 m_subA8;
    CRewardLineHashMap m_map100;
    uint64_t m_aTailFields[15];
    CRewardLineRef m_ref1b8;

    uint8_t m_aUnnamedTail[0x1e8 - 0x1d0]; // +0x1d0; src: size passed to operator delete at client.dll:0x968f0
};
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_sub38) == 0x38, "m_sub38");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_sub50) == 0x50, "m_sub50");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_subA8) == 0xa8, "m_subA8");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_map100) == 0x100, "m_map100");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_ref1b8) == 0x1b8, "m_ref1b8");

CDAC_DB_Control_BattlePass_RewardLine::~CDAC_DB_Control_BattlePass_RewardLine() {
    void* pType = g_pRewardLineType_1052a50;
    UnregisterType_097500(&pType);
}

// ============================================================================
// 2. client.dll:0x081f60 (986 B)
// src: guess - animation tag listener owner destructor (uses IAnimTagListener / CAnimTagListenerHelper)
// ============================================================================
struct CAnimOwnerBase_081f60 {
    uint64_t m_aBaseFields[221];
    ~CAnimOwnerBase_081f60();
};

struct CAnimOwnerSub6e8 {
    uint64_t m_aFields[5];
    ~CAnimOwnerSub6e8();
};

struct CAnimLinkedElem_081f60 {
    uint64_t m_nKey;
};
static_assert(sizeof(UtlLinkedListElem_t<CAnimLinkedElem_081f60, unsigned short>) == 0x10, "linked elem 0x10");

struct CAnimTableVal_081f60 {
    uint32_t m_nLo;
    uint32_t m_nHi;
};

class CAnimListenerTable_081f60 : public IAnimTagListener {
public:
    void OnAnimTag(IAnimTag*, void*) override {}
    uint64_t m_nReserved;
    CUtlHashtable<uint32_t, CAnimTableVal_081f60> m_table;
};

struct CAnimListenerMem_081f60 {
    CUtlMemory<uint64_t> m_memItems;
    uint64_t m_nState;
    uint64_t m_nExtra;

    void RemoveAll_087280();
    ~CAnimListenerMem_081f60() {
        RemoveAll_087280();
    }
};

class CAnimListenerList_081f60 : public IAnimTagListener {
public:
    void OnAnimTag(IAnimTag*, void*) override {}
    CAnimListenerMem_081f60 m_mem;
};

class CAnimListenerRef_081f60 : public IAnimTagListener {
public:
    void OnAnimTag(IAnimTag*, void*) override {}
    uint64_t m_nReserved;
};

class CAnimTagOwner_081f60 : public CAnimOwnerBase_081f60 {
public:
    ~CAnimTagOwner_081f60();

    CAnimOwnerSub6e8 m_sub6e8;
    CUtlVector<uint64_t> m_vec710;
    uint64_t m_aMid728[3];
    CUtlLinkedList<CAnimLinkedElem_081f60, unsigned short> m_list740;
    uint64_t m_aPostList[2];
    CRewardLineRef m_ref778;
    uint64_t m_aPostRef[2];
    CAnimListenerList_081f60 m_listener7a0;
    AnimTagRefPtr m_refPtr7c8;
    CAnimTagListenerHelper<IClothSettingsAnimTag> m_clothListener7d0;
    CAnimTagListenerHelper<IParticleAnimTag> m_particleListener7f0;
    CAnimListenerTable_081f60 m_tableListener810;
    AnimTagRefPtr m_refPtr840;
    CAnimListenerRef_081f60 m_refListener848;
    AnimTagRefPtr m_refPtr858;
    uint64_t m_aPreStr[2];
    CUtlString m_str870;
};
static_assert(offsetof(CAnimTagOwner_081f60, m_sub6e8) == 0x6e8, "m_sub6e8");
static_assert(offsetof(CAnimTagOwner_081f60, m_vec710) == 0x710, "m_vec710");
static_assert(offsetof(CAnimTagOwner_081f60, m_list740) == 0x740, "m_list740");
static_assert(offsetof(CAnimTagOwner_081f60, m_ref778) == 0x778, "m_ref778");
static_assert(offsetof(CAnimTagOwner_081f60, m_listener7a0) == 0x7a0, "m_listener7a0");
static_assert(offsetof(CAnimTagOwner_081f60, m_refPtr7c8) == 0x7c8, "m_refPtr7c8");
static_assert(offsetof(CAnimTagOwner_081f60, m_clothListener7d0) == 0x7d0, "m_clothListener7d0");
static_assert(offsetof(CAnimTagOwner_081f60, m_particleListener7f0) == 0x7f0, "m_particleListener7f0");
static_assert(offsetof(CAnimTagOwner_081f60, m_tableListener810) == 0x810, "m_tableListener810");
static_assert(offsetof(CAnimTagOwner_081f60, m_refPtr840) == 0x840, "m_refPtr840");
static_assert(offsetof(CAnimTagOwner_081f60, m_refListener848) == 0x848, "m_refListener848");
static_assert(offsetof(CAnimTagOwner_081f60, m_refPtr858) == 0x858, "m_refPtr858");
static_assert(offsetof(CAnimTagOwner_081f60, m_str870) == 0x870, "m_str870");

CAnimTagOwner_081f60::~CAnimTagOwner_081f60() {
}

// ============================================================================
// 3. client.dll:0x2ac380 (614 B)
// src: guess - IGameSystem subclass with two CConCommandMemberAccessor members, two pointer hashtables, and a CUtlVector<CUtlString>
// ============================================================================
class IGameSystem_2ac380 {
public:
    virtual ~IGameSystem_2ac380() {}
};

struct CSub_2598d0 {
    uint64_t m_aFields[28];
    ~CSub_2598d0();
};

struct CSub_1b60d0 {
    uint64_t m_aFields[5];
    ~CSub_1b60d0();
};

class CConCmdBase_2ac380 {
public:
    virtual ~CConCmdBase_2ac380() {}
    uint64_t m_aFields[11];
};

class CConCmdDisp_2ac380 {
public:
    virtual void Dispatch() {}
};

class CConCmdComp_2ac380 {
public:
    virtual int Complete() { return 0; }
};

class CConCmdAccessor_2ac380 : public CConCmdBase_2ac380, public CConCmdDisp_2ac380, public CConCmdComp_2ac380 {
public:
    ~CConCmdAccessor_2ac380() override {
        Shutdown_bfadb0();
        Cleanup_bf97a0();
    }
    void Shutdown_bfadb0();
    void Cleanup_bf97a0();
    uint64_t m_aExtra[5];
};
static_assert(offsetof(CConCmdAccessor_2ac380, m_aExtra) == 0x70, "m_aExtra");
static_assert(sizeof(CConCmdAccessor_2ac380) == 0x98, "CConCmdAccessor_2ac380 size");

class CEntityDebugLikeSystem_2ac380 : public IGameSystem_2ac380 {
public:
    ~CEntityDebugLikeSystem_2ac380() override;

    uint64_t m_nFlags;
    CSub_2598d0 m_sub10;
    CConCmdAccessor_2ac380 m_cmdF0;
    CConCmdAccessor_2ac380 m_cmd188;
    CUtlHashtable<void*, void*> m_table220;
    CUtlHashtable<void*, void*> m_table240;
    CSub_1b60d0 m_sub260;
    CUtlVector<CUtlString> m_vec288;
};
static_assert(offsetof(CEntityDebugLikeSystem_2ac380, m_sub10) == 0x10, "m_sub10");
static_assert(offsetof(CEntityDebugLikeSystem_2ac380, m_cmdF0) == 0xf0, "m_cmdF0");
static_assert(offsetof(CEntityDebugLikeSystem_2ac380, m_cmd188) == 0x188, "m_cmd188");
static_assert(offsetof(CEntityDebugLikeSystem_2ac380, m_table220) == 0x220, "m_table220");
static_assert(offsetof(CEntityDebugLikeSystem_2ac380, m_table240) == 0x240, "m_table240");
static_assert(offsetof(CEntityDebugLikeSystem_2ac380, m_sub260) == 0x260, "m_sub260");
static_assert(offsetof(CEntityDebugLikeSystem_2ac380, m_vec288) == 0x288, "m_vec288");

CEntityDebugLikeSystem_2ac380::~CEntityDebugLikeSystem_2ac380() {
}

// ============================================================================
// 4. client.dll:0x150d40 (823 B)
// src: RTTI .?AVCDAC_UI_Hud@@
// ============================================================================
struct CHudEntityIdentity {
    uint64_t m_aHead[2];
    uint32_t m_nHandle;
    uint32_t m_nPad;
    uint64_t m_nReserved;
    const char* m_pszName;
    uint64_t m_nExtra;
    uint32_t m_nFlags;
};

struct CHudEntityInstance {
    uint64_t m_aHead[2];
    CHudEntityIdentity* m_pIdentity;
    int* GetEntityIndex_a67e20(int* pOut);
};

struct CHudEntitySlot {
    CHudEntityInstance* m_pEntity;
    uint64_t m_nReserved;
    uint32_t m_nSerial;
    uint32_t m_aSlotData[25];
};
static_assert(sizeof(CHudEntitySlot) == 0x78, "CHudEntitySlot size");

struct CHudEntityList {
    uint64_t m_nReserved;
    CHudEntitySlot* m_pChunks[64];
};

struct CHudGameEntitySystem {
    void RemoveEntity_a52120(CHudEntityInstance* pEntity);
};

extern CHudEntityList* g_pEntityList_1131258;
extern CHudGameEntitySystem* g_pGameEntitySystem_111b040;

class IHudListenerSys_111b610 {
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
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual void RemoveListener(void* pListener); // +0x158
};

class IHudSys_10aed30 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; // +0x68
};

struct CHudSysStorage_10aed30 {
    void* m_pVtable;
    IHudSys_10aed30* Get() { return reinterpret_cast<IHudSys_10aed30*>(this); }
};

extern IHudListenerSys_111b610* g_pHudListenerSys_111b610;
extern CHudSysStorage_10aed30 g_HudSys_10aed30;

class CHudFreePtrVector : public CUtlVector<void*> {
public:
    ~CHudFreePtrVector() {
        for (int i = 0; i < m_Size; ++i) {
            g_pMemAlloc->Free(m_Memory[i]);
        }
        m_Size = 0;
    }
};

struct CHudSub_123970 {
    uint64_t m_aFields[10];
    ~CHudSub_123970();
};

class CHudBase_150d40 {
public:
    virtual ~CHudBase_150d40();
    uint64_t m_aBase[3];
};

class CHudIface20 {
public:
    virtual void Iface20_v0() = 0;
    uint64_t m_aIface[5];
};

class CHudIface50 {
public:
    virtual void Iface50_v0() = 0;
    uint64_t m_aIface[6];
};

class CDAC_UI_Hud;
extern CDAC_UI_Hud* g_pHud_1131c08;

class CDAC_UI_Hud : public CHudBase_150d40, public CHudIface20, public CHudIface50 {
public:
    ~CDAC_UI_Hud() override;

    CHudFreePtrVector m_vec88;
    uint32_t m_hEntityA0;
    uint32_t m_nPadA4;
    uint64_t m_aMidA8[36];
    CUtlString m_str1c8;
    CUtlString m_str1d0;
    CUtlString m_str1d8;
    CUtlVector<uint64_t> m_vec1e0;
    CHudSub_123970 m_sub1f8;
    CUtlVector<uint64_t> m_vec248;
};
static_assert(offsetof(CDAC_UI_Hud, m_vec88) == 0x88, "m_vec88");
static_assert(offsetof(CDAC_UI_Hud, m_hEntityA0) == 0xa0, "m_hEntityA0");
static_assert(offsetof(CDAC_UI_Hud, m_str1c8) == 0x1c8, "m_str1c8");
static_assert(offsetof(CDAC_UI_Hud, m_vec1e0) == 0x1e0, "m_vec1e0");
static_assert(offsetof(CDAC_UI_Hud, m_sub1f8) == 0x1f8, "m_sub1f8");
static_assert(offsetof(CDAC_UI_Hud, m_vec248) == 0x248, "m_vec248");

static inline CHudEntityInstance* LookupHudEntity(uint32_t hEntity) {
    if (hEntity > 0xfffffffdU) {
        return nullptr;
    }
    uint32_t idx = hEntity & 0x7fff;
    CHudEntitySlot* pChunk = g_pEntityList_1131258->m_pChunks[idx >> 9];
    if (!pChunk) {
        return nullptr;
    }
    CHudEntitySlot* pSlot = pChunk + (idx & 0x1ff);
    if (!pSlot || pSlot->m_nSerial != hEntity) {
        return nullptr;
    }
    return pSlot->m_pEntity;
}

CDAC_UI_Hud::~CDAC_UI_Hud() {
    g_pHud_1131c08 = nullptr;
    CHudEntityInstance* pEnt = LookupHudEntity(m_hEntityA0);
    if (pEnt) {
        CHudEntityIdentity* pId = pEnt->m_pIdentity;
        bool bNetworked;
        if ((pId->m_nFlags & (1u << 11)) != 0) {
            bNetworked = ((pId->m_nFlags >> 6) & 1) != 0;
        } else {
            uint32_t entIdx = 0x7fff;
            if (pId && pId->m_nHandle != 0xffffffffU) {
                entIdx = pId->m_nHandle & 0x7fff;
            }
            bNetworked = entIdx < 0x4000;
        }
        if (bNetworked) {
            int nEntIndex;
            int* pIdx = pEnt->GetEntityIndex_a67e20(&nEntIndex);
            const char* pszName = pId->m_pszName ? pId->m_pszName : "";
            Warning("Tried to UTIL_RemoveImmediate a networked entity (%d/%s) on the client, the server controls lifetime.", *pIdx, pszName);
        } else {
            g_pGameEntitySystem_111b040->RemoveEntity_a52120(pEnt);
        }
    }
    if (g_pHudListenerSys_111b610) {
        g_pHudListenerSys_111b610->RemoveListener(static_cast<CHudIface50*>(this));
    }
    g_HudSys_10aed30.Get()->v13();
}

// ============================================================================
// 5. client.dll:0x0e5960 (527 B)
// src: RTTI .?AVCDACDialogVariableHandlers@@
// ============================================================================
namespace GCSDK {
class ISharedObjectListener {
public:
    virtual void OnSOCreated() {}
};
} // namespace GCSDK

template <int N>
class CCallbackImpl {
public:
    virtual ~CCallbackImpl() {
        if ((m_nCallbackFlags & 1) != 0) {
            SteamAPI_UnregisterCallback(this);
        }
    }
    uint8_t m_nCallbackFlags;
    uint8_t m_nReserved[3];
    int32_t m_iCallback;
    uint64_t m_aCallbackState[N / 8];
};

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2_0e5960 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void RemoveListener(IGameEventListener2* pListener);
};

extern IGameEventManager2_0e5960* g_pGameEventManager_118d6a0;

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager_118d6a0) {
                g_pGameEventManager_118d6a0->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
    bool m_bRegisteredForEvents;
    uint8_t m_nListenerFlags;
    uint16_t m_nListenerSeq;
    uint32_t m_nListenerTag;
};

struct CSharedObjectCache_0e5960 {
    uint64_t m_aCacheSlots[6];
    void UnregisterListener_a938d0(GCSDK::ISharedObjectListener* pListener);
};

extern CSharedObjectCache_0e5960* g_pSOCache_118fd00;

struct CDialogVarEntry_0e5960 {
    uint64_t m_nKey;
    CUtlString m_strValue;
};

struct CDialogVarMap_0b8940 {
    uint64_t m_aMapFields[11];
    ~CDialogVarMap_0b8940();
};

class CDACDialogVariableHandlers : public CGameEventListener, public GCSDK::ISharedObjectListener {
public:
    ~CDACDialogVariableHandlers() override;

    CCallbackImpl<16> m_callback;
    uint64_t m_nHandlerFlags;
    CDialogVarMap_0b8940 m_map40;
    CUtlVector<CDialogVarEntry_0e5960> m_vec98;
    CUtlVector<CDialogVarEntry_0e5960> m_vecB0;
};
static_assert(offsetof(CDACDialogVariableHandlers, m_callback) == 0x18, "m_callback");
static_assert(offsetof(CDACDialogVariableHandlers, m_map40) == 0x40, "m_map40");
static_assert(offsetof(CDACDialogVariableHandlers, m_vec98) == 0x98, "m_vec98");
static_assert(offsetof(CDACDialogVariableHandlers, m_vecB0) == 0xb0, "m_vecB0");

CDACDialogVariableHandlers::~CDACDialogVariableHandlers() {
    g_pSOCache_118fd00->UnregisterListener_a938d0(this);
}
