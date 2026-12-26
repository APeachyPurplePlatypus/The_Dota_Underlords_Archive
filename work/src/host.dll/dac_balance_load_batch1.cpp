// src: str "Missing required '%s' in compiled '%s'\n" - CDACBalanceCollection<T>::LoadSet & ParseSet (host.dll Family B LTCG)
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "source2/tier0_memalloc_iface.h"
#include "source2/tier1/kv3_context.h"

extern "C" {
    __declspec(dllimport) void __cdecl RegisterStringToken(uint32_t nHash, const char* pszStr, bool bCaseSensitive, bool bStore);
    __declspec(dllimport) void __cdecl LoggingSystem_Log(int nChannel, int nSeverity, const char* pszMsg, ...);
    int32_t __cdecl UtlMemory_CalcNewAllocationCount_2a0230(int32_t nAllocationCount, int32_t nGrowSize, int32_t nNewSize, int32_t nBytesItem);
    void* __cdecl UtlMemory_Realloc_2a01b0(void* pMem, bool bReallocInPlace, size_t nNewBytes, size_t nOldBytes);
}

extern bool g_bTrackStringTokens_3a8f9c;
extern int g_nLogChannel_3b5b48;

struct CKV3MemberNameLocal {
    uint32_t m_nHash;
    const char* m_pszName;

    CKV3MemberNameLocal() : m_nHash(0), m_pszName(nullptr) {}
    CKV3MemberNameLocal(uint32_t h, const char* s) : m_nHash(h), m_pszName(s) {}
};

struct KeyValues3Local {
    KeyValues3Local* FindMember(const CKV3MemberNameLocal& name, int* pHint);
    uint32_t GetMemberCount() const;
    KeyValues3Local* GetMember(int32_t iMember) const;
    CKV3MemberNameLocal GetMemberName(int32_t iMember) const;
};

static constexpr uint32_t kExternalBufferMarker = 0x80000000u;
static constexpr uint32_t kExternalConstBufferMarker = 0x40000000u;
static constexpr uint32_t kGrowMask = 0x3fffffffu;

template <typename T>
struct CUtlMemLoad {
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    CUtlMemLoad() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & static_cast<int32_t>(kExternalBufferMarker | kExternalConstBufferMarker)) != 0;
    }

    void Grow(int32_t num = 1) {
        if ((m_nGrowSize & 0x40000000) != 0) return;
        int32_t nAllocationRequested = m_nAllocationCount + num;
        int32_t nNewAllocationCount = UtlMemory_CalcNewAllocationCount_2a0230(
            m_nAllocationCount, m_nGrowSize & static_cast<int32_t>(kGrowMask), nAllocationRequested, static_cast<int32_t>(sizeof(T)));
        if (nNewAllocationCount < nAllocationRequested) {
            if (nNewAllocationCount == 0 && (nNewAllocationCount - 1) >= nAllocationRequested) {
                --nNewAllocationCount;
            }
            while (nNewAllocationCount < nAllocationRequested) {
                nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
            }
        }
        m_pMemory = static_cast<T*>(UtlMemory_Realloc_2a01b0(
            m_pMemory, !IsExternallyAllocated(),
            static_cast<size_t>(nNewAllocationCount) * sizeof(T),
            static_cast<size_t>(m_nAllocationCount) * sizeof(T)));
        if (IsExternallyAllocated()) m_nGrowSize &= static_cast<int32_t>(kGrowMask);
        m_nAllocationCount = nNewAllocationCount;
    }
};

template <typename T>
struct CUtlVecLoad {
    int32_t m_Size;
    int32_t m_Align04;
    CUtlMemLoad<T> m_Mem;

    CUtlVecLoad() : m_Size(0), m_Mem() {}

    int32_t AddToTail(const T& src) {
        int32_t elem = m_Size;
        if (m_Size == m_Mem.m_nAllocationCount) m_Mem.Grow(1);
        ++m_Size;
        m_Mem.m_pMemory[elem] = src;
        return elem;
    }
};

