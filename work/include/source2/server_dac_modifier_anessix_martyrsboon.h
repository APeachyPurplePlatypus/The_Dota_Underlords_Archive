#pragma once
// src: RTTI (.?AVCDAC_Modifier_AnessixMartyrsBoon@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("hp_regen" +0x840, "hype_pct" +0x848, "attack_damage_bonus" +0x84c, read by OnCreated
//      server.dll:0x35d060, slot 68); slot 75 (0x35d840) clears m_bHealing when the caster has
//      "end_of_medicine_talent".
// Standalone Source 2 server CDAC_Modifier_AnessixMartyrsBoon header.

#include <stddef.h>
#include <stdint.h>

#include "dac_modifier.h"

// ---- CDAC_Modifier_AnessixMartyrsBoon (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_AnessixMartyrsBoon : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // slot 67 (+0x218), server.dll:0x35d6e0 (347 B, chained)

    float m_flHpRegen;              // +0x840 ("hp_regen")
    int32_t m_nField844;            // +0x844 guess: name (no reader found in ctor 0x3632f0 or slots 67/68/75/95)
    int32_t m_nHypePct;             // +0x848 ("hype_pct")
    int32_t m_nAttackDamageBonus;   // +0x84c ("attack_damage_bonus")
    int32_t m_nField850;            // +0x850 guess: name (OnCreated reads "heal" into a local; no store found)
    bool m_bHealing;                // +0x854 guess: name (gates the hp_regen heal tick in OnIntervalThink)
};
static_assert(offsetof(CDAC_Modifier_AnessixMartyrsBoon, m_flHpRegen) == 0x840, "m_flHpRegen");
static_assert(offsetof(CDAC_Modifier_AnessixMartyrsBoon, m_bHealing) == 0x854, "m_bHealing");
static_assert(sizeof(CDAC_Modifier_AnessixMartyrsBoon) == 0x858, "size");
