// src: str "Missing required '%s' in compiled '%s'\n" - CDACBalanceCollection<T>::LoadSet (host.dll Family B LTCG batch 2)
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

struct CKV3MemberNameB2 {
    uint32_t m_nHash;
    const char* m_pszName;

    CKV3MemberNameB2() : m_nHash(0), m_pszName(nullptr) {}
    CKV3MemberNameB2(uint32_t h, const char* s) : m_nHash(h), m_pszName(s) {}
};

struct KeyValues3B2 {
    KeyValues3B2* FindMember(const CKV3MemberNameB2& name, int* pHint);
    uint32_t GetMemberCount() const;
    KeyValues3B2* GetMember(int32_t iMember) const;
    CKV3MemberNameB2 GetMemberName(int32_t iMember) const;
};

static constexpr uint32_t kExternalBufferMarkerB2 = 0x80000000u;
static constexpr uint32_t kExternalConstBufferMarkerB2 = 0x40000000u;
static constexpr uint32_t kGrowMaskB2 = 0x3fffffffu;

template <typename T>
struct CUtlMemB2 {
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    CUtlMemB2() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & static_cast<int32_t>(kExternalBufferMarkerB2 | kExternalConstBufferMarkerB2)) != 0;
    }

    void Grow(int32_t num = 1) {
        if ((m_nGrowSize & 0x40000000) != 0) return;
        int32_t nAllocationRequested = m_nAllocationCount + num;
        int32_t nNewAllocationCount = UtlMemory_CalcNewAllocationCount_2a0230(
            m_nAllocationCount, m_nGrowSize & static_cast<int32_t>(kGrowMaskB2), nAllocationRequested, static_cast<int32_t>(sizeof(T)));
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
        if (IsExternallyAllocated()) m_nGrowSize &= static_cast<int32_t>(kGrowMaskB2);
        m_nAllocationCount = nNewAllocationCount;
    }
};

template <typename T>
struct CUtlVecB2 {
    int32_t m_Size;
    int32_t m_Align04;
    CUtlMemB2<T> m_Mem;

    CUtlVecB2() : m_Size(0), m_Mem() {}

    int32_t AddToTail(const T& src) {
        int32_t elem = m_Size;
        if (m_Size == m_Mem.m_nAllocationCount) m_Mem.Grow(1);
        ++m_Size;
        m_Mem.m_pMemory[elem] = src;
        return elem;
    }
};

struct CLargeVarBitVecB2 {
    int32_t m_numBits;
    int32_t m_numInts;
    uint32_t* m_pInts;
    uint32_t m_iBitStringStorage;
    uint32_t m_nReserved;

    CLargeVarBitVecB2() {
        memset(this, 0, sizeof(*this));
        memset(m_pInts, 0, static_cast<size_t>(m_numInts) * sizeof(uint32_t));
    }
};

template <typename K, typename V>
struct CUtlHashMapB2 {
    struct Node_t { K m_key; V m_elem; int32_t m_iNextNode; };
    CUtlVecB2<int32_t> m_vecHashBuckets;
    CLargeVarBitVecB2 m_bitsMigratedBuckets;
    CUtlMemB2<Node_t> m_memNodes;
    int32_t m_iNodeFreeListHead;
    int32_t m_cElements;
    int32_t m_nMaxElement;
    int32_t m_nMinRehashedBucket;
    int32_t m_nMaxRehashedBucket;

