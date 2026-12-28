#pragma once
// src: RTTI (.?AVCDAC_Modifier_VoidSpirit_Dissimilate@@, .?AVCDAC_Modifier_Synergy_Magus@@,
//            .?AVCDAC_Modifier_Synergy_Rogue@@, .?AVCDAC_Modifier_Synergy_DemonHunter@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      imp (tier0.dll!g_pMemAlloc);
//      reads dac_modifier.h and tier0_memalloc.h read-only.
// Initial values: the constructors expanded in CModifierFactory<T>::CreateNewModifier (server.dll:0x1e1850, 0x367570, 0x367840, 0x369cd0).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"
#include "dac_modifier.h"
#include "../../src/server.dll/include/i2_dac_modifier_synergy.h"

void* operator new(size_t nSize);                        // src: server.dll:0xb7eff0
void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

// ---- CDAC_Modifier_VoidSpirit_Dissimilate (server.dll:0x1f8130, 296 B, sizeof 0x8a0) ----
class CDAC_Modifier_VoidSpirit_Dissimilate : public CDAC_Modifier {
public:
    CDAC_Modifier_VoidSpirit_Dissimilate();  // inline, defined in work/src/tus/server_dac_modifier_dtors.cpp; expanded in 0x1e1850
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x164790
    void OpenPortals();                      // src: server.dll:0x166120; guess: name (called once by OnCreated, fills m_vecPortals and m_vecFX)

    float m_flDisappearDuration;                              // +0x840 (key "disappear_duration")
    int32_t m_nBonusDamage;                                   // +0x844 (key "bonus_damage")
    int32_t m_nDamageDistance;                                // +0x848 (key "damage_distance")
    int32_t m_nArmorReduction;                                // +0x84c (key "armor_reduction")
    float m_flArmorReductionDuration;                         // +0x850 (key "armor_reduction_duration")
    int32_t m_nPhase = 0;                                     // +0x854 guess: name (0, 1, 2; server.dll:0x164bd0)
    float m_flReappearTime;                                   // +0x858 guess: name
    float m_flPhaseThinkInterval;                             // +0x85c guess: name (copied to m_flThinkInterval); starts as the exit animation duration
    int32_t m_nPhaseState4 = 0;                               // +0x860
    CUtlVector<int32_t> m_vecPortals;                     // +0x868..+0x880
    CUtlVector<int32_t> m_vecFX;                          // +0x880..+0x898
    const char* m_pszDestinationEffect = "particles/units/heroes/hero_void_spirit/void_spirit_astral_step_destination.vpcf"; // +0x898 guess: name
};
static_assert(offsetof(CDAC_Modifier_VoidSpirit_Dissimilate, m_nPhase) == 0x854, "VoidSpirit_Dissimilate::m_nPhase");
static_assert(offsetof(CDAC_Modifier_VoidSpirit_Dissimilate, m_vecPortals) == 0x868, "VoidSpirit_Dissimilate::m_vecPortals");
static_assert(offsetof(CDAC_Modifier_VoidSpirit_Dissimilate, m_vecFX) == 0x880, "VoidSpirit_Dissimilate::m_vecFX");
static_assert(sizeof(CDAC_Modifier_VoidSpirit_Dissimilate) == 0x8a0, "CDAC_Modifier_VoidSpirit_Dissimilate size");

// ---- CDAC_Modifier_Synergy_Magus (server.dll:0x3770b0, 296 B, sizeof 0x888) ----
class CDAC_Modifier_Synergy_Magus : public CDAC_Modifier_Synergy {
public:
    bool m_bSynergyState2 = false;                             // +0x850
    CUtlVector<int32_t> m_vecSpecial0;                    // +0x858..+0x870
    CUtlVector<int32_t> m_vecSpecial1;                    // +0x870..+0x888
};
static_assert(offsetof(CDAC_Modifier_Synergy_Magus, m_vecSpecial0) == 0x858, "Synergy_Magus::m_vecSpecial0");
static_assert(offsetof(CDAC_Modifier_Synergy_Magus, m_vecSpecial1) == 0x870, "Synergy_Magus::m_vecSpecial1");
static_assert(sizeof(CDAC_Modifier_Synergy_Magus) == 0x888, "CDAC_Modifier_Synergy_Magus size");

// ---- CDAC_Modifier_Synergy_Rogue (server.dll:0x377be0, 296 B, sizeof 0x880) ----
class CDAC_Modifier_Synergy_Rogue : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecSpecial0;                    // +0x850..+0x868
    CUtlVector<int32_t> m_vecSpecial1;                    // +0x868..+0x880
};
static_assert(offsetof(CDAC_Modifier_Synergy_Rogue, m_vecSpecial0) == 0x850, "Synergy_Rogue::m_vecSpecial0");
static_assert(offsetof(CDAC_Modifier_Synergy_Rogue, m_vecSpecial1) == 0x868, "Synergy_Rogue::m_vecSpecial1");
static_assert(sizeof(CDAC_Modifier_Synergy_Rogue) == 0x880, "CDAC_Modifier_Synergy_Rogue size");

// ---- CDAC_Modifier_Synergy_DemonHunter (server.dll:0x3784a0, 296 B, sizeof 0x888) ----
class CDAC_Modifier_Synergy_DemonHunter : public CDAC_Modifier_Synergy {
public:
    CDAC_NPC* GetRedirectedTarget(CDAC_NPC* pTarget) override; // slot 91: server.dll:0x33a5e0

    CUtlVector<int32_t> m_vecSpecial0;                    // +0x850..+0x868
    CUtlVector<int32_t> m_vecSpecial1;                    // +0x868..+0x880
    bool m_bCritAttack;                                        // +0x880 guess: set by the ON_ATTACK_RECORD handler 0x339d60, read by
                                                               //        ON_ATTACK_LANDED 0x33a060, cleared when the parent's attack fails

    // src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_FAIL; registered at +0x570 by FUN_339700 (DeclareFunctions)
    CModifierFunctionResult OnAttackFail(const CModifierParams& params);       // server.dll:0x33a140 (419 B)
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED; registered at +0x568 by FUN_339700 (DeclareFunctions)
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);     // server.dll:0x33a060 (221 B)
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_RECORD; registered at +0x550 by FUN_339700 (DeclareFunctions)
    CModifierFunctionResult OnAttackRecord(const CModifierParams& params);     // server.dll:0x339d60 (761 B)
    // src: schema enum modifierfunction MODIFIER_PROPERTY_TOTALDAMAGEOUTGOING_PERCENTAGE
    CModifierFunctionResult GetModifierTotalDamageOutgoing_Percentage(const CModifierParams& params); // server.dll:0x33a2f0 (741 B)
};
static_assert(offsetof(CDAC_Modifier_Synergy_DemonHunter, m_bCritAttack) == 0x880, "Synergy_DemonHunter::m_bCritAttack");
static_assert(offsetof(CDAC_Modifier_Synergy_DemonHunter, m_vecSpecial0) == 0x850, "Synergy_DemonHunter::m_vecSpecial0");
static_assert(offsetof(CDAC_Modifier_Synergy_DemonHunter, m_vecSpecial1) == 0x868, "Synergy_DemonHunter::m_vecSpecial1");
static_assert(sizeof(CDAC_Modifier_Synergy_DemonHunter) == 0x888, "CDAC_Modifier_Synergy_DemonHunter size");
