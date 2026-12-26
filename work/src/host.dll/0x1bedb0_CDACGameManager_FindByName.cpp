// src: RTTI CDACGameManager & str "scripts/*.vdacdefs" (host.dll:0x1be510..0x1c1317, 0x1c36c0)
// Source 2 CDACGameManager definition lookup & cached list accessors across all 13 .vdacdefs
// resource collections (abilities, items, modifiers, puzzles, synergies, tutorialstates, waves,
// units, streetfights, underlord_builds, bots, bots_difficulties, bots_personalities).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IMemAlloc {
public:
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Alloc(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void* Realloc(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
    virtual void Free(void* pMem, const char* pFileName, int nLine) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

inline void* operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }
inline void operator delete(void* pMem) noexcept { g_pMemAlloc->Free(pMem); }

int MurmurHash2(const void* key, size_t len, uint32_t seed, int unused);

template <class T, class I = int>
class CUtlMemory {
public:
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    T* Base() { return m_pMemory; }
    const T* Base() const { return m_pMemory; }
    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
};

template <class T, class A = CUtlMemory<T>>
class CUtlVector {
public:
    int m_Size;
    A m_Memory;

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory[i]; }
    const T& operator[](int i) const { return m_Memory[i]; }
};

static_assert(sizeof(CUtlVector<void*>) == 0x18, "CUtlVector size");

class CLargeVarBitVec {
public:
    int m_numBits;
    int m_numInts;
    uint32_t* m_pInts;
    uint32_t m_iBitStringStorage;
    uint32_t m_nReserved;

    bool IsBitSet(int bitNum) const {
        return (m_pInts[(uint32_t)bitNum >> 5] & (1u << (bitNum & 31))) != 0;
    }
};

static_assert(sizeof(CLargeVarBitVec) == 0x18, "CLargeVarBitVec size");

template <class K>
struct HashMapKeyTraits {
    static int Hash(const K& key) {
        return MurmurHash2(&key, (int)sizeof(K), 0x417, 0);
    }
    static bool Equal(const K& a, const K& b) {
        return a == b;
    }
};

template <>
struct HashMapKeyTraits<const char*> {
    static int Hash(const char* const& key) {
        return MurmurHash2(key, (int)strlen(key), 0x417, 0);
    }
    static bool Equal(const char* const& a, const char* const& b) {
        return strcmp(a, b) == 0;
    }
};

template <class K, class V>
class CUtlHashMap {
public:
    struct Node_t {
        K m_key;
        V m_elem;
        int m_iNextNode;
    };

    CUtlVector<int> m_vecHashBuckets;
    CLargeVarBitVec m_bitsMigratedBuckets;
    CUtlMemory<Node_t> m_memNodes;
    int m_iNodeFreeListHead;
    int m_cElements;
    int m_nMaxElement;
    int m_nMinRehashedBucket;
    int m_nMaxRehashedBucket;

    V& Element(int i) { return m_memNodes[i].m_elem; }
    const V& Element(int i) const { return m_memNodes[i].m_elem; }

    int Find(const K& key) const {
        if (m_cElements == 0)
            return -1;
        int hash = HashMapKeyTraits<K>::Hash(key);
        int nBuckets = m_vecHashBuckets.Count();
        int iBucket = hash & (nBuckets - 1);
        int iNode = m_vecHashBuckets[iBucket];
        while (iNode != -1) {
            if (HashMapKeyTraits<K>::Equal(key, m_memNodes[iNode].m_key))
                return iNode;
            iNode = m_memNodes[iNode].m_iNextNode;
        }
        for (nBuckets >>= 1; nBuckets >= m_nMinRehashedBucket; nBuckets >>= 1) {
            iBucket = hash & (nBuckets - 1);
            if (!m_bitsMigratedBuckets.IsBitSet(iBucket)) {
                iNode = m_vecHashBuckets[iBucket];
                while (iNode != -1) {
                    if (HashMapKeyTraits<K>::Equal(key, m_memNodes[iNode].m_key))
                        return iNode;
                    iNode = m_memNodes[iNode].m_iNextNode;
                }
            }
        }
        return -1;
    }
};