    CUtlHashMapB2()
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
static_assert(sizeof(CUtlHashMapB2<uint64_t, void*>) == 0x58, "CUtlHashMapB2 size");

template <typename T>
struct CDACDataSetB2 {
    CUtlVecB2<T*> m_vecEntries;
    CUtlHashMapB2<uint64_t, T*> m_mapById;
    CUtlHashMapB2<const char*, T*> m_mapByName;
    CUtlVecB2<void*> m_vecExtra;
};
static_assert(sizeof(CDACDataSetB2<void>) == 0xe0, "CDACDataSetB2 size");

struct CUtlStringB2 {
    char* m_pString;
    CUtlStringB2() : m_pString(nullptr) {}
    const char* Get() const { return m_pString ? m_pString : ""; }
};

struct CKeyValues3ContextB2 : public CKeyValues3Context {
    KeyValues3B2* GetRoot();
};
static_assert(sizeof(CKeyValues3ContextB2) == 0x630, "CKeyValues3ContextB2 size");

// src: RTTI .?AVIDACGameDefinition@@
struct IDACGameDefinitionB2 {
    virtual ~IDACGameDefinitionB2() {}
};

// src: RTTI .?AUDACPuzzleDef@@ (host.dll vtable 0x33cc28, sizeof 0xd8)
struct DACPuzzleDefB2 : public IDACGameDefinitionB2 {
    int32_t m_nPuzzleID;
    uint64_t m_nMapID;
    uint64_t m_nDifficultyFlags;
    uint64_t m_nUnlockCondition;
    CUtlStringB2 m_strName;
    CUtlVecB2<uint64_t> m_vecPlayerUnits;
    CUtlVecB2<uint64_t> m_vecActiveRules;
    CUtlVecB2<uint64_t> m_vecEnemyUnits;
    CUtlVecB2<uint64_t> m_vecBenchUnits;
    CUtlVecB2<uint64_t> m_vecItems;
    CUtlVecB2<uint64_t> m_vecRewards;
    CUtlVecB2<uint64_t> m_vecModifiers;

    DACPuzzleDefB2()
        : m_nPuzzleID(0),
          m_strName(),
          m_vecPlayerUnits(),
          m_vecActiveRules(),
          m_vecEnemyUnits(),
          m_vecBenchUnits(),
          m_vecItems(),
          m_vecRewards(),
          m_vecModifiers() {}
};
static_assert(sizeof(DACPuzzleDefB2) == 0xd8, "DACPuzzleDefB2 size");

// src: guess - balance definition constructed out-of-line by host.dll:0x1dccf0 (sizeof 0x1c8)
struct DACBalanceDef1C8B2 : public IDACGameDefinitionB2 {
    uint64_t m_nField08;
    uint64_t m_nField10;
    uint64_t m_nField18;
    CUtlVecB2<uint64_t> m_vecEntries[17];
    uint64_t m_nField1B8;
    uint64_t m_nField1C0;

    DACBalanceDef1C8B2(); // src: host.dll:0x1dccf0
};
static_assert(sizeof(DACBalanceDef1C8B2) == 0x1c8, "DACBalanceDef1C8B2 size");

// src: RTTI .?AUDACTutorialDef_State@@ (host.dll vtable 0x33cc38, sizeof 0x18)
struct DACTutorialDef_StateB2 : public IDACGameDefinitionB2 {
    int32_t m_nStateID;
    int32_t m_nFlags;
    void* m_pStateData;

    DACTutorialDef_StateB2() {}
};
static_assert(sizeof(DACTutorialDef_StateB2) == 0x18, "DACTutorialDef_StateB2 size");

// src: guess - balance definition constructed out-of-line by host.dll:0x1dce50 (sizeof 0x2f8)
struct DACBalanceDef2F8B2 : public IDACGameDefinitionB2 {
    uint64_t m_nField08;
    uint64_t m_nField10;
    uint64_t m_nField18;
    CUtlVecB2<uint64_t> m_vecEntries[30];
    uint64_t m_nField2F0;

    DACBalanceDef2F8B2(); // src: host.dll:0x1dce50
};
static_assert(sizeof(DACBalanceDef2F8B2) == 0x2f8, "DACBalanceDef2F8B2 size");

// src: RTTI .?AUDACStreetfightDef@@ (host.dll vtable 0x33cbf8, sizeof 0x78)
struct DACStreetfightDefB2 : public IDACGameDefinitionB2 {
    int32_t m_nID;
    const char* m_pszName;
    const char* m_pszDescription;
    int32_t m_nTier;
    bool m_bEnabled;
    uint64_t m_nExtra28;
    uint64_t m_nExtra30;
    uint64_t m_nExtra38;
    uint64_t m_nExtra40;
    CUtlVecB2<uint64_t> m_vecUnits;
    CUtlVecB2<uint64_t> m_vecRewards;

