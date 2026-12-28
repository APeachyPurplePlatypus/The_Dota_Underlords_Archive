#pragma once
// src: RTTI CDAC_Modifier_ElementalsMakeEidolons; the first two members from the keys its OnCreated reads (server.dll:0x245400)
#include "dac_modifier.h"

class CModifierParams;
struct CModifierFunctionResult;

class CDAC_Modifier_ElementalsMakeEidolons : public CDAC_Modifier {
public:
    Vector FindEidolonSpawnPosition();                              // server.dll:0x245450; guess: name as in CDAC_Modifier_Synergy_Primordial
    CModifierFunctionResult OnDeath(const CModifierParams& params); // server.dll:0x245920, MODIFIER_EVENT_ON_DEATH

    int32_t m_nAmount;       // +0x840 "amount"
    int32_t m_nRank;         // +0x844 "rank"
    int32_t m_nSummonUnitID; // +0x848 guess: name
};
static_assert(offsetof(CDAC_Modifier_ElementalsMakeEidolons, m_nSummonUnitID) == 0x848, "m_nSummonUnitID");