static_assert(sizeof(CUtlHashMap<uint64_t, void*>) == 0x58, "CUtlHashMap size");

template <class T, class I>
struct UtlRBTreeNode_t {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
    T m_Data;
};

template <class T, class I = uint16_t>
class CUtlRBTree {
public:
    typedef bool (*LessFunc_t)(const T&, const T&);

    LessFunc_t m_LessFunc;
    CUtlMemory<UtlRBTreeNode_t<T, I>, I> m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    I m_LastAlloc;
    UtlRBTreeNode_t<T, I>* m_pElements;
};

static_assert(sizeof(CUtlRBTree<void*, uint16_t>) == 0x28, "CUtlRBTree size");

template <class T>
struct CDACDataSet {
    CUtlVector<T*> m_vecEntries;
    CUtlHashMap<uint64_t, T*> m_mapById;
    CUtlHashMap<const char*, T*> m_mapByName;
    CUtlVector<void*> m_vecExtra;
};

static_assert(sizeof(CDACDataSet<void>) == 0xe0, "CDACDataSet size");
static_assert(offsetof(CDACDataSet<void>, m_mapById) == 0x18, "m_mapById offset");
static_assert(offsetof(CDACDataSet<void>, m_mapByName) == 0x70, "m_mapByName offset");

struct CUtlString {
    char* m_pString;
};

struct KeyValues3 {
    uint64_t m_nTypeAndMeta;
    uint64_t m_nValue;
};

struct CKV3InlineCluster {
    void* m_pContext;
    uint64_t m_nUsedMask;
    KeyValues3 m_Values[63];
    CKV3InlineCluster* m_pNext;
    CKV3InlineCluster* m_pPrev;
};

struct CUtlBufferStorage {
    void* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
    int m_nGet;
    int m_nPut;
    uint8_t m_nError;
    uint8_t m_nFlags;
    uint8_t m_nReserved;
    int m_nTab;
    int m_nMaxPut;
    int m_nOffset;
    void* m_pGetOverflowFunc;
    void* m_pPutOverflowFunc;
    int m_nBytesWritten;
    int m_nBufferFlags;
};

static_assert(sizeof(CUtlBufferStorage) == 0x40, "CUtlBufferStorage size");

template <class T, int N>
struct CUtlMemoryFixedGrowable {
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
    T m_pFixedMemory[N];
};

struct CKV3SymbolTable {
    void* m_pFirst;
    void* m_pBuckets;
    int m_nBucketCount;
    int m_nCount;
    int m_nReserved;
    int m_nGrowthStep;
    bool m_bFlag;
    void* m_pFreeHead;
    void* m_pFreeTail;
};

static_assert(sizeof(CKV3SymbolTable) == 0x38, "CKV3SymbolTable size");

struct CUtlBlockMemoryStorage {
    int m_nBlockShift;
    int m_nBlockMask;
    int m_nPageShift;
    int m_nPageMask;
    int m_nReserved;
    void* m_pBlocks;
    int m_nBlockAllocationCount;
    int m_nBlockGrowSize;
    int m_nBlockSize;
};

static_assert(sizeof(CUtlBlockMemoryStorage) == 0x30, "CUtlBlockMemoryStorage size");

struct CKV3ContextTail {
    bool m_bHasBinaryBlob;
    void* m_pBinaryBlobBase;
    void* m_pBinaryBlobEnd;
    void* m_pStringTableBase;
    void* m_pStringTableEnd;
    void* m_pErrorContext;
    void* m_pCustomAllocator;
    void* m_pSchemaBinding;
    void* m_pSchemaContext;
    void* m_pUserData;
    void* m_pFormatInfo;
    void* m_pDebugName;
    void* m_pParentContext;
    void* m_pRootValue;
    void* m_pAuxStorage;
};

static_assert(sizeof(CKV3ContextTail) == 0x78, "CKV3ContextTail size");

