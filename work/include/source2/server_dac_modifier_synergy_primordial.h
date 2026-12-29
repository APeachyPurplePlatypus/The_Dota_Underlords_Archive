#pragma once
// src: RTTI CDAC_Modifier_Synergy_Primordial; members from the keys its OnCreated reads
#include "../../src/server.dll/include/i2_dac_modifier_synergy.h"
#include "server_dac_modifier_primordial_bonus.h"

class CModifierParams;
struct CModifierFunctionResult;

class CDAC_Modifier_Synergy_Primordial : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x33c220
    Vector FindEidolonSpawnPosition();       // server.dll:0x33c330; guess: name - an open board cell next to the caster
    CModifierFunctionResult OnDeath(const CModifierParams& params); // server.dll:0x33c600, MODIFIER_EVENT_ON_DEATH

    CUtlVector<int32_t> m_vecAmount; // +0x850 "amount"
    CUtlVector<int32_t> m_vecRank;   // +0x868 "rank"
    CUtlVector<int32_t> m_vecUnitID; // +0x880 "unitID"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Primordial, m_vecUnitID) == 0x880, "CDAC_Modifier_Synergy_Primordial::m_vecUnitID");