    DACStreetfightDefB2()
        : m_pszName(nullptr),
          m_nTier(0),
          m_bEnabled(false),
          m_vecUnits(),
          m_vecRewards() {}
};
static_assert(sizeof(DACStreetfightDefB2) == 0x78, "DACStreetfightDefB2 size");

// src: RTTI .?AUDAC_BotData_t@@ (host.dll vtable 0x33cc88, sizeof 0x88)
struct DAC_BotData_tB2 : public IDACGameDefinitionB2 {
    int32_t m_nID;
    const char* m_pszName;
    bool m_bFlag18;
    bool m_bFlag19;
    bool m_bFlag1A;
    bool m_bFlag1B;
    bool m_bFlag1C;
    int32_t m_nMinTier;
    int32_t m_nMaxTier;
    bool m_bFlag28;
    bool m_bFlag29;
    int32_t m_nMinDifficulty;
    int32_t m_nMaxDifficulty;
    bool m_bFlag34;
    CUtlVecB2<uint32_t> m_vecList38;
    CUtlVecB2<uint32_t> m_vecList50;
    CUtlVecB2<uint32_t> m_vecList68;
    void* m_pExtra80;

    DAC_BotData_tB2()
        : m_nID(0),
          m_pszName("UNKNOWN"),
          m_bFlag18(true),
          m_bFlag19(true),
          m_bFlag1A(true),
          m_bFlag1B(true),
          m_bFlag1C(true),
          m_nMinTier(-1),
          m_nMaxTier(99),
          m_bFlag28(true),
          m_bFlag29(true),
          m_nMinDifficulty(3),
          m_nMaxDifficulty(3),
          m_bFlag34(false),
          m_vecList38(),
          m_vecList50(),
          m_vecList68(),
          m_pExtra80(nullptr) {}
};
static_assert(sizeof(DAC_BotData_tB2) == 0x88, "DAC_BotData_tB2 size");

// src: RTTI .?AUDAC_BotDifficulty_t@@ (host.dll vtable 0x33cc98, sizeof 0x50)
struct DAC_BotDifficulty_tB2 : public IDACGameDefinitionB2 {
    int32_t m_nID;
    const char* m_pszName;
    CUtlVecB2<uint32_t> m_vecList18;
    CUtlVecB2<uint32_t> m_vecList30;
    void* m_pExtra48;

    DAC_BotDifficulty_tB2()
        : m_nID(-1),
          m_pszName("UNKNOWN"),
          m_vecList18(),
          m_vecList30(),
          m_pExtra48(nullptr) {}
};
static_assert(sizeof(DAC_BotDifficulty_tB2) == 0x50, "DAC_BotDifficulty_tB2 size");

template <typename T>
class CDACBalanceCollectionB2 {
public:
    CUtlStringB2 m_strName;
    CKeyValues3ContextB2 m_kv3Context;
    CDACDataSetB2<T>* m_pSets[3];
    CDACDataSetB2<T>* m_pActiveSet;
    CUtlVecB2<CDACDataSetB2<T>*> m_vecOwnedSets;

