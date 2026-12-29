#pragma once
// src: schema and RTTI CDAC_Ability_Anessix_SummonGolem; the lists are named after the keys that server.dll:0x360720 loads
#include "server_entities.h"
#include "tier1/utlvector.h"

class CDAC_Ability_Anessix_SummonGolem : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override; // slot 220, server.dll:0x360a00

    CUtlVector<int32_t> m_vecSummonID; // +0x538
    CUtlVector<float> m_vecStunDuration; // +0x550
    CUtlVector<int32_t> m_vecRange;    // +0x568
};
static_assert(offsetof(CDAC_Ability_Anessix_SummonGolem, m_vecRange) == 0x568, "CDAC_Ability_Anessix_SummonGolem::m_vecRange");
