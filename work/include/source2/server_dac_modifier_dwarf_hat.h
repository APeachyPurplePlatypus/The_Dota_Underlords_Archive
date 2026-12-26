#pragma once
// src: RTTI (.?AVCDAC_Modifier_DwarfHat@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("synergy_priority", "add_synergy_on_equip", "pierce_damage_pct");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_DwarfHat header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_DwarfHat (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_DwarfHat : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x25d1a0 (123 B)

    int32_t m_nSynergyPriority;     // +0x840
    int32_t m_nSynergyKeyword;      // +0x844
    int32_t m_nPierceDamagePct;     // +0x848
    int32_t m_nTailPad84c;          // +0x84c
};
static_assert(offsetof(CDAC_Modifier_DwarfHat, m_nSynergyPriority) == 0x840, "m_nSynergyPriority");
static_assert(offsetof(CDAC_Modifier_DwarfHat, m_nSynergyKeyword) == 0x844, "m_nSynergyKeyword");
static_assert(offsetof(CDAC_Modifier_DwarfHat, m_nPierceDamagePct) == 0x848, "m_nPierceDamagePct");
static_assert(sizeof(CDAC_Modifier_DwarfHat) == 0x850, "size");
