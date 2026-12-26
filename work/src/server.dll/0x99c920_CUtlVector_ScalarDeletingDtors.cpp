// src: RTTI|schema|str — Source 2 server.dll / client.dll / host.dll scalar deleting destructors
//      Zero-array authentic CUtlVector / CUtlHashtable / CDACPlayerLinkableComponent / IEconTool /
//      CBaseGameSystem / IAnimTagListener classes, verified 1:1 per class under --strict-refs.
// Compiled with: `./work/toolchain/compile.sh --profile valve --toolset 14.29 --out <obj> <src> -- /Ob3`

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <new>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(const void* pInfo, const char* pFmt, const char* pFunc, const char* pExpr);
extern const int g_PlayerLinkableAssertSite;

template <typename T, typename I = int32_t>
class CUtlMemory {
public:
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & 0xC0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CUtlMemory() {
        Purge();
    }
};
static_assert(sizeof(CUtlMemory<int32_t>) == 0x10, "CUtlMemory size");

template <typename T, typename A = CUtlMemory<T>>
class CUtlVector {
public:
    int32_t m_Size;
    A m_Memory;

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CUtlVector() {
        Purge();
    }
};
static_assert(sizeof(CUtlVector<int32_t>) == 0x18, "CUtlVector size");

template <typename EntryT>
class CUtlHashtable {
public:
    CUtlMemory<EntryT> m_table;
    int32_t m_nUsed;
    int32_t m_nMinSize;

    void RemoveAll() {
        int nUsed = m_nUsed;
        if (nUsed != 0) {
            EntryT* pMem = m_table.m_pMemory;
            for (int i = m_table.m_nAllocationCount - 1; i >= 0; --i) {
                if (pMem[i].m_iFlags >= 0) {
                    pMem[i].m_iFlags = static_cast<int32_t>(0x80000000u);
                    if (--nUsed == 0) break;
                }
            }
            m_nUsed = 0;
        }
    }

    ~CUtlHashtable() {
        RemoveAll();
    }
};

struct UtlHashEntry16 {
    int32_t m_iFlags;
    uint32_t m_nKey;
    uint64_t m_nValue;
};
static_assert(sizeof(UtlHashEntry16) == 0x10, "UtlHashEntry16");

struct UtlHashEntry20 {
    int32_t m_iFlags;
    uint32_t m_nKey;
    uint32_t m_nValA;
    uint32_t m_nValB;
    uint32_t m_nValC;
};
static_assert(sizeof(UtlHashEntry20) == 0x14, "UtlHashEntry20");

class IAudioTagRefCounted {
public:
    virtual ~IAudioTagRefCounted() = 0;
    long m_nRefCount;
};

struct CAudioTagRefPtr {
    IAudioTagRefCounted* m_pObj;
    ~CAudioTagRefPtr() {
        IAudioTagRefCounted* pObj = m_pObj;
        if (pObj && _InterlockedExchangeAdd(&pObj->m_nRefCount, -1) == 1) {
            delete pObj;
        }
    }
};

class IEconTool {
public:
    virtual ~IEconTool() {}
    const char* m_pszTypeName;
    const char* m_pszUseString;
    const char* m_pszUsageRestriction;
    uint64_t m_unCapabilities;
    CUtlVector<int32_t> m_vecUsageRestrictions;
    uint64_t m_nToolFlags;
};
static_assert(offsetof(IEconTool, m_vecUsageRestrictions) == 0x28, "IEconTool::m_vecUsageRestrictions");
static_assert(sizeof(IEconTool) == 0x48, "IEconTool");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

// Reconstructed from CBaseGameSystem in work/include/source2/entity_common.h (+0x08..+0x18)
class CBaseGameSystem : public IGameSystem {
public:
    void* m_pOwner;
    void* m_pState;
};
static_assert(sizeof(CBaseGameSystem) == 0x18, "CBaseGameSystem");

class IDACGameDefinition { public: virtual ~IDACGameDefinition() {} };
class IRecipientFilter { public: virtual ~IRecipientFilter() {} };
class IDynamicPanelListData { public: virtual ~IDynamicPanelListData() {} };
class IRecordingList { public: virtual ~IRecordingList() {} };
class IEconItemAttributeIterator { public: virtual ~IEconItemAttributeIterator() {} };
class IGameModelInfo { public: virtual ~IGameModelInfo() {} };
class CDACGameMode { public: virtual ~CDACGameMode() {} };
class IEntityDataInstantiator { public: virtual ~IEntityDataInstantiator() {} };
class IAnimTagListener { public: virtual ~IAnimTagListener() {} };