struct CKeyValues3Context {
    CKeyValues3Context* m_pRootContext;                  // +0x000
    CUtlBufferStorage m_BinaryData;                      // +0x008..+0x047
    CKV3InlineCluster m_InlineCluster;                   // +0x048..+0x457
    int m_nClusterCount;                                 // +0x458
    CUtlMemoryFixedGrowable<void*, 8> m_vecClusters;     // +0x460..+0x4af
    CKV3InlineCluster* m_pActiveCluster;                 // +0x4b0
    int m_nTableCount;                                   // +0x4b8
    CUtlMemoryFixedGrowable<void*, 4> m_vecTables;       // +0x4c0..+0x4ef
    void* m_pActiveTable;                                // +0x4f0
    int m_nArrayCount;                                   // +0x4f8
    CUtlMemoryFixedGrowable<void*, 4> m_vecArrays;       // +0x500..+0x52f
    CKV3SymbolTable m_SymbolTable;                       // +0x530..+0x567
    int m_nRawDataCount;                                 // +0x568
    void* m_pRawDataHead;                                // +0x570
    void* m_pRawDataTail;                                // +0x578
    void* m_pAllocator;                                  // +0x580
    CUtlBlockMemoryStorage m_StringPool;                 // +0x588..+0x5b7
    CKV3ContextTail m_Tail;                              // +0x5b8..+0x62f
};

static_assert(sizeof(CKeyValues3Context) == 0x630, "CKeyValues3Context size");

template <class T>
class CDACBalanceCollection {
public:
    CUtlString m_strName;                                // +0x000
    CKeyValues3Context m_kv3Context;                     // +0x008..+0x637
    CDACDataSet<T>* m_pSets[3];                          // +0x638..+0x64f
    CDACDataSet<T>* m_pActiveSet;                        // +0x650
    CUtlVector<CDACDataSet<T>*> m_vecOwnedSets;          // +0x658..+0x66f
    CUtlVector<CDACBalanceCollection<T>*> m_vecSources;  // +0x670..+0x687

    CUtlVector<T*> GetAllEntries() const;

    T* FindByName(const char* pszName) const {
        if (!m_pActiveSet)
            return nullptr;
        int idx = m_pActiveSet->m_mapByName.Find(pszName);
        if (idx == -1)
            return nullptr;
        return m_pActiveSet->m_mapByName.Element(idx);
    }

    T* FindByID(uint64_t nId) const {
        if (!m_pActiveSet)
            return nullptr;
        int idx = m_pActiveSet->m_mapById.Find(nId);
        if (idx == -1)
            return nullptr;
        return m_pActiveSet->m_mapById.Element(idx);
    }
};

static_assert(sizeof(CDACBalanceCollection<void>) == 0x688, "CDACBalanceCollection size");
static_assert(offsetof(CDACBalanceCollection<void>, m_pActiveSet) == 0x650, "m_pActiveSet offset");

template <class T>
struct CDACResourceBinding {
    CDACBalanceCollection<T>* m_pData;
};

struct DAC_AbilityData_t;
struct DAC_ItemData_t;
struct DAC_ModifierData_t;
struct DAC_PuzzleData_t;
struct DAC_SynergyData_t;
struct DAC_TutorialStateData_t;
struct DAC_WaveData_t;
struct DAC_UnitData_t;
struct DAC_StreetFightData_t;
struct DAC_UnderlordBuildData_t;
struct DAC_BotData_t;
struct DAC_BotDifficultyData_t;
struct DAC_BotPersonalityData_t;
class CDACResourceTypeManager;

