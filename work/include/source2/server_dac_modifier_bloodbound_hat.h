#pragma once
// src: RTTI (.?AVCDAC_Modifier_BloodboundHat@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("health_bonus", "synergy_priority", "keyword_to_add");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_BloodboundHat header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_BloodboundHat (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_BloodboundHat : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x236ca0 (123 B)

    int32_t m_nHealthBonus;         // +0x840
    int32_t m_nSynergyPriority;     // +0x844
    int32_t m_nSynergyKeyword;      // +0x848
    int32_t m_nTailPad84c;          // +0x84c
};
static_assert(offsetof(CDAC_Modifier_BloodboundHat, m_nHealthBonus) == 0x840, "m_nHealthBonus");
static_assert(offsetof(CDAC_Modifier_BloodboundHat, m_nSynergyPriority) == 0x844, "m_nSynergyPriority");
static_assert(offsetof(CDAC_Modifier_BloodboundHat, m_nSynergyKeyword) == 0x848, "m_nSynergyKeyword");
static_assert(sizeof(CDAC_Modifier_BloodboundHat) == 0x850, "size");
