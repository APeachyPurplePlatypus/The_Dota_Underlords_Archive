#pragma once
// src: RTTI (.?AVCDAC_Modifier_Anessix_EnthrallTargeting@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("target");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_Anessix_EnthrallTargeting header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_Anessix_EnthrallTargeting (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Anessix_EnthrallTargeting : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x35ead0 (127 B)

    void OnIntervalThink() override; // server.dll:0x35eb70 (649 B)

    CBaseHandle m_hTarget;          // +0x840
    bool m_bCanReachTarget;         // +0x844 guess: name
    int32_t m_nMaxDistance;         // +0x848 guess: name (compared with the path length)
};
static_assert(offsetof(CDAC_Modifier_Anessix_EnthrallTargeting, m_hTarget) == 0x840, "m_hTarget");
static_assert(offsetof(CDAC_Modifier_Anessix_EnthrallTargeting, m_bCanReachTarget) == 0x844, "m_bCanReachTarget");
static_assert(offsetof(CDAC_Modifier_Anessix_EnthrallTargeting, m_nMaxDistance) == 0x848, "m_nMaxDistance");
static_assert(sizeof(CDAC_Modifier_Anessix_EnthrallTargeting) == 0x850, "size");