struct CLargeVarBitVecLoad {
    int32_t m_numBits;
    int32_t m_numInts;
    uint32_t* m_pInts;
    uint32_t m_iBitStringStorage;
    uint32_t m_nReserved;

    CLargeVarBitVecLoad() {
        memset(this, 0, sizeof(*this));
        memset(m_pInts, 0, static_cast<size_t>(m_numInts) * sizeof(uint32_t));
    }
};

template <typename K, typename V>
struct CUtlHashMapLoad {
    struct Node_t { K m_key; V m_elem; int32_t m_iNextNode; };
    CUtlVecLoad<int32_t> m_vecHashBuckets;
    CLargeVarBitVecLoad m_bitsMigratedBuckets;
    CUtlMemLoad<Node_t> m_memNodes;
    int32_t m_iNodeFreeListHead;
    int32_t m_cElements;
    int32_t m_nMaxElement;
    int32_t m_nMinRehashedBucket;
    int32_t m_nMaxRehashedBucket;

    CUtlHashMapLoad()
        : m_vecHashBuckets(),
          m_bitsMigratedBuckets(),
          m_memNodes(),
          m_cElements(0),
          m_nMaxElement(0),
          m_nMinRehashedBucket(-1),
          m_nMaxRehashedBucket(-1) {
        m_iNodeFreeListHead = -1;
    }
};
static_assert(sizeof(CUtlHashMapLoad<uint64_t, void*>) == 0x58, "CUtlHashMapLoad size");

template <typename T>
struct CDACDataSetLoad {
    CUtlVecLoad<T*> m_vecEntries;
    CUtlHashMapLoad<uint64_t, T*> m_mapById;
    CUtlHashMapLoad<const char*, T*> m_mapByName;
    CUtlVecLoad<void*> m_vecExtra;
};
static_assert(sizeof(CDACDataSetLoad<void>) == 0xe0, "CDACDataSetLoad size");

struct CUtlStringLoad {
    char* m_pString;
    const char* Get() const { return m_pString ? m_pString : ""; }
};

struct CKeyValues3ContextLocal : public CKeyValues3Context {
    KeyValues3Local* GetRoot();
};
static_assert(sizeof(CKeyValues3ContextLocal) == 0x630, "CKeyValues3ContextLocal size");

// src: RTTI .?AVIDACGameDefinition@@
struct IDACGameDefinitionLocal {
    virtual ~IDACGameDefinitionLocal() {}
};

// src: RTTI .?AUDACItemDef@@ (host.dll vtable 0x33cc08, sizeof 0x140)
struct DACItemDefLocal : public IDACGameDefinitionLocal {
    int32_t m_nID;
    int32_t m_eType;
    const char* m_pszName;
    const char* m_pszDisplayName;
    const char* m_pszDescription;
    const char* m_pszIcon;
    const char* m_pszUnitName;
    const void* m_pUnitDef;
    int32_t m_nUnitCount;
    int32_t m_nSupportUnitCount;
    bool m_bStealable;
    KeyValues3Local* m_pKVData;
    CUtlVecLoad<float> m_vecHealthBonus;
    CUtlVecLoad<float> m_vecAttackDamage;
    CUtlVecLoad<float> m_vecAttackRange;
    CUtlVecLoad<float> m_vecBonusArmor;
    CUtlVecLoad<float> m_vecAttackSpeed;
    CUtlVecLoad<float> m_vecCooldownPercentage;
    int32_t m_nTier;
    int32_t m_nMaxAllowed;
    bool m_bCombinable;
    bool m_bRequiresAbility;
    bool m_bMeleeOnly;
    bool m_bRangedOnly;
    bool m_bDropsOnDeath;
    bool m_bHighlander;
    bool m_bAISkip;
    bool m_bAIRequiresAbility;
    bool m_bAIRequiresPassive;
    bool m_bAIIsMelee;
    bool m_bAIHasSynergyKeyword;
    bool m_bAIRequiresLowHealth;
    bool m_bAIPrefAttackSpeed;
    bool m_bAIPrefAttackDPS;
    bool m_bAIAura;
    float m_flAITierOffset;
    int32_t m_nStartingCharges;
    uint64_t m_nAISynergyKeywordId;
    CUtlVecLoad<uint32_t> m_vecHighlightKeywords;
    CUtlVecLoad<const char*> m_vecPrecache;