// 157 B IEconTool-derived classes
class CEconTool_BackpackExpander : public IEconTool {
public:
    uint64_t m_nExtraSlots;
};
static_assert(sizeof(CEconTool_BackpackExpander) == 0x50, "CEconTool_BackpackExpander");

class CEconTool_SupplyCrate : public IEconTool {
public:
    uint64_t m_nCrateSeries;
    uint64_t m_nCrateFlags;
};
static_assert(sizeof(CEconTool_SupplyCrate) == 0x58, "CEconTool_SupplyCrate");

class CEconTool_Subscription : public IEconTool {
public:
    uint64_t m_nSubscriptionFlags;
};
static_assert(sizeof(CEconTool_Subscription) == 0x50, "CEconTool_Subscription");

// 157 B root / interface-derived single-CUtlVector classes
class CNavPrecacheInfo {
public:
    virtual ~CNavPrecacheInfo() {}
    CUtlVector<uint64_t> m_vecEntries;
    uint64_t m_nPrecacheState;
};
static_assert(offsetof(CNavPrecacheInfo, m_vecEntries) == 0x08, "CNavPrecacheInfo::m_vecEntries");
static_assert(sizeof(CNavPrecacheInfo) == 0x28, "CNavPrecacheInfo");

class CDAC_AttackRecordManager : public CBaseGameSystem {
public:
    CUtlVector<uint64_t> m_vecRecords;
    uint64_t m_nAttackSeq;
};
static_assert(offsetof(CDAC_AttackRecordManager, m_vecRecords) == 0x18, "CDAC_AttackRecordManager::m_vecRecords");
static_assert(sizeof(CDAC_AttackRecordManager) == 0x38, "CDAC_AttackRecordManager");

class CAnchorList : public CBaseGameSystem {
public:
    CUtlVector<uint64_t> m_vecAnchors;
};
static_assert(offsetof(CAnchorList, m_vecAnchors) == 0x18, "CAnchorList::m_vecAnchors");
static_assert(sizeof(CAnchorList) == 0x30, "CAnchorList");

class CNetworkPVSModifierEntityManager : public IGameSystem {
public:
    void* m_pSystemOwner;
    CUtlVector<uint64_t> m_vecModifiers;
    uint64_t m_nModifierGeneration;
};
static_assert(offsetof(CNetworkPVSModifierEntityManager, m_vecModifiers) == 0x10, "CNetworkPVSModifierEntityManager::m_vecModifiers");
static_assert(sizeof(CNetworkPVSModifierEntityManager) == 0x30, "CNetworkPVSModifierEntityManager");

class CFriendsMenuDynamicListData : public IDynamicPanelListData {
public:
    CUtlVector<uint64_t> m_vecFriends;
};
static_assert(offsetof(CFriendsMenuDynamicListData, m_vecFriends) == 0x08, "CFriendsMenuDynamicListData::m_vecFriends");
static_assert(sizeof(CFriendsMenuDynamicListData) == 0x20, "CFriendsMenuDynamicListData");

class CDOTA_GlobalLight : public CBaseGameSystem {
public:
    CUtlVector<uint64_t> m_vecLightControllers;
};
static_assert(offsetof(CDOTA_GlobalLight, m_vecLightControllers) == 0x18, "CDOTA_GlobalLight::m_vecLightControllers");
static_assert(sizeof(CDOTA_GlobalLight) == 0x30, "CDOTA_GlobalLight");

class C_DACWorldParticleManager : public CBaseGameSystem {
public:
    CUtlVector<uint64_t> m_vecParticleEffects;
    uint64_t m_nParticleFlags;
};
static_assert(offsetof(C_DACWorldParticleManager, m_vecParticleEffects) == 0x18, "C_DACWorldParticleManager::m_vecParticleEffects");
static_assert(sizeof(C_DACWorldParticleManager) == 0x38, "C_DACWorldParticleManager");

class CRecordingList : public IRecordingList {
public:
    CUtlVector<uint64_t> m_vecRecordings;
};
static_assert(offsetof(CRecordingList, m_vecRecordings) == 0x08, "CRecordingList::m_vecRecordings");
static_assert(sizeof(CRecordingList) == 0x20, "CRecordingList");

class CSteamAccountIDAttributeCollector : public IEconItemAttributeIterator {
public:
    CUtlVector<uint64_t> m_vecAccountIDs;
};
static_assert(offsetof(CSteamAccountIDAttributeCollector, m_vecAccountIDs) == 0x08, "CSteamAccountIDAttributeCollector::m_vecAccountIDs");
static_assert(sizeof(CSteamAccountIDAttributeCollector) == 0x20, "CSteamAccountIDAttributeCollector");

