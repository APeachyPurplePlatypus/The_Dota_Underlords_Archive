#pragma once
// src: RTTI (.?AVCDAC_Modifier_SwordsmanHat@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("synergy_priority", "add_synergy_on_equip");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_SwordsmanHat header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_SwordsmanHat (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_SwordsmanHat : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x283650 (99 B)

    int32_t m_nSynergyPriority;     // +0x840
    int32_t m_nAddedKeyword;        // +0x844
};
static_assert(offsetof(CDAC_Modifier_SwordsmanHat, m_nSynergyPriority) == 0x840, "m_nSynergyPriority");
static_assert(offsetof(CDAC_Modifier_SwordsmanHat, m_nAddedKeyword) == 0x844, "m_nAddedKeyword");
static_assert(sizeof(CDAC_Modifier_SwordsmanHat) == 0x848, "size");