    DACItemDefLocal()
        : m_eType(-1),
          m_pUnitDef(nullptr),
          m_nUnitCount(0),
          m_nSupportUnitCount(0),
          m_bStealable(true),
          m_pKVData(nullptr),
          m_vecHealthBonus(),
          m_vecAttackDamage(),
          m_vecAttackRange(),
          m_vecBonusArmor(),
          m_vecAttackSpeed(),
          m_vecCooldownPercentage(),
          m_nTier(0),
          m_nMaxAllowed(-1),
          m_bCombinable(true),
          m_bRequiresAbility(false),
          m_bMeleeOnly(false),
          m_bRangedOnly(false),
          m_bDropsOnDeath(false),
          m_bHighlander(false),
          m_bAISkip(false),
          m_bAIRequiresAbility(false),
          m_bAIRequiresPassive(false),
          m_bAIIsMelee(false),
          m_bAIHasSynergyKeyword(false),
          m_bAIRequiresLowHealth(false),
          m_bAIPrefAttackSpeed(false),
          m_bAIPrefAttackDPS(false),
          m_bAIAura(false),
          m_flAITierOffset(0.0f),
          m_nStartingCharges(0),
          m_nAISynergyKeywordId(0),
          m_vecHighlightKeywords(),
          m_vecPrecache() {}
};
static_assert(sizeof(DACItemDefLocal) == 0x140, "DACItemDefLocal size");

// src: RTTI .?AUDAC_ModifierData_t@@ (host.dll vtable 0x33cc18, sizeof 0x178)
struct DAC_ModifierData_tLocal : public IDACGameDefinitionLocal {
    const char* m_pszName;
    CUtlVecLoad<uint64_t> m_vecLists[15];

    DAC_ModifierData_tLocal() : m_pszName(nullptr) {}
};
static_assert(sizeof(DAC_ModifierData_tLocal) == 0x178, "DAC_ModifierData_tLocal size");

// src: RTTI .?AUDAC_BotPersonality_t@@ (host.dll vtable 0x33cc48, sizeof 0xf8)
struct DAC_BotPersonality_tLocal : public IDACGameDefinitionLocal {
    int32_t m_nID;
    int32_t m_nHeroID;
    const char* m_pszName;
    uint16_t m_nFlags;
    uint16_t m_nSubFlags;
    int32_t m_nFlagsExt;
    int32_t m_nSortOrder;
    const char* m_pszDisplayName;
    const char* m_pszAvatar;
    bool m_bEnabled;
    int32_t m_nMinDifficulty;
    int32_t m_nMaxDifficulty;
    CUtlVecLoad<uint32_t> m_vecPreferredSynergies;
    CUtlVecLoad<uint32_t> m_vecDislikedSynergies;
    CUtlVecLoad<uint32_t> m_vecPreferredUnits;
    CUtlVecLoad<uint32_t> m_vecDislikedUnits;
    CUtlVecLoad<uint32_t> m_vecPreferredItems;
    CUtlVecLoad<uint32_t> m_vecDislikedItems;
    CUtlVecLoad<uint32_t> m_vecChatLines;
    void* m_pExtraF0;

