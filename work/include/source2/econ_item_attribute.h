#pragma once
// src: RTTI .?AVIEconItemAttributeDefinition@@, .?AVCEconItemAttributeDefinition@@ (vtable server.dll:0xf98350), .?AVCEconItemAttribute@@
//      (vtable 0xf96d18), .?AVCAttributeList@@ (vtable 0xf96b70); schema server.dll (CEconItemAttribute sizeof 0x18, CAttributeList
//      sizeof 0x58); method and member names: public Source SDK 2013 econ_item_schema.h, econ_item_view.h.
#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "networkvar.h"
#include "econ_item.h" // attrib_definition_index_t
#include "econ_item_system.h"
#include "tier1/utlvector.h"

class IEconItemAttributeDefinition {
public:
    virtual attrib_definition_index_t GetDefinitionIndex() const = 0; // slot 0
    virtual const char* GetDefinitionName() const = 0;                // slot 1, returns +0x40: the name search server.dll:0x9bc91e
    virtual const char* GetDescriptionString() const = 0;             // slot 2, returns +0x30
    virtual const char* GetAttributeClass() const = 0;                // slot 3, returns +0x48
};

// members: constructor inlined in the map insert server.dll:0x9ca2f0, node copy 0x9d2870
class CEconItemAttributeDefinition : public IEconItemAttributeDefinition {
public:
    // src: RTTI - server.dll 0x9ca2f0 initializes the definition before NewNode.
    // The schema loader supplies the index, instance-data flag and bucket.
    CEconItemAttributeDefinition()
        : m_pAttrType(nullptr), m_bHidden(false), m_bWebSchemaOutputForced(false),
          m_bStoredAsInteger(false), m_bIsSetBonus(false), m_bIsUserGenerated(false),
          m_bCanAffectMarketName(true), m_iEffectType(0), m_iDescriptionFormat(0),
          m_bCanAffectRecipeComponentName(false) {}

    // Not virtual (the vtable has no slot for it) but written out: the purge of the attribute map stores the vtable of this class
    // into each element before it frees the node (server.dll:0x2979c9).
    ~CEconItemAttributeDefinition() {}

    attrib_definition_index_t GetDefinitionIndex() const override; // server.dll:0x9dac10
    const char* GetDefinitionName() const override;                // server.dll:0x9d7a00
    const char* GetDescriptionString() const override;             // server.dll:0x4ef380
    const char* GetAttributeClass() const override;                // server.dll:0x9d7a10

    void ClearStringCache() { m_iszAttributeClass = nullptr; } // public TF2 name

    attrib_definition_index_t m_nDefIndex;     // +0x08
    const ISchemaAttributeType* m_pAttrType;   // +0x10
    bool m_bHidden;                            // +0x18
    bool m_bWebSchemaOutputForced;             // +0x19
    bool m_bStoredAsInteger;                   // +0x1a
    bool m_bInstanceData;                      // +0x1b
    bool m_bIsSetBonus;                        // +0x1c
    bool m_bIsUserGenerated;                   // +0x1d
    bool m_bCanAffectMarketName;               // +0x1e
    uint32_t m_iEffectType;                    // +0x20 public TF2 name; "effect_type", client.dll:0x8fd00b
    uint32_t m_unAssetClassBucket;             // +0x24
    uint32_t m_iDescriptionFormat;             // +0x28 public TF2 name; "description_format", client.dll:0x8fd06c
    CUtlSymbolLarge m_sDescriptionString;      // +0x30
    CUtlSymbolLarge m_sArmoryDesc;             // +0x38 "armory_desc", server.dll:0x9a4b4b
    CUtlSymbolLarge m_sDefinitionName;         // +0x40
    CUtlSymbolLarge m_sAttributeClass;         // +0x48 "attribute_class", server.dll:0x9a4bfb
    bool m_bCanAffectRecipeComponentName;      // +0x50
    CUtlSymbolLarge m_iszAttributeClass;       // +0x58 public TF2 name: the cached class string, reset by CInventoryManager::GameInit (client.dll:0x8f2971)
};
static_assert(sizeof(CEconItemAttributeDefinition) == 0x60, "CEconItemAttributeDefinition size");

// src: schema server.dll CEconItemAttribute. The two networked fields
// are copied independently while each element keeps its own entity path.
class CEconItemAttribute {
public:
    using ThisClass = CEconItemAttribute;
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0: server.dll:0x9d7920

    CEconItemAttribute() : m_pChainEntity(nullptr), m_iAttributeDefinitionIndex(0xffff) {}
    CEconItemAttribute(const CEconItemAttribute& other) : CEconItemAttribute() {
        *this = other;
    }
    CEconItemAttribute& operator=(const CEconItemAttribute& other) {
        m_iAttributeDefinitionIndex = other.m_iAttributeDefinitionIndex;
        m_flValue = other.m_flValue;
        return *this;
    }

    // src: guess - forward changes to slot 20 when the entity and path permit it.
    void NetworkStateChanged(uint32_t offset, int index, ChangeAccessorFieldPathIndex_t) {
        if (m_pChainEntity && !(m_pChainEntity->m_pEntity->m_flags & 0x400)) {
            ChangeAccessorFieldPathIndex_t path = m_nPathIndex;
            if (static_cast<int16_t>(path.m_Value) != -1)
                m_pChainEntity->NetworkStateChanged(offset, index, path);
        }
    }

    const CEconItemAttributeDefinition* GetStaticData() const {
        CEconItemSchema* pSchema = ItemSystem()->GetItemSchema();
        return pSchema->GetAttributeDefinition(m_iAttributeDefinitionIndex);
    }

    CBaseEntity* m_pChainEntity;
    ChangeAccessorFieldPathIndex_t m_nPathIndex;
    // src: guess - unsigned index with the invalid sentinel 0xffff. The schema
    // gives a two-byte span and the copy initializes the index to 65535.
    CNetworkVar(uint16_t, m_iAttributeDefinitionIndex);
    CNetworkVar(float, m_flValue);
};
static_assert(sizeof(CEconItemAttribute) == 0x18, "CEconItemAttribute schema layout");
static_assert(offsetof(CEconItemAttribute, m_iAttributeDefinitionIndex) == 0x12, "CEconItemAttribute schema layout");
static_assert(offsetof(CEconItemAttribute, m_flValue) == 0x14, "CEconItemAttribute schema layout");

class CAttributeList {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0: server.dll:0x9d7a20

    void IterateAttributes(IEconItemAttributeIterator* pIterator) const; // public SDK econ_item_view.h; expanded in server.dll:0x9c7a20
    const CEconItemAttribute* GetAttributeByID(int iID) const; // server.dll:0x9c8800 / client.dll:0x933f40

    CUtlVector<CEconItemAttribute> m_Attributes; // +0x08 (first member of the 72-byte networked vector in the schema)
};
