#pragma once
// src: RTTI (.?AVCDAC_Modifier_Pangolier_ShieldCrash_Targeting@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("target");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_Pangolier_ShieldCrash_Targeting header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_Pangolier_ShieldCrash_Targeting (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Pangolier_ShieldCrash_Targeting : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x309730 (114 B)
    CDAC_NPC* GetTarget();          // server.dll:0x309960 (218 B)
    CModifierFunctionResult FUN_3097d0(const CModifierParams& params); // server.dll:0x3097d0 MODIFIER_EVENT_ON_VALIDATE_TARGET_REPORT_INVALID (DeclareFunctions 0x3097b0)

    CBaseHandle m_hTarget; // +0x840
};
static_assert(offsetof(CDAC_Modifier_Pangolier_ShieldCrash_Targeting, m_hTarget) == 0x840, "m_hTarget");
static_assert(sizeof(CDAC_Modifier_Pangolier_ShieldCrash_Targeting) == 0x848, "size");