    DAC_BotPersonality_tLocal()
        : m_nID(-1),
          m_nHeroID(-1),
          m_pszName("UNKNOWN"),
          m_nFlags(0),
          m_nSortOrder(0),
          m_pszDisplayName(nullptr),
          m_pszAvatar(nullptr),
          m_bEnabled(false),
          m_nMinDifficulty(-1),
          m_nMaxDifficulty(3),
          m_vecPreferredSynergies(),
          m_vecDislikedSynergies(),
          m_vecPreferredUnits(),
          m_vecDislikedUnits(),
          m_vecPreferredItems(),
          m_vecDislikedItems(),
          m_vecChatLines(),
          m_pExtraF0(nullptr) {}
};
static_assert(sizeof(DAC_BotPersonality_tLocal) == 0xf8, "DAC_BotPersonality_tLocal size");

template <typename T>
class CDACBalanceCollectionLocal {
public:
    CUtlStringLoad m_strName;
    CKeyValues3ContextLocal m_kv3Context;
    CDACDataSetLoad<T>* m_pSets[3];
    CDACDataSetLoad<T>* m_pActiveSet;
    CUtlVecLoad<CDACDataSetLoad<T>*> m_vecOwnedSets;

    bool ParseEntry(const char* pszName, KeyValues3Local* pSubKV, T* pEntry, CDACDataSetLoad<T>* pSet, void* pUnused6, uint64_t nCtx);
    bool ParseSet(KeyValues3Local* pKV, CDACDataSetLoad<T>* pSet, void* pUnused, uint64_t nCtx);
    bool LoadSet(int nSetIndex, const char* pszSetName, uint32_t nCtx);
    bool LoadSetWithFlag(int nSetIndex, const char* pszSetName, bool bFlag);
    bool LoadSetWithDefault(int nSetIndex, const char* pszSetName, int32_t nDefault);
};

extern "C" bool __cdecl ParseEntry_Ext(void* pSelf, const char* pszName, KeyValues3Local* pSubKV, void* pEntry, void* pSet, void* pUnused6, void* pCtx);

template <typename T>
bool CDACBalanceCollectionLocal<T>::ParseEntry(const char* pszName, KeyValues3Local* pSubKV, T* pEntry, CDACDataSetLoad<T>* pSet, void* pUnused6, uint64_t nCtx) {
    (void)pUnused6;
    return ParseEntry_Ext(this, pszName, pSubKV, pEntry, pSet, nullptr, reinterpret_cast<void*>(nCtx));
}

template <typename T>
bool CDACBalanceCollectionLocal<T>::ParseSet(KeyValues3Local* pKV, CDACDataSetLoad<T>* pSet, void* pUnused, uint64_t nCtx) {
    (void)pUnused;
    bool bSuccess = true;
    int32_t nCount = static_cast<int32_t>(pKV->GetMemberCount());
    int32_t i = 0;
    for (;;) {
        if (i == nCount) break;
        KeyValues3Local* pSubKV = pKV->GetMember(i);
        CKV3MemberNameLocal memberName = pKV->GetMemberName(i);
        void* pMem = g_pMemAlloc->Alloc(sizeof(T));
        T* pEntry = pMem ? new (pMem) T : nullptr;
        bSuccess &= ParseEntry(memberName.m_pszName, pSubKV, pEntry, pSet, nullptr, nCtx);
        ++i;
    }
    return bSuccess;
}

