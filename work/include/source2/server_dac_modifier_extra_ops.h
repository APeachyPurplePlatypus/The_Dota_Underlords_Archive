#pragma once
// src: RTTI (CDAC_Modifier_Synergy_Fallen_DamageBuff, CDAC_Modifier_Primordial_Slow in server.dll);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840, CDAC_NPC);
//      str ("bonus_damage_pct", "particles/gameplay/synergy/primordial/primordial_slow.vpcf",
//           "slow_attack_speed");
//      reads server_dac_modifier_jull_happyhour.h and server_dac_modifier_batrider_napalm.h read-only.
// Standalone Source 2 server DAC modifier OnCreated operations header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_batrider_napalm.h"
#include "server_dac_modifier_jull_happyhour.h"

// ---- 1. CDAC_Modifier_Synergy_Fallen_DamageBuffOps ----
class CDAC_Modifier_Synergy_Fallen_DamageBuffOps : public CDAC_Modifier {
public:
    int32_t m_nBonusDamagePct; // +0x840

    void OnCreated(KeyValues* pKV); // server.dll:0x34abd0 (59 B)
};
static_assert(offsetof(CDAC_Modifier_Synergy_Fallen_DamageBuffOps, m_nBonusDamagePct) == 0x840, "m_nBonusDamagePct");

// ---- 2. CDAC_Modifier_Primordial_SlowOps ----
class CDAC_Modifier_Primordial_SlowOps : public CDAC_Modifier {
public:
    int32_t m_nSlowAttackSpeed; // +0x840

    void OnCreated(KeyValues* pKV); // server.dll:0x33d780 (243 B)
};
static_assert(offsetof(CDAC_Modifier_Primordial_SlowOps, m_nSlowAttackSpeed) == 0x840, "m_nSlowAttackSpeed");
