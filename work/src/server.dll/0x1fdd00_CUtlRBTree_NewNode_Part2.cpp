// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`,
//            "CUtlRBTree overflow with %u elements!\n", and embedded MSVC __FUNCTION__ signatures);
//      RTTI (`.?AVCEconItemAttributeDefinition@@` @ server.dll:0xf98350,
//            `.?AVCEconLootListDefinition@@` @ server.dll:0xf98378);
//      verified against server.dll, client.dll, and host.dll on MSVC 14.29.30037 --profile valve (0 extra flags).
// Reconstructed authentic Source 2 CUtlRBTree<T, I, L, M>::NewNode(const T* pCopyFrom) instantiations
// using exact shipped CUtlMap / CDefLess / CUtlMemoryFixedGrowable / GCSDK / CEconItemSchema / CChoreoScene types.

#include "../../include/source2/tier1/utlrbtree.h"
#include "../../include/source2/tier1/legacy/utlvector_declonly_copyfrom.h" // CopyFrom stays out of line here; listed in work/notes/legacy-header-users.md

// CUtlMemoryFixedGrowable<T, SIZE, I>: shared SDK form in tier1/utlmemory.h (hs2 2026-11-29; was a private layout copy here)

// Source 2 CDefLess<T> & CUtlMap<K, T, I, LessFunc_t> (tier1/utlmap.h)
template <typename T>
class CDefLess {
public:
    CDefLess() {}
    CDefLess(int) {}
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(K const&, K const&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };

    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const {
            return m_LessFunc(left.key, right.key);
        }
        LessFunc_t m_LessFunc;
    };

    typedef CUtlRBTree<Node_t, I, CKeyLess, CUtlMemory<UtlRBTreeNode_t<Node_t, I>, I> > CTree;
};

// Copyable CUtlString-layout member for embedded struct fields (distinct from tier1_containers.h::CUtlString for ODR)
struct CUtlStringField {
    char* m_pString;
    CUtlStringField() : m_pString(nullptr) {}
    CUtlStringField(const CUtlStringField& other) : m_pString(nullptr) {
        Set(other.m_pString ? other.m_pString : "");
    }
    void Set(const char* pValue);
};
static_assert(sizeof(CUtlStringField) == 8, "CUtlStringField size");

// CUtlVector-layout member with default zero-init only (copied by enclosing operator=)
struct CUtlVectorRawField {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    CUtlVectorRawField() : m_Size(0), m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
};
static_assert(sizeof(CUtlVectorRawField) == 24, "CUtlVectorRawField size");

// CUtlVector-layout member with inline zero-init + out-of-line CopyFrom
struct CUtlVectorCopyField {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    CUtlVectorCopyField() : m_Size(0), m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
    CUtlVectorCopyField(const CUtlVectorCopyField& other)
        : m_Size(0), m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {
        CopyFrom(other);
    }
    void CopyFrom(const CUtlVectorCopyField& other);
};
static_assert(sizeof(CUtlVectorCopyField) == 24, "CUtlVectorCopyField size");

// --- Forward declarations & exact Source 2 strong-typedef / domain classes ---
class CBaseEntity;
class KeyValues;
class CEconItemSetDefinition;
struct ChallengeCondition_t;
struct EventVirtualItemUnlock_t;

enum EDACGameMessages : int32_t {
    k_EDACGameMessages_None = 0
};

enum gender_t : int32_t {
    k_eGender_None = 0
};

// server.dll:0x1fdd00, client.dll:0x6b2170
class ChallengeEventID_t {
public:
    uint16_t m_Value;
    ChallengeEventID_t() : m_Value(0) {}
};
static_assert(sizeof(ChallengeEventID_t) == 2, "ChallengeEventID_t size");

// server.dll:0x1fec80, client.dll:0x6b30f0
class UnderlordID_t {
public:
    uint8_t m_Value;
    UnderlordID_t() : m_Value(0) {}
};
static_assert(sizeof(UnderlordID_t) == 1, "UnderlordID_t size");

// server.dll:0x1ff9e0, 0x1ffc40, 0x2da590, 0x2da810; client.dll:0x191980
class PlayerSlot_t {
public:
    uint8_t m_Value;
    PlayerSlot_t() : m_Value(0) {}
};
static_assert(sizeof(PlayerSlot_t) == 1, "PlayerSlot_t size");

