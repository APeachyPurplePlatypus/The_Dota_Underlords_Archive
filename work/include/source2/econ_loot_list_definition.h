#pragma once
// src: RTTI (.?AVCEconLootListDefinition@@ in server.dll & client.dll);
//      imp:tier0.dll!g_pMemAlloc; disasm server.dll:0x9a38e0 & client.dll:0x8fbf50 (135 B x2 = 270 B, exact-refs).
// Canonical Source 2 CEconLootListDefinition header (reads frozen tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "econ_item.h" // CEconItemAttrEntry
#include "tier0_memalloc.h"
#include "tier1_containers.h" // CUtlSymbolLarge
#include "tier1/utlvector.h"

class CUtlString;
class KeyValues;

// guess: names. One 0x38-byte entry of the vector at +0x08 (server.dll:0x9a2ed0 hands out its first three fields;
// server.dll:0x9d48b0 / client.dll:0x92c360 default-construct the five CUtlSymbolLarge fields at +0x08..+0x30;
// server.dll:0x9cb010 / client.dll:0x921f00 copy float +0x00, bool +0x04, CUtlSymbolLarge +0x08/+0x10, bool +0x18,
// and CUtlSymbolLarge +0x20/+0x28/+0x30).
struct LootListAdditionalDrop_t {
    float m_flChance;                  // +0x00 guess: name (returned by GetAdditionalDrop)
    bool m_bApplyToAll;                // +0x04 guess: name
    CUtlSymbolLarge m_sLootList;       // +0x08 guess: name
    CUtlSymbolLarge m_sItem;           // +0x10 guess: name
    bool m_bRequireAll;                // +0x18 guess: name
    CUtlSymbolLarge m_sRequiredEvent;  // +0x20 guess: name
    CUtlSymbolLarge m_sRequiredAttr;   // +0x28 guess: name
    CUtlSymbolLarge m_sExtraTag;       // +0x30 guess: name
};
static_assert(sizeof(LootListAdditionalDrop_t) == 0x38, "LootListAdditionalDrop_t size");

// guess: names. One 0x40-byte heap-allocated bucket pointed to by m_pSubLists[0..3]
// (destroyed and operator-deleted with size 0x40 in ~CEconLootListDefinition, server.dll:0x99fdb0 / client.dll:0x8f8440).
struct LootListBucket_t {
    CUtlVector<void*> m_vecEntries;  // +0x00..+0x17
    CUtlVector<void*> m_vecSubLists; // +0x18..+0x2f
    uint64_t m_nReserved30;          // +0x30
    uint64_t m_nReserved38;          // +0x38
};
static_assert(sizeof(LootListBucket_t) == 0x40, "LootListBucket_t size");

// src: RTTI .?AVIEconLootListDefinition@@ (vtables server.dll:0xf98378 / client.dll:0xeaad20, 14 slots); slot 0..2 as in
//      the public TF2 / CS:GO econ_item_schema.h interface, the other names are guesses.
class IEconLootListDefinition {
public:
    virtual const char* GetName() const = 0;                 // slot 0: server.dll:0x9d7a00
    virtual const CUtlVector<uint32_t>& GetItemDefs() const = 0; // slot 1: server.dll:0x9d79f0 guess: name
    virtual float GetItemWeight(int iIndex) const = 0;       // slot 2: server.dll:0x9d79e0 guess: name
    virtual KeyValues* CreateItemWeightKeyValues() const = 0; // slot 3: server.dll:0x9a3090 guess: name
    virtual bool BIsUserFacing() const = 0;                  // slot 4: server.dll:0x761c00 (byte +0xb8) guess: name
    virtual int GetAdditionalDropCount() const = 0;          // slot 5: server.dll:0x742bb0 guess: name
    virtual bool GetAdditionalDrop(int iIndex, CUtlString* pName, CUtlString* pListName, int* pValue) const = 0; // slot 6: server.dll:0x9a2ed0 guess: name
};

