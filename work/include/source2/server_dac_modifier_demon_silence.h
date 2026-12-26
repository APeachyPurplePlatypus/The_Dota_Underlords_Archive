#pragma once
// src: RTTI (.?AVCDAC_Modifier_DemonSilence@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("bonus_pct_per_demon", "demons", "silence");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_DemonSilence header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_DemonSilence (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_DemonSilence : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x3390e0 (107 B)
    void OnRefresh(KeyValues* pKV); // server.dll:0x339150 (109 B)

    int32_t m_nBonusPctPerDemon; // +0x840
    int32_t m_nDemons;           // +0x844
    bool m_bSilence;             // +0x848
};
static_assert(offsetof(CDAC_Modifier_DemonSilence, m_nBonusPctPerDemon) == 0x840, "CDAC_Modifier_DemonSilence::m_nBonusPctPerDemon");
static_assert(offsetof(CDAC_Modifier_DemonSilence, m_nDemons) == 0x844, "CDAC_Modifier_DemonSilence::m_nDemons");
static_assert(offsetof(CDAC_Modifier_DemonSilence, m_bSilence) == 0x848, "CDAC_Modifier_DemonSilence::m_bSilence");
static_assert(sizeof(CDAC_Modifier_DemonSilence) == 0x850, "CDAC_Modifier_DemonSilence size");
