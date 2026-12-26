// src: RTTI (.?AVCDACItemSystem@@, .?AVCEconItemSystem@@, .?AVCDACItemSchema@@, .?AVCEconItemSchema@@,
//      .?AVCGameEventListener@@); public TF2 econ_item_system.cpp ItemSystem() singleton;
//      server.dll:0x9c05d0 (274 B), 0x9c06f0 (220 B CDACItemSystem scalar dtor),
//      0x9c07d0 (151 B CEconItemSystem scalar dtor), 0xc462b0 (189 B atexit dtor).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1_containers.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utldict.h"
#include "source2/tier1/utlmap.h"
#include "source2/econ_item_definition_index.h"
#include "source2/gameeventlistener.h"

class KeyValues;
class CUtlString;
class CEconItemDefinition;
class CEconItemSetDefinition;
class CEconItemAttributeDefinition;
class CEconLootListDefinition;
class CEconColorDefinition;
class ISchemaAttributeType;
class CEconItemRarityDefinition;
class CEconItemQualityDefinition;
class CEconAutographDefinition;
class CEconAssetModifierDefinition;
class CEconTeamDefinition;
class CEconParticleSystemDefinition;
class CEconEquipRegion;
class CEconSoundMaterialDefinition;
class CEconKillEaterScoreType;
class CEconItemLevelingDefinition;
class IDelayedSchemaData;

typedef uint32_t econ_tag_handle_t;

class IEconItemSchema {};

class CEconSchemaSymbol {
public:
    CEconSchemaSymbol() : m_pString(nullptr) {}
    bool operator<(const CEconSchemaSymbol& other) const {
        return reinterpret_cast<intptr_t>(m_pString) < reinterpret_cast<intptr_t>(other.m_pString);
    }
    const char* m_pString;
};

// src: work/include/source2/econ_item_schema.h (with out-of-line ctor server.dll:0x9ad820)
class CEconItemSchema : public IEconItemSchema {
public:
    CEconItemSchema(); // src: server.dll:0x9ad820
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
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57();
    virtual ~CEconItemSchema(); // slot 58: server.dll:0x2981c0
    virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual CEconItemDefinition* CreateItemDefinition(); // slot 63
    virtual void DeleteItemDefinition(CEconItemDefinition* pItem); // slot 64 (+0x200)
    virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void Reset(); // slot 72: server.dll:0x9af270

    void PurgeItemDefinitions(); // src: server.dll:0x296db0

    struct attr_type_t {
        CUtlSymbolLarge m_sName;
        const ISchemaAttributeType* m_pAttrType;
    };

    template <class K, class V> using DefinitionMap = CUtlMap<K, V, int, CDefLess<K>>;
    template <class V> using NameMap = CUtlMap<const char*, V, int>;

