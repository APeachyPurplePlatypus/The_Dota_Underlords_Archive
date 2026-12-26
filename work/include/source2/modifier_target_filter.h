#pragma once
// src: guess - modifier target filter entry, host.dll:0x1b5590 reads
// target_unit_name through the definition lookup interface and target_team
// (any=-1, home=2, away=3). Entries are copied in 16-byte strides.
// host.dll:0x1bddc0 defaults the pointer at +0 and team at +8 to zero.
#include <stdint.h>
#include <stddef.h>
#include "source2/tier1/utlvector.h"
struct ModifierTargetFilter_t {
    const void* m_pUnitDefinition;
    int32_t m_nTargetTeam;
    ModifierTargetFilter_t() : m_pUnitDefinition(nullptr), m_nTargetTeam(0) {}
};
static_assert(sizeof(ModifierTargetFilter_t) == 16, "filter size");
static_assert(offsetof(ModifierTargetFilter_t, m_nTargetTeam) == 8, "team offset");