// client.dll:0xbe320
class EventChallengeSlotID_t {
public:
    uint16_t m_Value;
    EventChallengeSlotID_t() : m_Value(0) {}
};
static_assert(sizeof(EventChallengeSlotID_t) == 2, "EventChallengeSlotID_t size");

// client.dll:0x1286c0
class EventID_t {
public:
    uint16_t m_Value;
    EventID_t() : m_Value(0) {}
};
static_assert(sizeof(EventID_t) == 2, "EventID_t size");

// server.dll:0x2da590 (Steamworks packed 8-byte CSteamID: alignof == 1)
#pragma pack(push, 1)
class CSteamID {
public:
    uint32_t m_unAccountID;
    uint32_t m_unAccountInstance : 20;
    uint32_t m_EAccountType : 4;
    uint32_t m_EUniverse : 8;
    CSteamID() {
        m_EAccountType = 0;
        m_EUniverse = 0;
        m_unAccountInstance = 0;
        m_unAccountID = 0;
    }
};
#pragma pack(pop)
static_assert(sizeof(CSteamID) == 8, "CSteamID size");

// server.dll:0x1ff740
struct LegendaryUnitData_t {
    float m_flDuration;
    int32_t m_nIndex;
    uint32_t m_nFlags;
    CUtlStringField m_FirstName;
    CUtlStringField m_SecondName;
    LegendaryUnitData_t() : m_flDuration(-1.0f), m_nIndex(-1), m_nFlags(0) {}
};
static_assert(sizeof(LegendaryUnitData_t) == 32, "LegendaryUnitData_t size");

// server.dll:0x2db2f0
class CDACNetwork_Server {
public:
    struct MsgStats_t {
        uint32_t m_nCount;
        uint32_t m_nTotalBytes;
        uint32_t m_nMinBytes;
        uint32_t m_nMaxBytes;
        uint32_t m_nLastTick;
        MsgStats_t() : m_nCount(0), m_nTotalBytes(0), m_nMinBytes(0), m_nMaxBytes(0), m_nLastTick(0) {}
    };
};
static_assert(sizeof(CDACNetwork_Server::MsgStats_t) == 20, "MsgStats_t size");

// server.dll:0x421d40, client.dll:0x2f7450, host.dll:0x1e4d20
class CPrerequisitDescriptionHelper {
public:
    struct Analysis_t {
        uint32_t m_nFlags;
        CUtlStringField m_sDescription;
    };
};
static_assert(sizeof(CPrerequisitDescriptionHelper::Analysis_t) == 16, "Analysis_t size");

// server.dll:0x772a60, client.dll:0x72acf0
struct Entity2Networkable_t {
    void* m_pField0;
    void* m_pField1;
    void* m_pField2;
    void* m_pField3;
    void* m_pField4;
    void* m_pField5;
    uint32_t m_nCount;
    int32_t m_nHandleA;
    int32_t m_nHandleB;
    bool m_bActive;
    Entity2Networkable_t()
        : m_pField0(nullptr), m_pField1(nullptr), m_pField2(nullptr),
          m_pField3(nullptr), m_pField4(nullptr), m_pField5(nullptr),
          m_nCount(0), m_nHandleA(-1), m_nHandleB(-1), m_bActive(false) {}
};
static_assert(sizeof(Entity2Networkable_t) == 64, "Entity2Networkable_t size");

// server.dll:0x8279e0, client.dll:0x854cf0
class CDecalEmitterSystem {
public:
    struct DecalEntry {
        int32_t m_Size;
        void* m_pMemory;
        int32_t m_nAllocationCount;
        int32_t m_nGrowSize;
        DecalEntry() : m_Size(0), m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
        DecalEntry(const DecalEntry& other);
    };
};
static_assert(sizeof(CDecalEmitterSystem::DecalEntry) == 24, "DecalEntry size");

// client.dll:0x7e8e30
class CInterpolatedVarAutoCompletionFunctor {
public:
    struct IVEntity_t {
        uint32_t m_nEntityIndex;
        CUtlStringField m_sName;
    };
};
static_assert(sizeof(CInterpolatedVarAutoCompletionFunctor::IVEntity_t) == 16, "IVEntity_t size");

