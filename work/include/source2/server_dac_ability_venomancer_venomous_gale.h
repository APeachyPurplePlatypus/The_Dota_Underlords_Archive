#pragma once
// src: RTTI (.?AVCDAC_Ability_Venomancer_VenomousGale@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Ability_Venomancer_VenomousGale 0x630 [1 field], base CDAC_Ability 0x538);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDAC_Ability_Venomancer_VenomousGale header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"

// ---- CDAC_Ability_Venomancer_VenomousGale (schema server.dll.json: sizeof 0x630, 1 field, base CDAC_Ability 0x538) ----
class CDAC_Ability_Venomancer_VenomousGale : public CDAC_Ability {
public:
    void OnVenomousGaleTick(); // server.dll:0x11cba0 (103 B)
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // slot 255: server.dll:0x11d300

    CUtlVector<int32_t> m_vecProjectileDamage; // +0x538
    CUtlVector<int32_t> m_vecTickDamage;       // +0x550
    CUtlVector<float> m_vecTickDuration;     // +0x568
    CUtlVector<float> m_vecTickInterval;     // +0x580
    CUtlVector<int32_t> m_vecMovementSlow;     // +0x598
    CUtlVector<int32_t> m_vecAttackSlow;       // +0x5b0
    CUtlVector<int32_t> m_vecAbilityRange;     // +0x5c8
    CUtlVector<int32_t> m_vecProjectileWidth;  // +0x5e0
    CUtlVector<int32_t> m_vecProjectileRange;  // +0x5f8
    CUtlVector<int32_t> m_vecProjectileSpeed;  // +0x610
    float m_flLastBuffTime;              // +0x628
    uint32_t m_nBuffTimeAlign;           // +0x62c
};
static_assert(offsetof(CDAC_Ability_Venomancer_VenomousGale, m_flLastBuffTime) == 0x628, "m_flLastBuffTime");
static_assert(sizeof(CDAC_Ability_Venomancer_VenomousGale) == 0x630, "CDAC_Ability_Venomancer_VenomousGale size");