    CUtlVector<attr_type_t> m_vecAttributeTypes;                                 // +0x08
    CUtlHashMapLarge<item_definition_index_t, CEconItemDefinition*> m_mapItems;  // +0x20
    uint8_t m_unSchemaKind;                                                      // +0x78
    uint32_t m_unResetCount;                                                     // +0x7c
    KeyValues* m_pKVRawDefinition;                                               // +0x80
    bool m_bOwnsKVRawDefinition;                                                 // +0x88
    uint32_t m_unVersion;                                                        // +0x8c
    uint32_t m_unFirstValidClass;                                                // +0x90
    uint32_t m_unLastValidClass;                                                 // +0x94
    uint32_t m_unFirstValidItemSlot;                                             // +0x98
    uint32_t m_unLastValidItemSlot;                                              // +0x9c
    uint32_t m_unNumItemPresets;                                                 // +0xa0
    DefinitionMap<int, CEconItemRarityDefinition> m_mapRarities;                 // +0xa8
    DefinitionMap<int, CEconItemQualityDefinition> m_mapQualities;               // +0xd8
    DefinitionMap<int, CEconAutographDefinition> m_mapAutographs;                // +0x108
    CUtlHashMapLarge<CUtlSymbolLarge, CEconItemDefinition*> m_mapItemsByName;    // +0x138
    CEconItemDefinition* m_pDefaultItemDefinition;                               // +0x190
    DefinitionMap<int, CEconItemAttributeDefinition> m_mapAttributes;            // +0x198
    DefinitionMap<int, CEconAssetModifierDefinition> m_mapAssetModifiers;        // +0x1c8
    DefinitionMap<int, CEconTeamDefinition> m_mapTeams;                          // +0x1f8
    DefinitionMap<int, CEconTeamDefinition> m_mapCorporations;                   // +0x228
    DefinitionMap<CEconSchemaSymbol, CEconItemSetDefinition*> m_mapItemSets;     // +0x258
    DefinitionMap<int, CEconItemDefinition*> m_mapBaseItems;                     // +0x288
    CUtlDict<CEconLootListDefinition, int> m_mapLootLists;                       // +0x2b8
    CUtlVector<CEconLootListDefinition*> m_vecLootLists;                         // +0x2e8
    NameMap<CEconLootListDefinition*> m_mapRevolvingLootLists;                   // +0x300
    DefinitionMap<int, CUtlString> m_mapItemNames;                               // +0x330
    DefinitionMap<int, CEconParticleSystemDefinition> m_mapParticleSystems;      // +0x360
    CUtlVector<CEconEquipRegion> m_vecEquipRegions;                              // +0x390
    DefinitionMap<CUtlSymbolLarge, uint64_t> m_mapEquipRegionMasks;              // +0x3a8
    DefinitionMap<CUtlSymbolLarge, uint64_t> m_mapEquipRegionConflicts;          // +0x3d8
    uint64_t m_unEquipRegionMask;                                                // +0x408
    DefinitionMap<CUtlSymbolLarge, KeyValues*> m_mapPrefabs;                     // +0x410
    CUtlVector<CEconColorDefinition*> m_vecColors;                               // +0x440
    DefinitionMap<int, CEconSoundMaterialDefinition> m_mapSoundMaterials;        // +0x458
    CUtlDict<econ_tag_handle_t, int> m_mapTags;                                  // +0x488
    DefinitionMap<int, CEconKillEaterScoreType> m_mapKillEaterScoreTypes;        // +0x4b8
    DefinitionMap<int, int> m_mapMarketRemaps;                                   // +0x4e8
    NameMap<CEconItemLevelingDefinition*> m_mapItemLevels;                       // +0x518
    NameMap<const char*> m_mapArmoryItemClasses;                                 // +0x548
    NameMap<const char*> m_mapArmoryItemTypes;                                   // +0x578
    NameMap<const char*> m_mapArmoryAttributes;                                  // +0x5a8
    NameMap<const char*> m_mapArmoryItems;                                       // +0x5d8
    IDelayedSchemaData* m_pDelayedSchemaData;                                    // +0x608
    CUtlVector<CEconItemDefinition*> m_vecItemDefinitions;                       // +0x610
    bool m_bSchemaInitialized;                                                   // +0x628
    DefinitionMap<item_definition_index_t, KeyValues*> m_mapTestItems;           // +0x630
    CUtlDict<CEconItemSetDefinition*, int> m_mapTestItemSets;                    // +0x660
};
static_assert(offsetof(CEconItemSchema, m_unSchemaKind) == 0x78, "m_unSchemaKind");
static_assert(offsetof(CEconItemSchema, m_pDefaultItemDefinition) == 0x190, "m_pDefaultItemDefinition");
static_assert(sizeof(CEconItemSchema) == 0x690, "CEconItemSchema server size");

class CDACItemSchema : public CEconItemSchema {
public:
    CDACItemSchema() {
        m_unSchemaKind = 0;
    }
    ~CDACItemSchema() override {
        if (m_pDefaultItemDefinition) {
            static_cast<CEconItemSchema*>(this)->DeleteItemDefinition(m_pDefaultItemDefinition);
            m_pDefaultItemDefinition = nullptr;
        }
        PurgeItemDefinitions();
    }

    CUtlHashMapLarge<int, void*> m_mapReservedItems; // +0x690 guess: DAC schema map
};
static_assert(sizeof(CDACItemSchema) == 0x6e8, "CDACItemSchema server size");

class CEconItemSystem {
public:
    CEconItemSystem() : m_nReservedItemCount(0), m_nPendingItemCount(0) {}
    virtual ~CEconItemSystem() {
        m_itemSchema.CEconItemSchema::Reset();
    }

    CDACItemSchema m_itemSchema;  // +0x008
    bool m_bSchemaInitialized;    // +0x6f0 guess: set true in CEconItemSystem::Init
    int m_nReservedItemCount;     // +0x6f4 guess: zero-initialized in CEconItemSystem ctor
    int m_nPendingItemCount;      // +0x6f8 guess: zero-initialized in CEconItemSystem ctor
};
static_assert(offsetof(CEconItemSystem, m_itemSchema) == 0x08, "m_itemSchema");
static_assert(offsetof(CEconItemSystem, m_bSchemaInitialized) == 0x6f0, "m_bSchemaInitialized");
static_assert(offsetof(CEconItemSystem, m_nReservedItemCount) == 0x6f4, "m_nReservedItemCount");
static_assert(sizeof(CEconItemSystem) == 0x700, "CEconItemSystem server size");

class CDACItemSystem : public CEconItemSystem, public CGameEventListener {
public:
    CDACItemSystem() {}
    void FireGameEvent(IGameEvent* event) override;
};
static_assert(sizeof(CDACItemSystem) == 0x710, "CDACItemSystem server size");

CEconItemSystem* ItemSystem() {
    static CDACItemSystem s_itemSystem;
    return &s_itemSystem;
}