    bool ParseEntry(const char* pszName, KeyValues3B2* pSubKV, T* pEntry, CDACDataSetB2<T>* pSet, void* pUnused6, uint64_t nCtx);
    bool ParseSet(KeyValues3B2* pKV, CDACDataSetB2<T>* pSet, void* pUnused, uint64_t nCtx);
    bool LoadSet(int nSetIndex, const char* pszSetName, uint32_t nCtx);
    bool LoadSetWithFlag(int nSetIndex, const char* pszSetName, bool bFlag);
    bool LoadSetWithDefault(int nSetIndex, const char* pszSetName, int32_t nDefault);
    bool LoadSetWithDefaultNeg1(int nSetIndex, const char* pszSetName, int32_t nDefault);
};

extern "C" bool __cdecl ParseEntry_B2(void* pSelf, const char* pszName, KeyValues3B2* pSubKV, void* pEntry, void* pSet, void* pUnused6, void* pCtx);

template <typename T>
bool CDACBalanceCollectionB2<T>::ParseEntry(const char* pszName, KeyValues3B2* pSubKV, T* pEntry, CDACDataSetB2<T>* pSet, void* pUnused6, uint64_t nCtx) {
    return ParseEntry_B2(this, pszName, pSubKV, pEntry, pSet, pUnused6, reinterpret_cast<void*>(nCtx));
}

template <typename T>
bool CDACBalanceCollectionB2<T>::ParseSet(KeyValues3B2* pKV, CDACDataSetB2<T>* pSet, void* pUnused, uint64_t nCtx) {
    (void)pUnused;
    bool bSuccess = true;
    int32_t nCount = static_cast<int32_t>(pKV->GetMemberCount());
    int32_t i = 0;
    for (;;) {
        if (i == nCount) break;
        KeyValues3B2* pSubKV = pKV->GetMember(i);
        CKV3MemberNameB2 memberName = pKV->GetMemberName(i);
        void* pMem = g_pMemAlloc->Alloc(sizeof(T));
        T* pEntry = pMem ? new (pMem) T : nullptr;
        bSuccess &= ParseEntry(memberName.m_pszName, pSubKV, pEntry, pSet, nullptr, nCtx);
        ++i;
    }
    return bSuccess;
}

template <typename T>
bool CDACBalanceCollectionB2<T>::LoadSet(int nSetIndex, const char* pszSetName, uint32_t nCtx) {
    uint32_t nHash = 0;
    if (pszSetName && pszSetName[0]) {
        nHash = MurmurHash2(pszSetName, 0x31415926u);
        if (g_bTrackStringTokens_3a8f9c) {
            RegisterStringToken(nHash, pszSetName, false, true);
        }
    }
    KeyValues3B2* pRoot = m_kv3Context.GetRoot();
    int nHint = -1;
    CKV3MemberNameB2 name = { nHash, pszSetName };
    KeyValues3B2* pKV = pRoot->FindMember(name, &nHint);
    if (!pKV) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_3b5b48, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nLogChannel_3b5b48, 2, "Missing required '%s' in compiled '%s'\n", pszSetName, m_strName.Get());
        }
        return false;
    }
    void* pMem = g_pMemAlloc->Alloc(sizeof(CDACDataSetB2<T>));
    CDACDataSetB2<T>* pSet = pMem ? new (pMem) CDACDataSetB2<T> : nullptr;
    m_vecOwnedSets.AddToTail(pSet);
    uint64_t nCtxVal = static_cast<uint64_t>(nCtx);
    bool bSuccess = true;
    int32_t nCount = static_cast<int32_t>(pKV->GetMemberCount());
    for (int32_t i = 0; i < nCount; ++i) {
        KeyValues3B2* pSubKV = pKV->GetMember(i);
        CKV3MemberNameB2 memberName = pKV->GetMemberName(i);
        void* pEntryMem = g_pMemAlloc->Alloc(sizeof(T));
        T* pEntry = pEntryMem ? new (pEntryMem) T : nullptr;
        bSuccess &= ParseEntry_B2(this, memberName.m_pszName, pSubKV, pEntry, pSet, nullptr, reinterpret_cast<void*>(nCtxVal));
    }
    if (!bSuccess) {
        return false;
    }
    m_pSets[nSetIndex] = pSet;
    return true;
}

template <typename T>
bool CDACBalanceCollectionB2<T>::LoadSetWithFlag(int nSetIndex, const char* pszSetName, bool bFlag) {
    uint32_t nHash = 0;
    if (pszSetName && pszSetName[0]) {
        nHash = MurmurHash2(pszSetName, 0x31415926u);
        if (g_bTrackStringTokens_3a8f9c) {
            RegisterStringToken(nHash, pszSetName, false, true);
        }
    }
    KeyValues3B2* pRoot = m_kv3Context.GetRoot();
    int nHint = -1;
    if (bFlag) {
        nHint = -1;
    }
    CKV3MemberNameB2 name = { nHash, pszSetName };
    KeyValues3B2* pKV = pRoot->FindMember(name, &nHint);
    if (!pKV) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_3b5b48, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nLogChannel_3b5b48, 2, "Missing required '%s' in compiled '%s'\n", pszSetName, m_strName.Get());
        }
        return false;
    }
    void* pMem = g_pMemAlloc->Alloc(sizeof(CDACDataSetB2<T>));
    CDACDataSetB2<T>* pSet = pMem ? new (pMem) CDACDataSetB2<T> : nullptr;
    m_vecOwnedSets.AddToTail(pSet);
    bool bSuccess = true;
    int32_t nCount = static_cast<int32_t>(pKV->GetMemberCount());
    for (int32_t i = 0; i < nCount; ++i) {
        KeyValues3B2* pSubKV = pKV->GetMember(i);
        CKV3MemberNameB2 memberName = pKV->GetMemberName(i);
        void* pEntryMem = g_pMemAlloc->Alloc(sizeof(T));
        T* pEntry = pEntryMem ? new (pEntryMem) T : nullptr;
        bSuccess &= ParseEntry_B2(this, memberName.m_pszName, pSubKV, pEntry, pSet, nullptr, nullptr);
    }
    if (!bSuccess) {
        return false;
    }
    m_pSets[nSetIndex] = pSet;
    return true;
}