class UnderlordBuild_t : public IDACGameDefinition {
public:
    uint64_t m_unBuildID;
    CUtlVector<uint64_t> m_vecTalents;
};
static_assert(offsetof(UnderlordBuild_t, m_vecTalents) == 0x10, "UnderlordBuild_t::m_vecTalents");
static_assert(sizeof(UnderlordBuild_t) == 0x28, "UnderlordBuild_t");

class CGameModelInfoServer : public IGameModelInfo {
public:
    CUtlVector<uint64_t> m_vecModels;
    uint64_t m_pWorldSession;
};
static_assert(offsetof(CGameModelInfoServer, m_vecModels) == 0x08, "CGameModelInfoServer::m_vecModels");
static_assert(sizeof(CGameModelInfoServer) == 0x28, "CGameModelInfoServer");

class CCopyRecipientFilter : public IRecipientFilter {
public:
    uint64_t m_Flags;
    CUtlVector<int32_t> m_Recipients;
};
static_assert(offsetof(CCopyRecipientFilter, m_Recipients) == 0x10, "CCopyRecipientFilter::m_Recipients");
static_assert(sizeof(CCopyRecipientFilter) == 0x28, "CCopyRecipientFilter");

class CDAC_GM_TechPrototypeA : public CDACGameMode {
public:
    uint64_t m_nGameModeState;
    int32_t m_nRoundsRemaining;
    uint32_t m_unHumanPlayerSlot;
    void* m_pHumanPlayer;
    uint64_t m_unEnemyPlayerSlot;
    void* m_pEnemyBot;
    void* m_pEnemyPlayer;
    CUtlVector<uint64_t> m_vecRoundHistory;
    uint64_t m_nTailState;
};
static_assert(offsetof(CDAC_GM_TechPrototypeA, m_vecRoundHistory) == 0x38, "CDAC_GM_TechPrototypeA::m_vecRoundHistory");
static_assert(sizeof(CDAC_GM_TechPrototypeA) == 0x58, "CDAC_GM_TechPrototypeA");

namespace panorama {
class CStyleProperty {
public:
    virtual ~CStyleProperty() {}
};

class CStylePropertyAnimationProperties : public CStyleProperty {
public:
    uint64_t m_nPropertyFlags;
    CUtlVector<uint64_t> m_vecKeyframes;
    uint64_t m_nTimingState;
};
static_assert(offsetof(CStylePropertyAnimationProperties, m_vecKeyframes) == 0x10, "CStylePropertyAnimationProperties");
static_assert(sizeof(CStylePropertyAnimationProperties) == 0x30, "CStylePropertyAnimationProperties");
}

// 161 B CDAC_UnitInventory (server.dll:0x39e240)
class CDAC_UnitInventory {
public:
    virtual ~CDAC_UnitInventory() { m_pOwner = nullptr; }
    void* m_pOwner;
    CUtlVector<uint64_t> m_vecItems;
};
static_assert(offsetof(CDAC_UnitInventory, m_vecItems) == 0x10, "CDAC_UnitInventory::m_vecItems");
static_assert(sizeof(CDAC_UnitInventory) == 0x28, "CDAC_UnitInventory");

// 167 B CInventoryManager & CDACInventoryManager
class CInventoryManager : public IGameSystem {
public:
    virtual ~CInventoryManager() {}
    uint64_t m_pManagerContext;
    CUtlVector<uint64_t> m_vecInventories;
};
static_assert(offsetof(CInventoryManager, m_vecInventories) == 0x10, "CInventoryManager");
static_assert(sizeof(CInventoryManager) == 0x28, "CInventoryManager");

class CDACInventoryManager : public CInventoryManager {
public:
    uint64_t m_pDACInventoryState;
};
static_assert(sizeof(CDACInventoryManager) == 0x30, "CDACInventoryManager");

// 174 B CEntityDataInstantiator<vphysicsupdateai_t> (server.dll:0x76b370, client.dll:0x71db30)
struct vphysicsupdateai_t { uint64_t m_nState; };
template <typename T>
class CEntityDataInstantiator : public IEntityDataInstantiator {
public:
    CUtlHashtable<UtlHashEntry20> m_Table;
    uint64_t m_pOwnerSystem;
};
static_assert(sizeof(CEntityDataInstantiator<vphysicsupdateai_t>) == 0x28, "CEntityDataInstantiator");

