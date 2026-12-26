#pragma once
// src: RTTI (.?AVCDAC_Modifier_Dazzle_3star@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("modifier_dazzle_3star_dying");
//      reads server_dac_modifier_storm_ball_lightning.h read-only.
// Standalone Source 2 server CDAC_Modifier_Dazzle_3star header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_storm_ball_lightning.h"

// ---- CDAC_Modifier_Dazzle_3star (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Dazzle_3star : public CDAC_Modifier {
public:
    bool IsAuraEntity(CDAC_NPC* pUnit); // server.dll:0x175b90 (141 B)

    int32_t m_nAuraRadius;              // +0x840
    int32_t m_nAuraRadiusPad;           // +0x844
};
static_assert(offsetof(CDAC_Modifier_Dazzle_3star, m_nAuraRadius) == 0x840, "m_nAuraRadius");
static_assert(sizeof(CDAC_Modifier_Dazzle_3star) == 0x848, "size");
