#pragma once
// item_definition_index_t, moved here from econ_item_tools.h so that the maps of econ_item_schema.h can be keyed by it.
#include <stdint.h>

#include "tier1/utlhashmaplarge.h" // HashFunctor

// src: RTTI .?AV?$CUIEvent1@Vitem_definition_index_t@@@panorama@@ (a class type in this build, 4 bytes);
//      server 0x9c2000 only matches with the class form (a plain uint32 typedef gives a different register allocation).
// guess: an explicit value constructor (the bonus-itemdef parser builds one from V_atoi).
#ifndef ITEM_DEFINITION_INDEX_T_DEFINED
#define ITEM_DEFINITION_INDEX_T_DEFINED
class item_definition_index_t {
public:
    item_definition_index_t() : m_nValue(0) {}
    explicit item_definition_index_t(uint32_t nValue) : m_nValue(nValue) {}
    // guess: the operand order, as in PlayerSlot_t (dac_player_slot.h): CUtlVector::Find of server.dll:0x1a17b0 and 0x1c5fa0
    // has the searched value on the left (`cmp ebx,[rax]`)
    bool operator==(const item_definition_index_t& other) const { return other.m_nValue == m_nValue; }
    bool operator<(const item_definition_index_t& other) const { return m_nValue < other.m_nValue; } // CDefLess of the test item map, client.dll:0x91216a
    uint32_t m_nValue;
};
#endif
static_assert(sizeof(item_definition_index_t) == 4, "item_definition_index_t size");

// the 32-bit mix, as for the integer types (the item map Find, client.dll:0x9222a0)
template <> struct HashFunctor<item_definition_index_t> {
    uint32_t operator()(const item_definition_index_t& key) const { return HashIntMix32(key.m_nValue); }
};