struct CDACCachedEntryLists {
    CUtlVector<DAC_AbilityData_t*>* m_pAbilities;                // +0x00
    CUtlVector<DAC_ItemData_t*>* m_pItems;                       // +0x08
    CUtlVector<DAC_ModifierData_t*>* m_pModifiers;               // +0x10
    CUtlVector<DAC_PuzzleData_t*>* m_pPuzzles;                   // +0x18
    CUtlVector<DAC_SynergyData_t*>* m_pSynergies;                // +0x20
    CUtlVector<DAC_TutorialStateData_t*>* m_pTutorialStates;     // +0x28
    CUtlVector<DAC_WaveData_t*>* m_pWaves;                       // +0x30
    CUtlVector<DAC_UnitData_t*>* m_pUnits;                       // +0x38
    CUtlVector<DAC_StreetFightData_t*>* m_pStreetFights;         // +0x40
    CUtlVector<DAC_UnderlordBuildData_t*>* m_pUnderlordBuilds;   // +0x48
    CUtlVector<DAC_BotData_t*>* m_pBots;                         // +0x50
    CUtlVector<DAC_BotDifficultyData_t*>* m_pBotDifficulties;    // +0x58
    CUtlVector<DAC_BotPersonalityData_t*>* m_pBotPersonalities;  // +0x60
};

static_assert(sizeof(CDACCachedEntryLists) == 0x68, "CDACCachedEntryLists size");

class IAppSystem {
public:
    virtual bool Connect(void* pFactory) = 0;
    virtual void Disconnect() = 0;
};

class IDACGameManager : public IAppSystem {
public:
    class IChangeHandler;
};

template <class IInterface, int N = 0>
class CGameAppSystem : public IInterface {
public:
    CUtlVector<void*> m_vecRegisteredSystems;            // +0x08..+0x1f
    int m_nConnectCount;                                 // +0x20
};

static_assert(sizeof(CGameAppSystem<IDACGameManager, 0>) == 0x28, "CGameAppSystem size");

class CDACGameManager : public CGameAppSystem<IDACGameManager, 0> {
public:
    CUtlRBTree<IDACGameManager::IChangeHandler*, uint16_t> m_ChangeHandlers; // +0x28..+0x4f
    int m_nServerDefinitionSet;                                              // +0x50
    int m_nClientDefinitionSet;                                              // +0x54
    bool m_bServerActive;                                                    // +0x58
    CDACResourceTypeManager* m_pResourceTypeManager;                         // +0x60
    CDACCachedEntryLists* m_pCachedLists;                                    // +0x68
    CDACResourceBinding<DAC_AbilityData_t>* m_hAbilities;                    // +0x70
    CDACResourceBinding<DAC_ItemData_t>* m_hItems;                           // +0x78
    CDACResourceBinding<DAC_ModifierData_t>* m_hModifiers;                   // +0x80
    CDACResourceBinding<DAC_PuzzleData_t>* m_hPuzzles;                       // +0x88
    CDACResourceBinding<DAC_SynergyData_t>* m_hSynergies;                    // +0x90
    CDACResourceBinding<DAC_TutorialStateData_t>* m_hTutorialStates;         // +0x98
    CDACResourceBinding<DAC_WaveData_t>* m_hWaves;                           // +0xa0
    CDACResourceBinding<DAC_UnitData_t>* m_hUnits;                           // +0xa8
    CDACResourceBinding<DAC_StreetFightData_t>* m_hStreetFights;             // +0xb0
    CDACResourceBinding<DAC_UnderlordBuildData_t>* m_hUnderlordBuilds;       // +0xb8
    CDACResourceBinding<DAC_BotData_t>* m_hBots;                             // +0xc0
    CDACResourceBinding<DAC_BotDifficultyData_t>* m_hBotDifficulties;        // +0xc8
    CDACResourceBinding<DAC_BotPersonalityData_t>* m_hBotPersonalities;      // +0xd0

    // Cached entry list getters (13x)
    virtual CUtlVector<DAC_AbilityData_t*>* GetAbilities();
    virtual CUtlVector<DAC_ItemData_t*>* GetItems();
    virtual CUtlVector<DAC_ModifierData_t*>* GetModifiers();
    virtual CUtlVector<DAC_PuzzleData_t*>* GetPuzzles();
    virtual CUtlVector<DAC_SynergyData_t*>* GetSynergies();
    virtual CUtlVector<DAC_TutorialStateData_t*>* GetTutorialStates();
    virtual CUtlVector<DAC_WaveData_t*>* GetWaves();
    virtual CUtlVector<DAC_UnitData_t*>* GetUnits();
    virtual CUtlVector<DAC_StreetFightData_t*>* GetStreetFights();
    virtual CUtlVector<DAC_UnderlordBuildData_t*>* GetUnderlordBuilds();
    virtual CUtlVector<DAC_BotData_t*>* GetBots();
    virtual CUtlVector<DAC_BotDifficultyData_t*>* GetBotDifficulties();
    virtual CUtlVector<DAC_BotPersonalityData_t*>* GetBotPersonalities();

