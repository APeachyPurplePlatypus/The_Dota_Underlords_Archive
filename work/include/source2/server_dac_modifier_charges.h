#pragma once
// src: RTTI (.?AVCDAC_Modifier_Charges@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("charges", "cooldown");
//      reads server_dac_modifier_batrider_napalm.h read-only.
// Standalone Source 2 server CDAC_Modifier_Charges header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_batrider_napalm.h"
#include "tier1/utlvector.h"

// ---- CDAC_Modifier_Charges (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Charges : public CDAC_Modifier {
public:
    bool ConsumeCharge() override; // src: guess - slot 85 spends a charge (0x29d230)
    void OnThink() override; // src: guess - slot 73 restores charges after cooldown (0x29d390)
    void OnCreated(KeyValues* pKV); // server.dll:0x29d1c0 (104 B)

    int32_t m_nCooldown;            // +0x840
    CUtlVector<float> m_vecChargeUseTimes; // +0x848, one timestamp per spent charge
};
static_assert(offsetof(CDAC_Modifier_Charges, m_nCooldown) == 0x840, "m_nCooldown");
static_assert(offsetof(CDAC_Modifier_Charges, m_vecChargeUseTimes) == 0x848, "m_vecChargeUseTimes");
