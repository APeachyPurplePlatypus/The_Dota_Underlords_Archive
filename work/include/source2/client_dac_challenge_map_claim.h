#pragma once
// src: schema (work/schemas/client.dll.json: C_DAC_ChallengeMapClaim sizeof 0xb30 [1 field])
//      RTTI (.?AVC_DAC_ChallengeMapClaim@@ in client.dll:0x61bd90)
//      str "models/props_teams/banner_radiant.vmdl" @ 0xe25d30
// Canonical Source 2 C_DAC_ChallengeMapClaim header (reads client_props.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_props.h"

struct CClaimBannerConVar {
    uint8_t m_Opaque00[0x54]; // +0x00..+0x54 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before float value (+0x54)
    float m_flValue;          // +0x54
};
static_assert(offsetof(CClaimBannerConVar, m_flValue) == 0x54, "CClaimBannerConVar::m_flValue");

extern CClaimBannerConVar* g_pClaimBannerScaleConVar; // src: client.dll:0x11549d8
extern void ClaimBanner_SetModel(C_BaseModelEntity* pEnt, const char* pszModel); // src: client.dll:0x6000c0
extern void ClaimBanner_BaseSpawn(C_DynamicProp* pEnt, CEntityKeyValues* pKV);   // src: client.dll:0x6e3cb0

class C_DAC_ChallengeMapClaim : public C_DynamicProp {
public:
    CUtlSymbolLarge m_iszClaimName; // +0xb18 (schema span 24 B: +0xb18..+0xb30)
    uint32_t m_nReservedB20;        // +0xb20
    int32_t m_nClaimIndex;          // +0xb24
    uint64_t m_nReservedB28;        // +0xb28

    void OnSpawn(CEntityKeyValues* pKV); // src: client.dll:0x61bd90
};
static_assert(offsetof(C_DAC_ChallengeMapClaim, m_iszClaimName) == 0xb18, "C_DAC_ChallengeMapClaim::m_iszClaimName");
static_assert(offsetof(C_DAC_ChallengeMapClaim, m_nClaimIndex) == 0xb24, "C_DAC_ChallengeMapClaim::m_nClaimIndex");
static_assert(sizeof(C_DAC_ChallengeMapClaim) == 0xb30, "C_DAC_ChallengeMapClaim size");