    // Find*ByID lookups (13x + UnderlordBuild composite key)
    virtual DAC_AbilityData_t* FindAbilityByID(uint32_t nId);
    virtual DAC_ItemData_t* FindItemByID(uint32_t nId);
    virtual DAC_ModifierData_t* FindModifierByID(uint32_t nId);
    virtual DAC_PuzzleData_t* FindPuzzleByID(uint32_t nId);
    virtual DAC_SynergyData_t* FindSynergyByID(int nId);
    virtual DAC_TutorialStateData_t* FindTutorialStateByID(uint32_t nId);
    virtual DAC_WaveData_t* FindWaveByID(int nId);
    virtual DAC_UnitData_t* FindUnitByID(int nId);
    virtual DAC_StreetFightData_t* FindStreetFightByID(uint32_t nId);
    virtual DAC_UnderlordBuildData_t* FindUnderlordBuildByID(uint64_t nId);
    virtual DAC_UnderlordBuildData_t* FindUnderlordBuild(uint8_t nUnderlordId, uint32_t nBuildId);
    virtual DAC_BotData_t* FindBotByID(int nId);
    virtual DAC_BotDifficultyData_t* FindBotDifficultyByID(int nId);
    virtual DAC_BotPersonalityData_t* FindBotPersonalityByID(int nId);

    // Find*ByName lookups (13x)
    virtual DAC_AbilityData_t* FindAbilityByName(const char* pszName);
    virtual DAC_ItemData_t* FindItemByName(const char* pszName);
    virtual DAC_ModifierData_t* FindModifierByName(const char* pszName);
    virtual DAC_PuzzleData_t* FindPuzzleByName(const char* pszName);
    virtual DAC_SynergyData_t* FindSynergyByName(const char* pszName);
    virtual DAC_TutorialStateData_t* FindTutorialStateByName(const char* pszName);
    virtual DAC_WaveData_t* FindWaveByName(const char* pszName);
    virtual DAC_UnitData_t* FindUnitByName(const char* pszName);
    virtual DAC_StreetFightData_t* FindStreetFightByName(const char* pszName);
    virtual DAC_UnderlordBuildData_t* FindUnderlordBuildByName(const char* pszName);
    virtual DAC_BotData_t* FindBotByName(const char* pszName);
    virtual DAC_BotDifficultyData_t* FindBotDifficultyByName(const char* pszName);
    virtual DAC_BotPersonalityData_t* FindBotPersonalityByName(const char* pszName);
};

static_assert(offsetof(CDACGameManager, m_ChangeHandlers) == 0x28, "m_ChangeHandlers offset");
static_assert(offsetof(CDACGameManager, m_nServerDefinitionSet) == 0x50, "m_nServerDefinitionSet offset");
static_assert(offsetof(CDACGameManager, m_bServerActive) == 0x58, "m_bServerActive offset");
static_assert(offsetof(CDACGameManager, m_pResourceTypeManager) == 0x60, "m_pResourceTypeManager offset");
static_assert(offsetof(CDACGameManager, m_pCachedLists) == 0x68, "m_pCachedLists offset");
static_assert(offsetof(CDACGameManager, m_hAbilities) == 0x70, "m_hAbilities offset");
static_assert(offsetof(CDACGameManager, m_hBotPersonalities) == 0xd0, "m_hBotPersonalities offset");

#define IMPLEMENT_DAC_GET_LIST(MethodName, DataType, CacheField, HandleField) \
CUtlVector<DataType*>* CDACGameManager::MethodName() { \
    CUtlVector<DataType*>*& pList = m_pCachedLists->CacheField; \
    if (!pList) { \
        CDACBalanceCollection<DataType>* pCol = HandleField ? HandleField->m_pData : nullptr; \
        pList = new CUtlVector<DataType*>(pCol->GetAllEntries()); \
    } \
    return pList; \
}

