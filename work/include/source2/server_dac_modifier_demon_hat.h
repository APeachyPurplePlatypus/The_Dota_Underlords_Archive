#pragma once
// src: RTTI (.?AVCDAC_Modifier_DemonHat@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("attack_speed", "synergy_priority", "add_synergy_on_equip");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_DemonHat header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_DemonHat (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_DemonHat : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x25aba0 (123 B)

    int32_t m_nAttackSpeed;         // +0x840
    int32_t m_nSynergyPriority;     // +0x844
    int32_t m_nSynergyKeyword;      // +0x848
    int32_t m_nTailPad84c;          // +0x84c
};
static_assert(offsetof(CDAC_Modifier_DemonHat, m_nAttackSpeed) == 0x840, "m_nAttackSpeed");
static_assert(offsetof(CDAC_Modifier_DemonHat, m_nSynergyPriority) == 0x844, "m_nSynergyPriority");
static_assert(offsetof(CDAC_Modifier_DemonHat, m_nSynergyKeyword) == 0x848, "m_nSynergyKeyword");
static_assert(sizeof(CDAC_Modifier_DemonHat) == 0x850, "size");