// client.dll:0x837830
class CKeyBindingListenerMgr {
public:
    struct BindingListeners_t {
        int32_t m_Size;
        void* m_pMemory;
        int32_t m_nAllocationCount;
        int32_t m_nGrowSize;
        BindingListeners_t() : m_Size(0), m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
    };
};
static_assert(sizeof(CKeyBindingListenerMgr::BindingListeners_t) == 24, "BindingListeners_t size");
template <>
struct CUtlMap<const char*, CKeyBindingListenerMgr::BindingListeners_t, int, bool (*)(const char* const&, const char* const&)>::Node_t {
    const char* key;
    CKeyBindingListenerMgr::BindingListeners_t elem;
    Node_t() {}
    Node_t(const Node_t& other);
};

// server.dll:0x9085f0
template <class T>
class CHandle {
public:
    uint32_t m_Index;
    CHandle() : m_Index(0xffffffffu) {}
};
static_assert(sizeof(CHandle<CBaseEntity>) == 4, "CHandle size");

// server.dll:0xb06d80, client.dll:0xa3b280
class CChoreoScene {
public:
    struct ActiveList {
        uint64_t m_pEvent;
        uint64_t m_nOrder;
    };
};
static_assert(sizeof(CChoreoScene::ActiveList) == 16, "CChoreoScene::ActiveList size");

// --- CEconItemSchema definitions (server.dll:0x9d20b0..0x9d59a0 & client.dll:0x929190..0x92dc20) ---
// server.dll:0x9d30c0, 0x9d35a0, 0x9d4400, 0x9d59a0
class CEconSchemaSymbol {
public:
    const char* m_pString;
    CEconSchemaSymbol() : m_pString(nullptr) {}
    CEconSchemaSymbol(const CEconSchemaSymbol& other) : m_pString(other.m_pString) {}
};
static_assert(sizeof(CEconSchemaSymbol) == 8, "CEconSchemaSymbol size");

// server.dll:0x9d3d80, client.dll:0x92ae60
class item_definition_index_t {
public:
    uint32_t m_Value;
    item_definition_index_t() : m_Value(0) {}
};
static_assert(sizeof(item_definition_index_t) == 4, "item_definition_index_t size");

// server.dll:0x9d20b0, client.dll:0x929190
class CEconItemRarityDefinition {
public:
    int32_t m_nValue;
    void* m_pName;
    void* m_pLocKey;
    void* m_pColor;
    void* m_pDropSound;
    void* m_pNextRarity;
    uint32_t m_nWeight;
    uint32_t m_nLootWeight;
    uint32_t m_nFlags;
    CEconItemRarityDefinition()
        : m_nValue(0x7fffffff), m_pName(nullptr), m_pLocKey(nullptr),
          m_pColor(nullptr), m_pDropSound(nullptr), m_pNextRarity(nullptr) {}
    CEconItemRarityDefinition(const CEconItemRarityDefinition& other)
        : m_pName(nullptr), m_pLocKey(nullptr), m_pColor(nullptr), m_pDropSound(nullptr), m_pNextRarity(nullptr) {
        m_nValue = other.m_nValue;
        m_pName = other.m_pName;
        m_pLocKey = other.m_pLocKey;
        m_pColor = other.m_pColor;
        m_pDropSound = other.m_pDropSound;
        m_pNextRarity = other.m_pNextRarity;
        m_nWeight = other.m_nWeight;
        m_nLootWeight = other.m_nLootWeight;
        m_nFlags = other.m_nFlags;
    }
};
static_assert(sizeof(CEconItemRarityDefinition) == 64, "CEconItemRarityDefinition size");