IMPLEMENT_DAC_GET_LIST(GetAbilities,        DAC_AbilityData_t,        m_pAbilities,        m_hAbilities)
IMPLEMENT_DAC_GET_LIST(GetItems,            DAC_ItemData_t,           m_pItems,            m_hItems)
IMPLEMENT_DAC_GET_LIST(GetModifiers,        DAC_ModifierData_t,       m_pModifiers,        m_hModifiers)
IMPLEMENT_DAC_GET_LIST(GetPuzzles,          DAC_PuzzleData_t,         m_pPuzzles,          m_hPuzzles)
IMPLEMENT_DAC_GET_LIST(GetSynergies,        DAC_SynergyData_t,        m_pSynergies,        m_hSynergies)
IMPLEMENT_DAC_GET_LIST(GetTutorialStates,   DAC_TutorialStateData_t,  m_pTutorialStates,   m_hTutorialStates)
IMPLEMENT_DAC_GET_LIST(GetWaves,            DAC_WaveData_t,           m_pWaves,            m_hWaves)
IMPLEMENT_DAC_GET_LIST(GetUnits,            DAC_UnitData_t,           m_pUnits,            m_hUnits)
IMPLEMENT_DAC_GET_LIST(GetStreetFights,     DAC_StreetFightData_t,    m_pStreetFights,     m_hStreetFights)
IMPLEMENT_DAC_GET_LIST(GetUnderlordBuilds,  DAC_UnderlordBuildData_t, m_pUnderlordBuilds,  m_hUnderlordBuilds)
IMPLEMENT_DAC_GET_LIST(GetBots,             DAC_BotData_t,            m_pBots,             m_hBots)
IMPLEMENT_DAC_GET_LIST(GetBotDifficulties,  DAC_BotDifficultyData_t,  m_pBotDifficulties,  m_hBotDifficulties)
IMPLEMENT_DAC_GET_LIST(GetBotPersonalities, DAC_BotPersonalityData_t, m_pBotPersonalities, m_hBotPersonalities)

#define IMPLEMENT_DAC_FIND_BY_ID_U32(MethodName, DataType, HandleField) \
DataType* CDACGameManager::MethodName(uint32_t nId) { \
    uint64_t nKey = nId; \
    CDACBalanceCollection<DataType>* pCol = HandleField ? HandleField->m_pData : nullptr; \
    return pCol->FindByID(nKey); \
}

#define IMPLEMENT_DAC_FIND_BY_ID_I32(MethodName, DataType, HandleField) \
DataType* CDACGameManager::MethodName(int nId) { \
    CDACBalanceCollection<DataType>* pCol = HandleField ? HandleField->m_pData : nullptr; \
    return pCol->FindByID(nId); \
}

#define IMPLEMENT_DAC_FIND_BY_ID_NONE(MethodName, DataType, HandleField) \
DataType* CDACGameManager::MethodName(uint32_t) { \
    CDACBalanceCollection<DataType>* pCol = HandleField ? HandleField->m_pData : nullptr; \
    return pCol->FindByID(0); \
}

