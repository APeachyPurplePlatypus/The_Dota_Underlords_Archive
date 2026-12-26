#pragma once
// Spirit alliance ("SpiritBrother") modifiers: per-hero particle selection.
// src: RTTI CDAC_Modifier_SpiritBrother_TriangleAttack / _JumpForTriangleAttack; strings
//      "npc_dota_hero_storm_spirit" ... "particles/gameplay/synergy/spirit/spirit_*_rope.vpcf".
#include <string.h>

#include "gm1_dac_unit_def.h"
#include "gm1_dac_entity_lookup.h"
#include "../../../include/source2/server_dac_modifier_simple_vanish.h"

// guess: name; string equality with the same-pointer shortcut the five-way hero chains expand to
// (server.dll 0x343350, 0x3446b0, 0x346af0, 0x346e80, 0x347210: `cmp rcx,rdx; je` before each strcmp call).
inline bool StringsEqual(const char* pszA, const char* pszB)
{
    return pszA == pszB || strcmp(pszA, pszB) == 0;
}

class CDAC_Modifier_SpiritBrother_JumpForTriangleAttack : public CDAC_Modifier_Assassin_SimpleVanish {
public:
    const char* GetVanishParticleName() override;  // 0x3446b0
    const char* GetAppearParticleName() override;  // 0x3446b0 (same address)

    // src: keys read by OnCreated (server.dll:0x344a40)
    Vector m_vecPosition1;     // +0x850 "position1"
    Vector m_vecPosition2;     // +0x85c "position2"
    Vector m_vecPosition3;     // +0x868 "position3"
    float m_flExplosionDelay;  // +0x874 "explosion_delay"
    int32_t m_nDamage;         // +0x878 "damage"
    float m_flDisableDuration; // +0x87c "disable_duration"
};
static_assert(sizeof(CDAC_Modifier_SpiritBrother_JumpForTriangleAttack) == 0x880, "CDAC_Modifier_SpiritBrother_JumpForTriangleAttack size");

class CDAC_Modifier_SpiritBrother_TriangleAttack : public CDAC_Modifier {
public:
    const char* GetStatusEffectName() override;    // 0x346af0
};

// Non-virtual particle name getters of the spirit modifiers (class membership not evidenced: called directly with a
// modifier in rcx). guess: names, from the particle files they return.
const char* SpiritBrother_GetGodrayParticleName(const CDAC_Modifier* pModifier); // server.dll:0x343350
const char* SpiritBrother_GetRopeParticleName(const CDAC_Modifier* pModifier);   // server.dll:0x346e80
const char* SpiritBrother_GetImpactParticleName(const CDAC_Modifier* pModifier); // server.dll:0x347210