template <typename T>
bool CDACBalanceCollectionB2<T>::LoadSetWithDefault(int nSetIndex, const char* pszSetName, int32_t nDefault) {
    uint32_t nHash = 0;
    if (pszSetName && pszSetName[0]) {
        nHash = MurmurHash2(pszSetName, 0x31415926u);
        if (g_bTrackStringTokens_3a8f9c) {
            RegisterStringToken(nHash, pszSetName, false, true);
        }
    }
    KeyValues3B2* pRoot = m_kv3Context.GetRoot();
    int nHint = -1;
    if (nDefault) {
        nHint = -1;
    }
    CKV3MemberNameB2 name = { nHash, pszSetName };
    KeyValues3B2* pKV = pRoot->FindMember(name, &nHint);
    if (!pKV) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_3b5b48, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nLogChannel_3b5b48, 2, "Missing required '%s' in compiled '%s'\n", pszSetName, m_strName.Get());
        }
        return false;
    }
    void* pMem = g_pMemAlloc->Alloc(sizeof(CDACDataSetB2<T>));
    CDACDataSetB2<T>* pSet = pMem ? new (pMem) CDACDataSetB2<T> : nullptr;
    m_vecOwnedSets.AddToTail(pSet);
    bool bSuccess = true;
    int32_t nCount = static_cast<int32_t>(pKV->GetMemberCount());
    for (int32_t i = 0; i < nCount; ++i) {
        KeyValues3B2* pSubKV = pKV->GetMember(i);
        CKV3MemberNameB2 memberName = pKV->GetMemberName(i);
        void* pEntryMem = g_pMemAlloc->Alloc(sizeof(T));
        T* pEntry = pEntryMem ? new (pEntryMem) T : nullptr;
        bSuccess &= ParseEntry_B2(this, memberName.m_pszName, pSubKV, pEntry, pSet, nullptr, nullptr);
    }
    if (!bSuccess) {
        return false;
    }
    m_pSets[nSetIndex] = pSet;
    return true;
}

template <typename T>
bool CDACBalanceCollectionB2<T>::LoadSetWithDefaultNeg1(int nSetIndex, const char* pszSetName, int32_t nDefault) {
    uint32_t nHash = 0;
    if (pszSetName && pszSetName[0]) {
        nHash = MurmurHash2(pszSetName, 0x31415926u);
        if (g_bTrackStringTokens_3a8f9c) {
            RegisterStringToken(nHash, pszSetName, false, true);
        }
    }
    KeyValues3B2* pRoot = m_kv3Context.GetRoot();
    int nHint = -1;
    if (nDefault) {
        nHint = -1;
    }
    CKV3MemberNameB2 name = { nHash, pszSetName };
    KeyValues3B2* pKV = pRoot->FindMember(name, &nHint);
    if (!pKV) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel_3b5b48, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nLogChannel_3b5b48, 2, "Missing required '%s' in compiled '%s'\n", pszSetName, m_strName.Get());
        }
        return false;
    }
    void* pMem = g_pMemAlloc->Alloc(sizeof(CDACDataSetB2<T>));
    CDACDataSetB2<T>* pSet = pMem ? new (pMem) CDACDataSetB2<T> : nullptr;
    m_vecOwnedSets.AddToTail(pSet);
    bool bSuccess = true;
    int32_t nCount = static_cast<int32_t>(pKV->GetMemberCount());
    for (int32_t i = 0; i < nCount; ++i) {
        KeyValues3B2* pSubKV = pKV->GetMember(i);
        CKV3MemberNameB2 memberName = pKV->GetMemberName(i);
        void* pEntryMem = g_pMemAlloc->Alloc(sizeof(T));
        T* pEntry = pEntryMem ? new (pEntryMem) T : nullptr;
        bSuccess &= ParseEntry_B2(this, memberName.m_pszName, pSubKV, pEntry, pSet, nullptr, reinterpret_cast<void*>(static_cast<uint64_t>(-1)));
    }
    if (!bSuccess) {
        return false;
    }
    m_pSets[nSetIndex] = pSet;
    return true;
}