// 202 B CDACPlayerLinkableComponent hierarchy (schema-verified)
class CDACPlayerLinkableComponent {
public:
    virtual ~CDACPlayerLinkableComponent() {
        if (m_vecParentPlayerSlots.m_Size != 0) {
            if (AssertMsg_ConditionFailed(&g_PlayerLinkableAssertSite, "Assertion Failed in function %s():\n%s",
                    "CDACPlayerLinkableComponent::~CDACPlayerLinkableComponent", "m_vecParentPlayerSlots.IsEmpty()")) {
                __debugbreak();
            }
        }
    }
    CUtlVector<int32_t> m_vecParentPlayerSlots;
};
static_assert(sizeof(CDACPlayerLinkableComponent) == 0x20, "CDACPlayerLinkableComponent");

class CDACPlayerHealth : public CDACPlayerLinkableComponent {
public:
    int32_t m_nHealth;
    int32_t m_nHealableDamage;
    int64_t m_nMaximumHealth;
};
static_assert(sizeof(CDACPlayerHealth) == 0x30, "CDACPlayerHealth");

class CDACPlayerWinsLosses : public CDACPlayerLinkableComponent {
public:
    int32_t m_nWins;
    int32_t m_nLosses;
    int32_t m_nWinStreak;
    int32_t m_nLossStreak;
    uint64_t m_nStreakHistory;
};
static_assert(sizeof(CDACPlayerWinsLosses) == 0x38, "CDACPlayerWinsLosses");

class CDACPlayerLevel : public CDACPlayerLinkableComponent {
public:
    int32_t m_nLevel;
    int32_t m_nTotalExperience;
};
static_assert(sizeof(CDACPlayerLevel) == 0x28, "CDACPlayerLevel");

// 205 B CAudioEventTagListener (server.dll:0x6f0e60, client.dll:0x5e4210)
class CAudioEventTagListener : public IAnimTagListener {
public:
    uint64_t m_nListenerId;
    CUtlHashtable<UtlHashEntry16> m_TagTable;
    uint64_t m_nEventMask;
    CAudioTagRefPtr m_pEventSystemRef;
};
static_assert(offsetof(CAudioEventTagListener, m_TagTable) == 0x10, "CAudioEventTagListener::m_TagTable");
static_assert(offsetof(CAudioEventTagListener, m_pEventSystemRef) == 0x30, "CAudioEventTagListener::m_pEventSystemRef");
static_assert(sizeof(CAudioEventTagListener) == 0x38, "CAudioEventTagListener");

void* InstantiateScalarDeletingObject(int nSelect, void* pBuf) {
    switch (nSelect) {
        case 0: return ::new (pBuf) CEconTool_BackpackExpander;
        case 1: return ::new (pBuf) CEconTool_SupplyCrate;
        case 2: return ::new (pBuf) CEconTool_Subscription;
        case 3: return ::new (pBuf) CNavPrecacheInfo;
        case 4: return ::new (pBuf) CDAC_AttackRecordManager;
        case 5: return ::new (pBuf) CAnchorList;
        case 6: return ::new (pBuf) CNetworkPVSModifierEntityManager;
        case 7: return ::new (pBuf) CFriendsMenuDynamicListData;
        case 8: return ::new (pBuf) CDOTA_GlobalLight;
        case 9: return ::new (pBuf) C_DACWorldParticleManager;
        case 10: return ::new (pBuf) CRecordingList;
        case 11: return ::new (pBuf) CSteamAccountIDAttributeCollector;
        case 12: return ::new (pBuf) UnderlordBuild_t;
        case 13: return ::new (pBuf) CGameModelInfoServer;
        case 14: return ::new (pBuf) CCopyRecipientFilter;
        case 15: return ::new (pBuf) CDAC_GM_TechPrototypeA;
        case 16: return ::new (pBuf) panorama::CStylePropertyAnimationProperties;
        case 17: return ::new (pBuf) CDAC_UnitInventory;
        case 18: return ::new (pBuf) CInventoryManager;
        case 19: return ::new (pBuf) CDACInventoryManager;
        case 20: return ::new (pBuf) CEntityDataInstantiator<vphysicsupdateai_t>;
        case 21: return ::new (pBuf) CDACPlayerHealth;
        case 22: return ::new (pBuf) CDACPlayerWinsLosses;
        case 23: return ::new (pBuf) CDACPlayerLevel;
        case 24: return ::new (pBuf) CAudioEventTagListener;
    }
    return nullptr;
}
