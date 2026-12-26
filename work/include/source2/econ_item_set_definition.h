#pragma once
#include "econ_item_tools.h"

// src: RTTI CEconItemSetDefinition, server.dll vtable 0xf98450.
// src: guess - slots 0..2 return strings at +8/+16/+24. Slots 3 and 5 return
// definition indices by value (+0x38 and the vector at +0x20).
class CEconItemSetDefinition {
public:
    virtual const char* GetName() const;
    virtual const char* GetLocalizedName() const;
    virtual const char* GetDescription() const;
    virtual item_definition_index_t GetBundleItemDef() const;
    virtual int GetItemCount() const;
    virtual item_definition_index_t GetItemDef(int i) const;
    virtual uint8_t GetHighestItemRarity() const;
    virtual bool IsTestItemSet() const; // slot 7: client.dll:0x8f82f0 (bit 1 of +0x3d, key "is_test_item_set") guess: name
    virtual bool BInitFromKV(KeyValues* pKVItemSet, CEconItemSchema& schema, CUtlVector<CUtlString>* pVecErrors); // slot 8: public TF2 name; client.dll:0x912cb1

    // public TF2 struct and member names; written at client.dll:0x8f7c10 and 0x8f7c84
    struct itemset_attrib_t {
        uint16_t m_iAttribDefIndex;
        float m_flValue;
    };

    // src: construction client.dll:0x912ade..0x912b1d, destruction 0x913085..0x91313e. Public TF2 names where the role is the same.
    CEconItemSetDefinition()
        : m_iBundleItemDef(), m_unHighestRarity(0xff), m_bIsHiddenSet(false), m_bIsTestItemSet(false) {}

    CUtlSymbolLarge m_sName;                      // +0x08
    CUtlSymbolLarge m_sLocalizedName;             // +0x10
    CUtlSymbolLarge m_sDescription;               // +0x18
    CUtlVector<item_definition_index_t> m_iItemDefs; // +0x20
    item_definition_index_t m_iBundleItemDef;     // +0x38
    uint8_t m_unHighestRarity;                    // +0x3c guess: name
    bool m_bIsHiddenSet : 1;                      // +0x3d bit 0 public TF2 name; key "is_hidden_set", client.dll:0x8f7494
    bool m_bIsTestItemSet : 1;                    // +0x3d bit 1 guess: name; key "is_test_item_set", client.dll:0x8f74fb
    CUtlVector<itemset_attrib_t> m_iAttributes;   // +0x40
};
static_assert(sizeof(CEconItemSetDefinition) == 0x58, "CEconItemSetDefinition size");