IMPLEMENT_DAC_FIND_BY_ID_U32(FindAbilityByID,         DAC_AbilityData_t,        m_hAbilities)
IMPLEMENT_DAC_FIND_BY_ID_U32(FindItemByID,            DAC_ItemData_t,           m_hItems)
IMPLEMENT_DAC_FIND_BY_ID_NONE(FindModifierByID,       DAC_ModifierData_t,       m_hModifiers)
IMPLEMENT_DAC_FIND_BY_ID_U32(FindPuzzleByID,          DAC_PuzzleData_t,         m_hPuzzles)
IMPLEMENT_DAC_FIND_BY_ID_I32(FindSynergyByID,         DAC_SynergyData_t,        m_hSynergies)
IMPLEMENT_DAC_FIND_BY_ID_NONE(FindTutorialStateByID,  DAC_TutorialStateData_t,  m_hTutorialStates)
IMPLEMENT_DAC_FIND_BY_ID_I32(FindWaveByID,            DAC_WaveData_t,           m_hWaves)
IMPLEMENT_DAC_FIND_BY_ID_I32(FindUnitByID,            DAC_UnitData_t,           m_hUnits)
IMPLEMENT_DAC_FIND_BY_ID_U32(FindStreetFightByID,     DAC_StreetFightData_t,    m_hStreetFights)
IMPLEMENT_DAC_FIND_BY_ID_I32(FindBotByID,             DAC_BotData_t,            m_hBots)
IMPLEMENT_DAC_FIND_BY_ID_I32(FindBotDifficultyByID,   DAC_BotDifficultyData_t,  m_hBotDifficulties)
IMPLEMENT_DAC_FIND_BY_ID_I32(FindBotPersonalityByID,  DAC_BotPersonalityData_t, m_hBotPersonalities)

DAC_UnderlordBuildData_t* CDACGameManager::FindUnderlordBuildByID(uint64_t nId) {
    CDACBalanceCollection<DAC_UnderlordBuildData_t>* pCol = m_hUnderlordBuilds ? m_hUnderlordBuilds->m_pData : nullptr;
    return pCol->FindByID(nId);
}

DAC_UnderlordBuildData_t* CDACGameManager::FindUnderlordBuild(uint8_t nUnderlordId, uint32_t nBuildId) {
    uint64_t nKey = ((uint64_t)nBuildId << 32) | nUnderlordId;
    CDACBalanceCollection<DAC_UnderlordBuildData_t>* pCol = m_hUnderlordBuilds ? m_hUnderlordBuilds->m_pData : nullptr;
    return pCol->FindByID(nKey);
}

#define IMPLEMENT_DAC_FIND_BY_NAME(MethodName, DataType, HandleField) \
DataType* CDACGameManager::MethodName(const char* pszName) { \
    CDACBalanceCollection<DataType>* pCol = HandleField ? HandleField->m_pData : nullptr; \
    return pCol->FindByName(pszName); \
}

IMPLEMENT_DAC_FIND_BY_NAME(FindAbilityByName,         DAC_AbilityData_t,        m_hAbilities)
IMPLEMENT_DAC_FIND_BY_NAME(FindItemByName,            DAC_ItemData_t,           m_hItems)
IMPLEMENT_DAC_FIND_BY_NAME(FindModifierByName,        DAC_ModifierData_t,       m_hModifiers)
IMPLEMENT_DAC_FIND_BY_NAME(FindPuzzleByName,          DAC_PuzzleData_t,         m_hPuzzles)
IMPLEMENT_DAC_FIND_BY_NAME(FindSynergyByName,         DAC_SynergyData_t,        m_hSynergies)
IMPLEMENT_DAC_FIND_BY_NAME(FindTutorialStateByName,   DAC_TutorialStateData_t,  m_hTutorialStates)
IMPLEMENT_DAC_FIND_BY_NAME(FindWaveByName,            DAC_WaveData_t,           m_hWaves)
IMPLEMENT_DAC_FIND_BY_NAME(FindUnitByName,            DAC_UnitData_t,           m_hUnits)
IMPLEMENT_DAC_FIND_BY_NAME(FindStreetFightByName,     DAC_StreetFightData_t,    m_hStreetFights)
IMPLEMENT_DAC_FIND_BY_NAME(FindUnderlordBuildByName,  DAC_UnderlordBuildData_t, m_hUnderlordBuilds)
IMPLEMENT_DAC_FIND_BY_NAME(FindBotByName,             DAC_BotData_t,            m_hBots)
IMPLEMENT_DAC_FIND_BY_NAME(FindBotDifficultyByName,   DAC_BotDifficultyData_t,  m_hBotDifficulties)
IMPLEMENT_DAC_FIND_BY_NAME(FindBotPersonalityByName,  DAC_BotPersonalityData_t, m_hBotPersonalities)