// server.dll:0x9d2370, client.dll:0x929450
class CEconItemQualityDefinition {
public:
    int32_t m_nValue;
    uint16_t m_nWeight;
    uint8_t m_bExplicitMatchesOnly;
    uint8_t m_bCanSupportSet;
    void* m_pName;
    void* m_pHexColor;
    void* m_pLocKey;
    CEconItemQualityDefinition()
        : m_nValue(0x7fffffff), m_nWeight(0), m_bExplicitMatchesOnly(0), m_bCanSupportSet(1),
          m_pName(nullptr), m_pHexColor(nullptr), m_pLocKey(nullptr) {}
    CEconItemQualityDefinition(const CEconItemQualityDefinition& other)
        : m_nValue(other.m_nValue), m_nWeight(other.m_nWeight),
          m_bExplicitMatchesOnly(other.m_bExplicitMatchesOnly), m_bCanSupportSet(other.m_bCanSupportSet),
          m_pName(other.m_pName), m_pHexColor(other.m_pHexColor), m_pLocKey(other.m_pLocKey) {}
};
static_assert(sizeof(CEconItemQualityDefinition) == 32, "CEconItemQualityDefinition size");

// server.dll:0x9d2610, client.dll:0x9296f0
struct autograph_t {
    void* m_pName;
    void* m_pWorkshopLink;
    uint64_t m_nSteamID;
    uint32_t m_nCount;
    void* m_pItemsMem;
    void* m_pItemsMeta;
    void* m_pIconPath;
    void* m_pExtra;
    autograph_t()
        : m_pName(nullptr), m_pWorkshopLink(nullptr), m_nCount(0),
          m_pItemsMem(nullptr), m_pItemsMeta(nullptr), m_pIconPath(nullptr), m_pExtra(nullptr) {}
    autograph_t(const autograph_t& other);
};
static_assert(sizeof(autograph_t) == 64, "autograph_t size");

// server.dll:0x9d2870, client.dll:0x929950 — RTTI `.?AVCEconItemAttributeDefinition@@`
class CEconItemAttributeDefinition {
public:
    virtual ~CEconItemAttributeDefinition();
    uint16_t m_nDefIndex;
    void* m_pAttrType;
    uint8_t m_bHidden;
    uint8_t m_bWebSchemaOutputForced;
    uint8_t m_bStoredAsInteger;
    uint8_t m_bInstanceData;
    uint8_t m_bIsSetBonus;
    uint8_t m_bIsUserGenerated;
    uint8_t m_bCanAffectMarketName;
    uint32_t m_nAssetClassAttrExportRule;
    uint32_t m_nAssetClassBucket;
    uint32_t m_nEffectType;
    void* m_pDescriptionString;
    void* m_pDescriptionFormat;
    void* m_pArmoryDesc;
    void* m_pName;
    bool m_bCanAffectRecipeComponentName;
    void* m_pAttributeClass;

    CEconItemAttributeDefinition()
        : m_pAttrType(nullptr), m_bHidden(0), m_bWebSchemaOutputForced(0), m_bStoredAsInteger(0),
          m_bIsSetBonus(0), m_bIsUserGenerated(0), m_bCanAffectMarketName(1),
          m_nAssetClassAttrExportRule(0), m_nEffectType(0),
          m_pDescriptionString(nullptr), m_pDescriptionFormat(nullptr),
          m_pArmoryDesc(nullptr), m_pName(nullptr),
          m_bCanAffectRecipeComponentName(false), m_pAttributeClass(nullptr) {}

    CEconItemAttributeDefinition(const CEconItemAttributeDefinition& other)
        : m_pDescriptionString(nullptr), m_pDescriptionFormat(nullptr),
          m_pArmoryDesc(nullptr), m_pName(nullptr), m_pAttributeClass(nullptr) {
        m_nDefIndex = other.m_nDefIndex;
        m_pAttrType = other.m_pAttrType;
        m_bHidden = other.m_bHidden;
        m_bWebSchemaOutputForced = other.m_bWebSchemaOutputForced;
        m_bStoredAsInteger = other.m_bStoredAsInteger;
        m_bInstanceData = other.m_bInstanceData;
        m_nAssetClassAttrExportRule = other.m_nAssetClassAttrExportRule;
        m_nEffectType = other.m_nEffectType;
        m_pDescriptionString = other.m_pDescriptionString;
        m_pDescriptionFormat = other.m_pDescriptionFormat;
        m_pArmoryDesc = other.m_pArmoryDesc;
        m_pName = other.m_pName;
        m_bCanAffectRecipeComponentName = other.m_bCanAffectRecipeComponentName;
        m_bIsSetBonus = other.m_bIsSetBonus;
        m_bIsUserGenerated = other.m_bIsUserGenerated;
        m_bCanAffectMarketName = other.m_bCanAffectMarketName;
        m_pAttributeClass = other.m_pAttributeClass;
    }
};
static_assert(sizeof(CEconItemAttributeDefinition) == 96, "CEconItemAttributeDefinition size");

