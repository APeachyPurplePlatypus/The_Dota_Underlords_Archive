// src: server.dll Multi-Container Destructors Wave 31 (4 canonical 14.29.30148 funcs = 5,232 B):
//      0x9ed750 CNavBucketVectorSet::~CNavBucketVectorSet (938 B)
//      0x2deca0 CDACPlayerBotData::~CDACPlayerBotData (1,636 B)
//      0x1d7ba0 CDACGameModeImpl::~CDACGameModeImpl (667 B)
//      0x2981c0 CEconItemSchema::~CEconItemSchema (1,991 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

// ============================================================================
// Exact Source 2 CUtlMemoryFixedGrowable bitfield representation (Wave 27 unlock)
// ============================================================================
template <typename T>
class CUtlMemoryBitfield {
public:
    ~CUtlMemoryBitfield() {
        Purge();
    }

    void Purge() {
        if ((m_nRawGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    T* m_pMemory;
    int32_t m_nAllocationCount;
    union {
        int32_t m_nRawGrowSize;
        struct {
            uint32_t m_nGrowSize : 30;
            uint32_t m_bExternalBuffer : 1;
            uint32_t m_bConstBuffer : 1;
        };
    };
};

template <typename T, size_t MAX_SIZE>
class CUtlMemoryFixedGrowableBF : public CUtlMemoryBitfield<T> {
public:
    void Purge() {
        T* pFixed = reinterpret_cast<T*>(m_aFixedMemory);
        if (this->m_nAllocationCount >= 0 && this->m_pMemory != pFixed) {
            if (this->m_pMemory && (this->m_nRawGrowSize & 0xC0000000) == 0) {
                g_pMemAlloc->Free(this->m_pMemory);
            }
            this->m_pMemory = pFixed;
            this->m_nAllocationCount = static_cast<int32_t>(MAX_SIZE);
            this->m_bConstBuffer = 1;
            this->m_bExternalBuffer = 0;
        }
    }

    alignas(T) uint8_t m_aFixedMemory[MAX_SIZE * sizeof(T)];
};

template <typename T, size_t MAX_SIZE>
class CUtlVectorFixedGrowableBF {
public:
    ~CUtlVectorFixedGrowableBF() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int32_t m_Size;
    CUtlMemoryFixedGrowableBF<T, MAX_SIZE> m_Memory;
};

// ============================================================================
// 1. server.dll:0x9ed750 (938 B) — CNavBucketVectorSet::~CNavBucketVectorSet
// ============================================================================
class CNavBucketVectorSet {
public:
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer0; // +0x000..+0x0d7
    uint64_t m_aLayer0State[(0x198 - 0x0d8) / 8];          // +0x0d8..+0x197
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer1; // +0x198..+0x26f
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer2; // +0x270..+0x347
    uint64_t m_aLayer2State[(0x408 - 0x348) / 8];          // +0x348..+0x407
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer3; // +0x408..+0x4df
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer4; // +0x4e0..+0x5b7
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer5; // +0x5b8..+0x68f

    ~CNavBucketVectorSet();
};
static_assert(offsetof(CNavBucketVectorSet, m_vecLayer0) == 0x000, "m_vecLayer0");
static_assert(offsetof(CNavBucketVectorSet, m_vecLayer1) == 0x198, "m_vecLayer1");
static_assert(offsetof(CNavBucketVectorSet, m_vecLayer2) == 0x270, "m_vecLayer2");
static_assert(offsetof(CNavBucketVectorSet, m_vecLayer3) == 0x408, "m_vecLayer3");
static_assert(offsetof(CNavBucketVectorSet, m_vecLayer4) == 0x4e0, "m_vecLayer4");
static_assert(offsetof(CNavBucketVectorSet, m_vecLayer5) == 0x5b8, "m_vecLayer5");

CNavBucketVectorSet::~CNavBucketVectorSet() {}

// ============================================================================
// 2. server.dll:0x2deca0 (1,636 B) — CDACPlayerBotData::~CDACPlayerBotData
// ============================================================================
class IDACPlayerBot {
public:
    virtual ~IDACPlayerBot() {}
};

class CBotUtlString {
public:
    void Purge(); // src: server.dll:0xbdd1b0
    ~CBotUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    char* m_pString;
};
static_assert(sizeof(CBotUtlString) == 8, "CBotUtlString");

class CBotDecisionHistory {
public:
    ~CBotDecisionHistory(); // src: server.dll:0x2d7540
    uint64_t m_aHistoryFields[11];
};
static_assert(sizeof(CBotDecisionHistory) == 0x58, "CBotDecisionHistory");

class CDACPlayerBotData {
public:
    IDACPlayerBot m_BotInterface;                  // +0x000
    uint64_t m_aBotContext[2];                     // +0x008..+0x017
    CBotUtlString m_strBotName;                    // +0x018
    uint64_t m_aBotConfig[3];                      // +0x020..+0x037
    CUtlVector<uint64_t> m_vecBenchUnits;          // +0x038
    CUtlVector<uint64_t> m_vecBoardUnits;          // +0x050
    CUtlVector<uint64_t> m_vecShopOffers;          // +0x068
    CBotDecisionHistory m_History;                 // +0x080..+0x0d7
    CUtlVector<uint64_t> m_vecCandidateBuilds;     // +0x0d8..+0x0ef
    uint64_t m_aBotScoring[(0x168 - 0x0f0) / 8];   // +0x0f0..+0x167
    CUtlVector<uint64_t> m_vecSynergyTargets;      // +0x168
    CUtlVector<uint64_t> m_vecItemAssignments;     // +0x180
    CUtlVector<uint64_t> m_vecPositionScores;      // +0x198..+0x1af
    uint64_t m_aBotTiming[(0x1d0 - 0x1b0) / 8];    // +0x1b0..+0x1cf
    CUtlVector<uint64_t> m_vecUpgradePlan;         // +0x1d0
    CUtlVector<uint64_t> m_vecSellPlan;            // +0x1e8
    CUtlVector<CBotUtlString> m_vecDebugTags;      // +0x200..+0x217
    uint64_t m_nBotSlotId;                         // +0x218
    CUtlVector<uint64_t> m_vecEconomyLog;          // +0x220..+0x237
    uint64_t m_aBotEconomy[(0x250 - 0x238) / 8];   // +0x238..+0x24f
    CUtlVector<uint64_t> m_vecRoundSnapshots;      // +0x250
    CUtlVector<uint64_t> m_vecThreatScores;        // +0x268
    CUtlVector<uint64_t> m_vecCombatMetrics;       // +0x280

    ~CDACPlayerBotData();
};
static_assert(offsetof(CDACPlayerBotData, m_strBotName) == 0x018, "m_strBotName");
static_assert(offsetof(CDACPlayerBotData, m_vecBenchUnits) == 0x038, "m_vecBenchUnits");
static_assert(offsetof(CDACPlayerBotData, m_History) == 0x080, "m_History");
static_assert(offsetof(CDACPlayerBotData, m_vecCandidateBuilds) == 0x0d8, "m_vecCandidateBuilds");
static_assert(offsetof(CDACPlayerBotData, m_vecSynergyTargets) == 0x168, "m_vecSynergyTargets");
static_assert(offsetof(CDACPlayerBotData, m_vecUpgradePlan) == 0x1d0, "m_vecUpgradePlan");
static_assert(offsetof(CDACPlayerBotData, m_vecDebugTags) == 0x200, "m_vecDebugTags");
static_assert(offsetof(CDACPlayerBotData, m_vecEconomyLog) == 0x220, "m_vecEconomyLog");
static_assert(offsetof(CDACPlayerBotData, m_vecRoundSnapshots) == 0x250, "m_vecRoundSnapshots");
static_assert(offsetof(CDACPlayerBotData, m_vecCombatMetrics) == 0x280, "m_vecCombatMetrics");

CDACPlayerBotData::~CDACPlayerBotData() {}

// ============================================================================
// 3. server.dll:0x1d7ba0 (667 B) — CDACGameModeImpl::~CDACGameModeImpl
// ============================================================================
class CDACGameMode {
public:
    virtual ~CDACGameMode() {}
};

class CDACModeHashMapLarge {
public:
    ~CDACModeHashMapLarge(); // src: server.dll:0x1dd410
    uint64_t m_aHashStorage[11];
};
static_assert(sizeof(CDACModeHashMapLarge) == 0x58, "CDACModeHashMapLarge");

class CDACModeRBTree {
public:
    void RemoveAll(); // src: server.dll:0x1f7310
    void Purge() {
        RemoveAll();
        m_FirstFree = -1;
        m_Elements.Purge();
        m_LastAlloc = m_Elements.InvalidIterator();
    }
    ~CDACModeRBTree() {
        Purge();
    }

    uint64_t m_LessFunc;                      // +0x00
    CUtlMemory<uint8_t, int> m_Elements;      // +0x08..+0x17
    int32_t m_Root;                           // +0x18
    int32_t m_NumElements;                    // +0x1c
    int32_t m_FirstFree;                      // +0x20
    CUtlMemory<uint8_t, int>::Iterator_t m_LastAlloc; // +0x24
    void* m_pElements;                        // +0x28
};
static_assert(offsetof(CDACModeRBTree, m_Elements) == 0x08, "m_Elements");
static_assert(offsetof(CDACModeRBTree, m_FirstFree) == 0x20, "m_FirstFree");
static_assert(offsetof(CDACModeRBTree, m_LastAlloc) == 0x24, "m_LastAlloc");

class CDACGameModeImpl {
public:
    CDACGameMode m_ModeInterface;           // +0x000
    uint64_t m_aModeContext[2];             // +0x008..+0x017
    CUtlVector<uint64_t> m_vecModeRules;    // +0x018..+0x02f
    CDACModeHashMapLarge m_mapUnits;        // +0x030..+0x087
    uint64_t m_aModeSpacing[2];             // +0x088..+0x097
    CDACModeHashMapLarge m_mapItems;        // +0x098..+0x0ef
    CDACModeHashMapLarge m_mapAlliances;    // +0x0f0..+0x147
    CDACModeHashMapLarge m_mapUnderlords;   // +0x148..+0x19f
    CDACModeHashMapLarge m_mapTalents;      // +0x1a0..+0x1f7
    uint64_t m_nModeFlags;                  // +0x1f8..+0x1ff
    CUtlVector<uint64_t> m_vecRoundDefs;    // +0x200..+0x217
    CUtlVector<uint64_t> m_vecLootDefs;     // +0x218..+0x22f
    CUtlVector<uint64_t> m_vecShopDefs;     // +0x230..+0x247
    CDACModeHashMapLarge m_mapOverrides;    // +0x248..+0x29f
    CDACModeHashMapLarge m_mapModifiers;    // +0x2a0..+0x2f7
    CDACModeRBTree m_treeIndex;             // +0x2f8

    ~CDACGameModeImpl();
};
static_assert(offsetof(CDACGameModeImpl, m_vecModeRules) == 0x018, "m_vecModeRules");
static_assert(offsetof(CDACGameModeImpl, m_mapUnits) == 0x030, "m_mapUnits");
static_assert(offsetof(CDACGameModeImpl, m_mapItems) == 0x098, "m_mapItems");
static_assert(offsetof(CDACGameModeImpl, m_mapTalents) == 0x1a0, "m_mapTalents");
static_assert(offsetof(CDACGameModeImpl, m_vecRoundDefs) == 0x200, "m_vecRoundDefs");
static_assert(offsetof(CDACGameModeImpl, m_mapOverrides) == 0x248, "m_mapOverrides");
static_assert(offsetof(CDACGameModeImpl, m_treeIndex) == 0x2f8, "m_treeIndex");

CDACGameModeImpl::~CDACGameModeImpl() {}

// ============================================================================
// 4. server.dll:0x2981c0 (1,991 B) — CEconItemSchema::~CEconItemSchema
// ============================================================================
struct CEconMapTwoStageEE0 {
    void PurgeValues(); // src: server.dll:0x297ee0
    void RemoveAll();   // src: server.dll:0x1f9ec0
    ~CEconMapTwoStageEE0() {
        PurgeValues();
        RemoveAll();
    }

    uint64_t m_LessFunc;
    CUtlMemory<uint8_t> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};
static_assert(sizeof(CEconMapTwoStageEE0) == 0x30, "CEconMapTwoStageEE0");

struct CEconMapTwoStageD60 {
    void PurgeValues(); // src: server.dll:0x297d60
    void RemoveAll();   // src: server.dll:0x297c80
    ~CEconMapTwoStageD60() {
        PurgeValues();
        RemoveAll();
    }

    uint64_t m_LessFunc;
    CUtlMemory<uint8_t> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};
static_assert(sizeof(CEconMapTwoStageD60) == 0x30, "CEconMapTwoStageD60");

struct CEconMapSingle1F9EC0 {
    void RemoveAll(); // src: server.dll:0x1f9ec0
    ~CEconMapSingle1F9EC0() {
        RemoveAll();
    }

    uint64_t m_LessFunc;
    CUtlMemory<uint8_t> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};
static_assert(sizeof(CEconMapSingle1F9EC0) == 0x30, "CEconMapSingle1F9EC0");

struct CEconMapSingle2980F0 {
    void RemoveAll(); // src: server.dll:0x2980f0
    ~CEconMapSingle2980F0() {
        RemoveAll();
    }

    uint64_t m_LessFunc;
    CUtlMemory<uint8_t> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};

struct CEconMapSingle297BC0 {
    void RemoveAll(); // src: server.dll:0x297bc0
    ~CEconMapSingle297BC0() {
        RemoveAll();
    }

    uint64_t m_LessFunc;
    CUtlMemory<uint8_t> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};

struct CEconMapSingle297A70 {
    void RemoveAll(); // src: server.dll:0x297a70
    ~CEconMapSingle297A70() {
        RemoveAll();
    }

    uint64_t m_LessFunc;
    CUtlMemory<uint8_t> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};

struct CEconMapSingle2979B0 {
    void RemoveAll(); // src: server.dll:0x2979b0
    ~CEconMapSingle2979B0() {
        RemoveAll();
    }

    uint64_t m_LessFunc;
    CUtlMemory<uint8_t> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};

struct CEconMapSingle297870 {
    void RemoveAll(); // src: server.dll:0x297870
    ~CEconMapSingle297870() {
        RemoveAll();
    }

    uint64_t m_LessFunc;
    CUtlMemory<uint8_t> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};

struct CEconMapOpaque2976B0 {
    ~CEconMapOpaque2976B0(); // src: server.dll:0x2976b0
    uint64_t m_aFields[6];
};

struct CEconMapOpaque297790 {
    ~CEconMapOpaque297790(); // src: server.dll:0x297790
    uint64_t m_aFields[6];
};

struct CEconMapOpaque1F41B0 {
    ~CEconMapOpaque1F41B0(); // src: server.dll:0x1f41b0
    uint64_t m_aFields[6];
};

struct CEconMapOpaque1F2750 {
    ~CEconMapOpaque1F2750(); // src: server.dll:0x1f2750
    uint64_t m_aFields[6];
};

struct CEconMapOpaque2817E0 {
    ~CEconMapOpaque2817E0(); // src: server.dll:0x2817e0
    uint64_t m_aFields[6];
};

struct CEconMapOpaque298010 {
    ~CEconMapOpaque298010(); // src: server.dll:0x298010
    uint64_t m_aFields[6];
};

class CEconItemSchema {
public:
    virtual ~CEconItemSchema();
    void Uninit(); // src: server.dll:0x9af270

    CUtlVector<uint64_t> m_vecDefaultItems;          // +0x008..+0x01f
    CDACModeHashMapLarge m_mapItemDefs;              // +0x020..+0x077
    uint64_t m_aSchemaBlock1[(0x0a8 - 0x078) / 8];   // +0x078..+0x0a7
    CEconMapOpaque2976B0 m_mapQualities;             // +0x0a8..+0x0d7
    CEconMapOpaque297790 m_mapColors;                // +0x0d8..+0x107
    CEconMapSingle297870 m_mapRarities;              // +0x108..+0x137
    CDACModeHashMapLarge m_mapAttributes;            // +0x138..+0x18f
    uint64_t m_nSchemaSlot190;                       // +0x190..+0x197
    CEconMapSingle2979B0 m_mapPrefabs;               // +0x198..+0x1c7
    CEconMapSingle297A70 m_mapItemSets;              // +0x1c8..+0x1f7
    CEconMapSingle297BC0 m_mapLootLists;             // +0x1f8..+0x227
    CEconMapSingle297BC0 m_mapRandomLists;           // +0x228..+0x257
    CEconMapSingle1F9EC0 m_mapClientLists;           // +0x258..+0x287
    CEconMapOpaque1F41B0 m_mapAlternates;            // +0x288..+0x2b7
    CEconMapTwoStageD60 m_mapRecipes;                // +0x2b8..+0x2e7
    CUtlVector<uint64_t> m_vecEquippedSlots;         // +0x2e8..+0x2ff
    CEconMapOpaque1F2750 m_mapPaintKits;             // +0x300..+0x32f
    CEconMapOpaque2817E0 m_mapStickers;              // +0x330..+0x35f
    CEconMapOpaque297790 m_mapMusicDefs;             // +0x360..+0x38f
    CUtlVector<uint64_t> m_vecSchemaGroups;          // +0x390..+0x3a7
    CEconMapSingle1F9EC0 m_mapKillEaters;            // +0x3a8..+0x3d7
    CEconMapSingle1F9EC0 m_mapStrangeRanks;          // +0x3d8..+0x407
    uint64_t m_nSchemaSlot408;                       // +0x408..+0x40f
    CEconMapSingle1F9EC0 m_mapEventDefs;             // +0x410..+0x43f
    CUtlVector<uint64_t> m_vecEventTriggers;         // +0x440..+0x457
    CEconMapSingle297BC0 m_mapDropTables;            // +0x458..+0x487
    CEconMapTwoStageEE0 m_mapStringLookup;           // +0x488..+0x4b7
    CEconMapOpaque298010 m_mapLocalization;          // +0x4b8..+0x4e7
    CEconMapSingle2980F0 m_mapBundles;               // +0x4e8..+0x517
    CEconMapTwoStageEE0 m_mapSetIcons;               // +0x518..+0x547
    CEconMapTwoStageEE0 m_mapHeroIcons;              // +0x548..+0x577
    CEconMapTwoStageEE0 m_mapItemIcons;              // +0x578..+0x5a7
    CEconMapTwoStageEE0 m_mapRewardIcons;            // +0x5a8..+0x5d7
    CEconMapTwoStageEE0 m_mapTalentIcons;            // +0x5d8..+0x607
    uint64_t m_nSchemaSlot608;                       // +0x608..+0x60f
    CUtlVector<uint64_t> m_vecSchemaTags;            // +0x610..+0x627
    uint64_t m_nSchemaSlot628;                       // +0x628..+0x62f
    CEconMapSingle1F9EC0 m_mapTagLookup;             // +0x630..+0x65f
    CEconMapTwoStageEE0 m_mapExtraLookup;            // +0x660..+0x68f
};
static_assert(offsetof(CEconItemSchema, m_vecDefaultItems) == 0x008, "m_vecDefaultItems");
static_assert(offsetof(CEconItemSchema, m_mapItemDefs) == 0x020, "m_mapItemDefs");
static_assert(offsetof(CEconItemSchema, m_mapQualities) == 0x0a8, "m_mapQualities");
static_assert(offsetof(CEconItemSchema, m_mapAttributes) == 0x138, "m_mapAttributes");
static_assert(offsetof(CEconItemSchema, m_mapPrefabs) == 0x198, "m_mapPrefabs");
static_assert(offsetof(CEconItemSchema, m_mapRecipes) == 0x2b8, "m_mapRecipes");
static_assert(offsetof(CEconItemSchema, m_vecEquippedSlots) == 0x2e8, "m_vecEquippedSlots");
static_assert(offsetof(CEconItemSchema, m_mapPaintKits) == 0x300, "m_mapPaintKits");
static_assert(offsetof(CEconItemSchema, m_vecSchemaGroups) == 0x390, "m_vecSchemaGroups");
static_assert(offsetof(CEconItemSchema, m_mapEventDefs) == 0x410, "m_mapEventDefs");
static_assert(offsetof(CEconItemSchema, m_vecEventTriggers) == 0x440, "m_vecEventTriggers");
static_assert(offsetof(CEconItemSchema, m_mapStringLookup) == 0x488, "m_mapStringLookup");
static_assert(offsetof(CEconItemSchema, m_mapSetIcons) == 0x518, "m_mapSetIcons");
static_assert(offsetof(CEconItemSchema, m_vecSchemaTags) == 0x610, "m_vecSchemaTags");
static_assert(offsetof(CEconItemSchema, m_mapTagLookup) == 0x630, "m_mapTagLookup");
static_assert(offsetof(CEconItemSchema, m_mapExtraLookup) == 0x660, "m_mapExtraLookup");

CEconItemSchema::~CEconItemSchema() {
    Uninit();
}
