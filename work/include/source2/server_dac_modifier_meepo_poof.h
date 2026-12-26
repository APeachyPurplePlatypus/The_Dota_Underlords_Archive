#pragma once
// src: RTTI (.?AVCDAC_Modifier_Meepo_Poof_Teleport@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("damage", "radius");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_Meepo_Poof_Teleport header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

namespace DACMeepoPoofDetail {

void BaseVanishOnCreated(CDAC_Modifier* pSelf, KeyValues* pKV); // src: server.dll:0x18d460

} // namespace DACMeepoPoofDetail

// ---- CDAC_Modifier_Meepo_Poof_Teleport (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Meepo_Poof_Teleport : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x2ffb20 (103 B)

    uint64_t m_nVanishState840;     // +0x840
    uint64_t m_nVanishState848;     // +0x848
    int32_t m_nDamage;              // +0x850
    int32_t m_nRadius;              // +0x854
};
static_assert(offsetof(CDAC_Modifier_Meepo_Poof_Teleport, m_nDamage) == 0x850, "m_nDamage");
static_assert(offsetof(CDAC_Modifier_Meepo_Poof_Teleport, m_nRadius) == 0x854, "m_nRadius");
static_assert(sizeof(CDAC_Modifier_Meepo_Poof_Teleport) == 0x858, "size");