// server.dll:0x9d2bb0, client.dll:0x929c90
struct AssetModifier_t {
    void* m_pType;
    void* m_pAsset;
    void* m_pModifier;
    CUtlVectorCopyField m_vecExtra;
    AssetModifier_t() : m_pType(nullptr), m_pAsset(nullptr), m_pModifier(nullptr) {}
};
static_assert(sizeof(AssetModifier_t) == 48, "AssetModifier_t size");

// server.dll:0x9d2e30, client.dll:0x929f10
struct ItemPartner_t {
    void* m_pName;
    void* m_pLocKey;
    void* m_pImage;
    void* m_pUrl;
    uint32_t m_nId;
    ItemPartner_t() : m_pName(nullptr), m_pLocKey(nullptr), m_pImage(nullptr), m_pUrl(nullptr), m_nId(0) {}
    ItemPartner_t(const ItemPartner_t& other)
        : m_pName(other.m_pName), m_pLocKey(other.m_pLocKey), m_pImage(other.m_pImage),
          m_pUrl(other.m_pUrl), m_nId(other.m_nId) {}
};
static_assert(sizeof(ItemPartner_t) == 40, "ItemPartner_t size");

// server.dll:0x9d3320, client.dll:0x92a400
struct attachedparticlesystem_t {
    void* m_pSystemName;
    uint32_t m_nAttachmentType;
    uint32_t m_nFlags;
    uint32_t m_nControlPointA;
    uint32_t m_nControlPointB;
    uint32_t m_nControlPointC;
    attachedparticlesystem_t() : m_pSystemName(nullptr), m_nFlags(0) {}
    attachedparticlesystem_t(const attachedparticlesystem_t& other)
        : m_pSystemName(other.m_pSystemName), m_nAttachmentType(other.m_nAttachmentType),
          m_nFlags(other.m_nFlags), m_nControlPointA(other.m_nControlPointA),
          m_nControlPointB(other.m_nControlPointB), m_nControlPointC(other.m_nControlPointC) {}
};
static_assert(sizeof(attachedparticlesystem_t) == 32, "attachedparticlesystem_t size");

// server.dll:0x9d3800, client.dll:0x92a8e0
class CEconSoundMaterialDefinition {
public:
    int32_t m_nId;
    void* m_pName;
    void* m_pStartSound;
    void* m_pStopSound;
    void* m_pExtra;
    CEconSoundMaterialDefinition()
        : m_nId(0x7fffffff), m_pName(nullptr), m_pStartSound(nullptr), m_pStopSound(nullptr), m_pExtra(nullptr) {}
    CEconSoundMaterialDefinition(const CEconSoundMaterialDefinition& other)
        : m_pName(nullptr), m_pStartSound(nullptr), m_pStopSound(nullptr), m_pExtra(nullptr) {
        m_nId = other.m_nId;
        m_pName = other.m_pName;
        m_pStartSound = other.m_pStartSound;
        m_pStopSound = other.m_pStopSound;
        m_pExtra = other.m_pExtra;
    }
};
static_assert(sizeof(CEconSoundMaterialDefinition) == 40, "CEconSoundMaterialDefinition size");