class CEconLootListDefinition : public IEconLootListDefinition {
public:
    CEconLootListDefinition();  // server.dll 0x99fc70
    ~CEconLootListDefinition(); // server.dll 0x99fdb0
    const char* GetName() const override;
    const CUtlVector<uint32_t>& GetItemDefs() const override;
    float GetItemWeight(int iIndex) const override;
    KeyValues* CreateItemWeightKeyValues() const override; // server.dll:0x9a3090, client.dll:0x8fb700
    bool BIsUserFacing() const override;
    int GetAdditionalDropCount() const override;
    bool GetAdditionalDrop(int iIndex, CUtlString* pName, CUtlString* pListName, int* pValue) const override; // server.dll:0x9a2ed0, client.dll:0x8fb540

    CUtlVector<LootListAdditionalDrop_t> m_vecAdditionalDrops; // +0x08 guess: name
    LootListBucket_t* m_pSubLists[4]; // +0x20 guess: name (slots 8 / 9 index it, null-tested; deleted in ~CEconLootListDefinition)
    const char* m_pszName;        // +0x40
    void* m_pReserved48;          // +0x48
    void* m_pReserved50;          // +0x50
    void* m_pReserved58;          // +0x58
    CUtlVector<uint32_t> m_vecItems; // +0x60..+0x78 item definition indices
    uint8_t m_OpaqueMid[0x08];    // +0x78..+0x80 // RULE-EXCEPTION: filler-member, opaque CEconLootListDefinition field (+0x78..+0x80)
    int32_t m_nTotalWeight;       // +0x80
    int32_t m_nReserved84;        // +0x84
    CUtlVector<float> m_vecItemWeights; // +0x88..+0xa0 guess: name (parallel to m_vecItems)

    // src: guess - ctor initializes the final vector and flags, dtor frees +0xa8.
    CUtlVector<uint32_t> m_vecLootData; // +0xa0, element type inferred
    bool m_bUserFacing; // +0xb8, slot 4
    bool m_bListFlag1;
    bool m_bListFlag2;
    uint32_t m_nListValue1; // +0xbc
    uint32_t m_nListValue2; // +0xc0

    void Reset(); // src: server.dll:0x9a38e0, client.dll:0x8fbf50
    bool BInitFromKV(KeyValues* pKVLootList, class CEconItemSchema& schema, CUtlVector<CUtlString>* pVecErrors, bool bAllowUnknown); // src: server.dll:0x9a0340, client.dll:0x8f89d0
    void ReleaseSubList(uint32_t nIndex) { // guess: name; bounds check keeps ascending uint32_t loop in ~CEconLootListDefinition (server.dll:0x99fdb0)
        if (nIndex < 4) {
            delete m_pSubLists[nIndex];
            m_pSubLists[nIndex] = nullptr;
        }
    }
};
static_assert(offsetof(CEconLootListDefinition, m_pszName) == 0x40, "CEconLootListDefinition::m_pszName offset");
static_assert(offsetof(CEconLootListDefinition, m_vecItems) == 0x60, "CEconLootListDefinition::m_vecItems offset");
static_assert(offsetof(CEconLootListDefinition, m_nTotalWeight) == 0x80, "CEconLootListDefinition::m_nTotalWeight offset");
static_assert(offsetof(CEconLootListDefinition, m_vecItemWeights) == 0x88, "CEconLootListDefinition::m_vecItemWeights offset");
static_assert(sizeof(CEconLootListDefinition) == 0xc8, "CEconLootListDefinition size"); // node 0xe0 of m_mapLootLists

// public TF2 econ_item_schema.h: one attribute a loot list can add, with its weight
struct lootlist_attrib_t {
    // The schema argument is never read. server.dll:0x9a3970 / client.dll:0x8fbfe0
    bool BInitFromKV(const char* pszContext, KeyValues* pKVKey, class CEconItemSchema& pschema, CUtlVector<CUtlString>* pVecErrors);

    CEconItemAttrEntry m_staticAttrib; // +0x00 public TF2 name
    float m_flWeight;                  // +0x10 public TF2 name
};
static_assert(offsetof(lootlist_attrib_t, m_flWeight) == 0x10, "lootlist_attrib_t::m_flWeight offset");