template <typename T>
bool CDACBalanceCollectionLocal<T>::LoadSet(int nSetIndex, const char* pszSetName, uint32_t nCtx) {
    uint32_t nHash = 0;
    if (pszSetName && pszSetName[0]) {
        nHash = MurmurHash2(pszSetName, 0x31415926u);
        if (g_bTrackStringTokens_3a8f9c) {
            RegisterStringToken(nHash, pszSetName, false, true);
        }
    }
    KeyValues3Local* pRoot = m_kv3Context.GetRoot();
    int nHint = -1;
    CKV3MemberNameLocal name = { nHash, pszSetName };
    KeyValues3Local* pKV = pRoot->FindMember(name, &nHint);
    if (!pKV) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_3b5b48, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nLogChannel_3b5b48, 2, "Missing required '%s' in compiled '%s'\n", pszSetName, m_strName.Get());
        }
        return false;
    }
    void* pMem = g_pMemAlloc->Alloc(sizeof(CDACDataSetLoad<T>));
    CDACDataSetLoad<T>* pSet = pMem ? new (pMem) CDACDataSetLoad<T> : nullptr;
    m_vecOwnedSets.AddToTail(pSet);
    uint64_t nCtxVal = static_cast<uint64_t>(nCtx);
    if (!ParseSet(pKV, pSet, nullptr, nCtxVal)) {
        return false;
    }
    m_pSets[nSetIndex] = pSet;
    return true;
}

template <typename T>
bool CDACBalanceCollectionLocal<T>::LoadSetWithFlag(int nSetIndex, const char* pszSetName, bool bFlag) {
    uint32_t nHash = 0;
    if (pszSetName && pszSetName[0]) {
        nHash = MurmurHash2(pszSetName, 0x31415926u);
        if (g_bTrackStringTokens_3a8f9c) {
            RegisterStringToken(nHash, pszSetName, false, true);
        }
    }
    KeyValues3Local* pRoot = m_kv3Context.GetRoot();
    int nHint = -1;
    if (bFlag) {
        nHint = -1;
    }
    CKV3MemberNameLocal name = { nHash, pszSetName };
    KeyValues3Local* pKV = pRoot->FindMember(name, &nHint);
    if (!pKV) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_3b5b48, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nLogChannel_3b5b48, 2, "Missing required '%s' in compiled '%s'\n", pszSetName, m_strName.Get());
        }
        return false;
    }
    void* pMem = g_pMemAlloc->Alloc(sizeof(CDACDataSetLoad<T>));
    CDACDataSetLoad<T>* pSet = pMem ? new (pMem) CDACDataSetLoad<T> : nullptr;
    m_vecOwnedSets.AddToTail(pSet);
    if (!ParseSet(pKV, pSet, nullptr, 0)) {
        return false;
    }
    m_pSets[nSetIndex] = pSet;
    return true;
}

template <typename T>
bool CDACBalanceCollectionLocal<T>::LoadSetWithDefault(int nSetIndex, const char* pszSetName, int32_t nDefault) {
    uint32_t nHash = 0;
    if (pszSetName && pszSetName[0]) {
        nHash = MurmurHash2(pszSetName, 0x31415926u);
        if (g_bTrackStringTokens_3a8f9c) {
            RegisterStringToken(nHash, pszSetName, false, true);
        }
    }
    KeyValues3Local* pRoot = m_kv3Context.GetRoot();
    int nHint = -1;
    if (nDefault) {
        nHint = -1;
    }
    CKV3MemberNameLocal name = { nHash, pszSetName };
    KeyValues3Local* pKV = pRoot->FindMember(name, &nHint);
    if (!pKV) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_3b5b48, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nLogChannel_3b5b48, 2, "Missing required '%s' in compiled '%s'\n", pszSetName, m_strName.Get());
        }
        return false;
    }
    void* pMem = g_pMemAlloc->Alloc(sizeof(CDACDataSetLoad<T>));
    CDACDataSetLoad<T>* pSet = pMem ? new (pMem) CDACDataSetLoad<T> : nullptr;
    m_vecOwnedSets.AddToTail(pSet);
    if (!ParseSet(pKV, pSet, nullptr, static_cast<uint64_t>(-1))) {
        return false;
    }
    m_pSets[nSetIndex] = pSet;
    return true;
}

// Explicit instantiations for the 3 non-inlined ParseSet families
template class CDACBalanceCollectionLocal<DACItemDefLocal>;
template class CDACBalanceCollectionLocal<DAC_ModifierData_tLocal>;
template class CDACBalanceCollectionLocal<DAC_BotPersonality_tLocal>;