// server.dll:0x9d3aa0, client.dll:0x92ab80
struct kill_eater_score_type_t {
    void* m_pTypeName;
    void* m_pLevelDataName;
    void* m_pLocKey;
    uint32_t m_nFieldA;
    uint32_t m_nFieldB;
    uint16_t m_nType;
    uint8_t m_bFlag0 : 1;
    uint8_t m_bFlag1 : 1;
    uint8_t m_bFlag2 : 1;
    uint8_t m_bFlag3 : 1;
    uint8_t m_bFlag4 : 1;
    uint8_t m_bFlag5 : 1;
    kill_eater_score_type_t() : m_pTypeName(nullptr), m_pLevelDataName(nullptr), m_pLocKey(nullptr) {}
    kill_eater_score_type_t(const kill_eater_score_type_t& other)
        : m_pTypeName(other.m_pTypeName), m_pLevelDataName(other.m_pLevelDataName),
          m_pLocKey(other.m_pLocKey), m_nFieldA(other.m_nFieldA), m_nFieldB(other.m_nFieldB),
          m_nType(other.m_nType), m_bFlag0(other.m_bFlag0), m_bFlag1(other.m_bFlag1),
          m_bFlag2(other.m_bFlag2), m_bFlag3(other.m_bFlag3), m_bFlag4(other.m_bFlag4),
          m_bFlag5(other.m_bFlag5) {}
};
static_assert(sizeof(kill_eater_score_type_t) == 40, "kill_eater_score_type_t size");

// server.dll:0x9d5490, client.dll:0x92d710 — RTTI `.?AVCEconLootListDefinition@@`
class CEconLootListDefinition {
public:
    virtual ~CEconLootListDefinition();
    CUtlVectorRawField m_vecLootEntries;
    uint64_t m_nLootMetaA;
    uint64_t m_nLootMetaB;
    uint64_t m_nLootMetaC;
    uint64_t m_nLootMetaD;
    void* m_pName;
    void* m_pDesc;
    void* m_pHeroFilter;
    void* m_pExtra;
    CUtlVectorRawField m_vecAdditionalDrops;
    uint64_t m_nFlagsA;
    uint64_t m_nFlagsB;
    CUtlVectorRawField m_vecRandomAttributes;
    CUtlVectorRawField m_vecSubLists;
    uint64_t m_nTailFlagsA;
    uint64_t m_nTailFlagsB;

    CEconLootListDefinition();
    CEconLootListDefinition& operator=(const CEconLootListDefinition& other);
    CEconLootListDefinition(const CEconLootListDefinition& other)
        : m_pName(nullptr), m_pDesc(nullptr), m_pHeroFilter(nullptr), m_pExtra(nullptr) {
        *this = other;
    }
};
static_assert(sizeof(CEconLootListDefinition) == 200, "CEconLootListDefinition size");

// --- GCSDK types (server.dll:0xb47520, 0xb47790, 0xb47a00, 0xb523d0 & client.dll twins) ---
namespace GCSDK {

struct SOID_t {
    uint64_t m_unID;
    uint64_t m_unType;
    SOID_t() : m_unID(0), m_unType(0) {}
};
static_assert(sizeof(SOID_t) == 16, "GCSDK::SOID_t size");

class CGCClient {
public:
    struct PartialSOCache_t;
    struct SOVersion_t;
};

class CGCClientSharedObjectCache;

class CSOIDNameInfo {
public:
    void* m_pName;
    uint8_t m_bActive;
    void* m_pExtra;
    CSOIDNameInfo() : m_pName(nullptr), m_bActive(0), m_pExtra(nullptr) {}
};
static_assert(sizeof(CSOIDNameInfo) == 24, "GCSDK::CSOIDNameInfo size");

} // namespace GCSDK

// --- Explicit instantiations matching exact shipped __FUNCTION__ signatures ---
#define INST_MAP_DEFLESS(K, V, I) \
    template I CUtlMap<K, V, I, CDefLess<K>>::CTree::NewNode(const CUtlMap<K, V, I, CDefLess<K>>::Node_t*);

#define INST_MAP_FN(K, V, I) \
    template I CUtlMap<K, V, I, bool (*)(K const&, K const&)>::CTree::NewNode(const CUtlMap<K, V, I, bool (*)(K const&, K const&)>::Node_t*);

