#pragma once
// src: RTTI (.?AVCDAC_Modifier_SpiritBreaker_ChargeOfDarkness@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x2fc3c0, 0x2fc490);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDAC_Modifier_SpiritBreaker_ChargeOfDarkness game header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

struct CSBModifierKV;

CBaseEntity* Server_SBKVGetEntity(CSBModifierKV* pKV, const char* pszKey, CBaseEntity* pDefault); // src: server.dll:0xbe0bd0

// ---- CDAC_Modifier_SpiritBreaker_ChargeOfDarkness (server.dll game modifier) ----
class CDAC_Modifier_SpiritBreaker_ChargeOfDarkness {
public:
    virtual ~CDAC_Modifier_SpiritBreaker_ChargeOfDarkness();

    void OnCreated(CSBModifierKV* pKV); // server.dll:0x2fc3c0 (204 B)
    void OnRefresh(CSBModifierKV* pKV); // server.dll:0x2fc490 (212 B)

    uint8_t m_OpaqueBase08[0x50];  // +0x008..+0x058 // RULE-EXCEPTION: filler-member, opaque CDAC_Modifier base prefix before m_hCaster (+0x58)
    CBaseHandle m_hCaster;         // +0x058
    CBaseHandle m_hAbility;        // +0x05c
    CBaseHandle m_hParent;         // +0x060
    uint8_t m_OpaqueBase64[0x7dc]; // +0x064..+0x840 // RULE-EXCEPTION: filler-member, opaque CDAC_Modifier base state before m_pTarget (+0x840)
    CBaseEntity* m_pTarget;        // +0x840
};
static_assert(offsetof(CDAC_Modifier_SpiritBreaker_ChargeOfDarkness, m_hAbility) == 0x5c, "SBCharge::m_hAbility");
static_assert(offsetof(CDAC_Modifier_SpiritBreaker_ChargeOfDarkness, m_hParent) == 0x60, "SBCharge::m_hParent");
static_assert(offsetof(CDAC_Modifier_SpiritBreaker_ChargeOfDarkness, m_pTarget) == 0x840, "SBCharge::m_pTarget");