// Explicit instantiations for the 7 inlined Family B LoadSet functions
template class CDACBalanceCollectionB2<DACPuzzleDefB2>;
template class CDACBalanceCollectionB2<DACBalanceDef1C8B2>;
template class CDACBalanceCollectionB2<DACTutorialDef_StateB2>;
template class CDACBalanceCollectionB2<DACBalanceDef2F8B2>;
template class CDACBalanceCollectionB2<DACStreetfightDefB2>;
template class CDACBalanceCollectionB2<DAC_BotData_tB2>;
template class CDACBalanceCollectionB2<DAC_BotDifficulty_tB2>;

// Real out-of-line ParseEntry body (mirrors host.dll:0x1e11c0..0x1e2b90) so MSVC /GL keeps it
// non-inlined and dead-arg-eliminates stack arg6 (pUnused6) in place without compacting arg7 (pCtx).
extern "C" bool __cdecl ParseEntry_Pre_1c1c30(void* pSelf, const char* pszName, KeyValues3B2* pSubKV, void* pEntry);
extern "C" bool __cdecl ParseEntry_FieldB2(void* pCtx, void* pEntry, const char* pszName, KeyValues3B2* pSubKV, void* pSet, int nField);
extern "C" void __cdecl ParseEntry_LogErrB2(void* pSelf, const char* pszName, int nField);

extern "C" bool __cdecl ParseEntry_B2(void* pSelf, const char* pszName, KeyValues3B2* pSubKV, void* pEntry, void* pSet, void* pUnused6, void* pCtx) {
    (void)pUnused6;
    if (ParseEntry_Pre_1c1c30(pSelf, pszName, pSubKV, pEntry)) {
        return true;
    }
    bool bOk = true;
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 1)) { ParseEntry_LogErrB2(pSelf, pszName, 1); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 2)) { ParseEntry_LogErrB2(pSelf, pszName, 2); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 3)) { ParseEntry_LogErrB2(pSelf, pszName, 3); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 4)) { ParseEntry_LogErrB2(pSelf, pszName, 4); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 5)) { ParseEntry_LogErrB2(pSelf, pszName, 5); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 6)) { ParseEntry_LogErrB2(pSelf, pszName, 6); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 7)) { ParseEntry_LogErrB2(pSelf, pszName, 7); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 8)) { ParseEntry_LogErrB2(pSelf, pszName, 8); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 9)) { ParseEntry_LogErrB2(pSelf, pszName, 9); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 10)) { ParseEntry_LogErrB2(pSelf, pszName, 10); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 11)) { ParseEntry_LogErrB2(pSelf, pszName, 11); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 12)) { ParseEntry_LogErrB2(pSelf, pszName, 12); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 13)) { ParseEntry_LogErrB2(pSelf, pszName, 13); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 14)) { ParseEntry_LogErrB2(pSelf, pszName, 14); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 15)) { ParseEntry_LogErrB2(pSelf, pszName, 15); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 16)) { ParseEntry_LogErrB2(pSelf, pszName, 16); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 17)) { ParseEntry_LogErrB2(pSelf, pszName, 17); bOk = false; }
    if (!ParseEntry_FieldB2(pCtx, pEntry, pszName, pSubKV, pSet, 18)) { ParseEntry_LogErrB2(pSelf, pszName, 18); bOk = false; }
    return bOk;
}