// 1. Challenge / Underlord / PlayerSlot / Network / GameEvent maps
INST_MAP_DEFLESS(ChallengeEventID_t, CUtlVector<const ChallengeCondition_t*>, int)
INST_MAP_DEFLESS(UnderlordID_t, unsigned char, int)
INST_MAP_DEFLESS(unsigned int, CUtlVector<const EventVirtualItemUnlock_t*>, int)
INST_MAP_DEFLESS(unsigned int, LegendaryUnitData_t, int)
INST_MAP_DEFLESS(PlayerSlot_t, PlayerSlot_t, int)
INST_MAP_DEFLESS(PlayerSlot_t, bool, int)
INST_MAP_DEFLESS(unsigned int, PlayerSlot_t, int)
INST_MAP_DEFLESS(PlayerSlot_t, CSteamID, int)
INST_MAP_DEFLESS(PlayerSlot_t, int, int)
INST_MAP_DEFLESS(EDACGameMessages, CDACNetwork_Server::MsgStats_t, int)
INST_MAP_DEFLESS(EventID_t, bool, int)
INST_MAP_FN(EventChallengeSlotID_t, float, unsigned short)

// 2. Engine / Decal / Networkable / Prerequisite / KeyBinding / Gender maps
INST_MAP_FN(const char*, CPrerequisitDescriptionHelper::Analysis_t, int)
INST_MAP_FN(int, Entity2Networkable_t, unsigned short)
INST_MAP_FN(const char*, CDecalEmitterSystem::DecalEntry, int)
INST_MAP_FN(const char*, CKeyBindingListenerMgr::BindingListeners_t, int)
INST_MAP_FN(const char*, gender_t, unsigned char)

// 3. Direct CUtlRBTree instantiations (CHandle, IVEntity_t, CUtlMemoryFixedGrowable)
template unsigned short CUtlRBTree<CHandle<CBaseEntity>, unsigned short>::NewNode(const CHandle<CBaseEntity>*);
template unsigned short CUtlRBTree<CInterpolatedVarAutoCompletionFunctor::IVEntity_t, unsigned short>::NewNode(
    const CInterpolatedVarAutoCompletionFunctor::IVEntity_t*);

template unsigned short CUtlRBTree<
    CBaseEntity*,
    unsigned short,
    bool (*)(CBaseEntity* const&, CBaseEntity* const&),
    CUtlMemoryFixedGrowable<UtlRBTreeNode_t<CBaseEntity*, unsigned short>, 128, unsigned short>>::NewNode(CBaseEntity* const*);

template int CUtlRBTree<
    CChoreoScene::ActiveList,
    int,
    bool (*)(const CChoreoScene::ActiveList&, const CChoreoScene::ActiveList&),
    CUtlMemoryFixedGrowable<UtlRBTreeNode_t<CChoreoScene::ActiveList, int>, 256, int>>::NewNode(const CChoreoScene::ActiveList*);

// 4. CEconItemSchema maps
INST_MAP_DEFLESS(int, CEconItemRarityDefinition, int)
INST_MAP_DEFLESS(int, CEconItemQualityDefinition, int)
INST_MAP_DEFLESS(int, autograph_t, int)
INST_MAP_DEFLESS(int, CEconItemAttributeDefinition, int)
INST_MAP_DEFLESS(int, AssetModifier_t, int)
INST_MAP_DEFLESS(unsigned int, ItemPartner_t, int)
INST_MAP_DEFLESS(CEconSchemaSymbol, CEconItemSetDefinition*, int)
INST_MAP_DEFLESS(int, attachedparticlesystem_t, int)
INST_MAP_DEFLESS(CEconSchemaSymbol, KeyValues*, int)
INST_MAP_DEFLESS(int, CEconSoundMaterialDefinition, int)
INST_MAP_DEFLESS(unsigned int, kill_eater_score_type_t, int)
INST_MAP_DEFLESS(item_definition_index_t, item_definition_index_t, int)
INST_MAP_DEFLESS(unsigned int, CEconSchemaSymbol, int)
INST_MAP_FN(const char*, CEconLootListDefinition, int)
INST_MAP_FN(const char*, CEconSchemaSymbol, int)

// 5. GCSDK maps
INST_MAP_DEFLESS(GCSDK::SOID_t, GCSDK::CGCClient::PartialSOCache_t*, int)
INST_MAP_DEFLESS(GCSDK::SOID_t, GCSDK::CGCClient::SOVersion_t*, int)
INST_MAP_DEFLESS(GCSDK::SOID_t, GCSDK::CGCClientSharedObjectCache*, int)
INST_MAP_FN(int, GCSDK::CSOIDNameInfo, unsigned short)
