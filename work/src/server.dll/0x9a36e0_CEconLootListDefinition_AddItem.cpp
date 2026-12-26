// src: RTTI (.?AVCEconLootListDefinition@@ in server.dll & client.dll);
//      mirrors work/include/source2/econ_loot_list_definition.h read-only (m_vecItems +0x60,
//      m_flTotalWeight +0x80, m_vecWeights +0x88; Reset() matched at server.dll:0x9a38e0 / client.dll:0x8fbf50).
//      disasm server.dll:0x9a36e0..0x9a38da (5 chained chunks, 506 B).
// Canonical recipe: area=game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

class CEconLootListDefinition {
public:
    bool BAddWeightedItem(int32_t nItemDef, float flWeight);

    // layout mirrors work/include/source2/econ_loot_list_definition.h
    uint8_t m_OpaqueHead[0x60];   // +0x00..+0x60 // RULE-EXCEPTION: filler-member, opaque CEconLootListDefinition prefix (+0x00..+0x60)
    CUtlVector<int32_t> m_vecItems; // +0x60..+0x78
    uint8_t m_OpaqueMid[0x08];    // +0x78..+0x80 // RULE-EXCEPTION: filler-member, opaque CEconLootListDefinition field (+0x78..+0x80)
    float m_flTotalWeight;        // +0x80
    int32_t m_nReserved84;        // +0x84
    CUtlVector<float> m_vecWeights; // +0x88..+0xa0
};
static_assert(offsetof(CEconLootListDefinition, m_vecItems) == 0x60, "m_vecItems");
static_assert(offsetof(CEconLootListDefinition, m_flTotalWeight) == 0x80, "m_flTotalWeight");
static_assert(offsetof(CEconLootListDefinition, m_vecWeights) == 0x88, "m_vecWeights");

bool CEconLootListDefinition::BAddWeightedItem(int32_t nItemDef, float flWeight) {
    if (m_vecItems.IsValidIndex(m_vecItems.Find(nItemDef))) {
        return false;
    }
    m_vecItems.AddToTail(nItemDef);
    m_vecWeights.AddToTail(flWeight);
    m_flTotalWeight += flWeight;
    return true;
}
