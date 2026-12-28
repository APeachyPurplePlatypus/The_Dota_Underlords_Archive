#pragma once
// src: schema and RTTI CDAC_Ability_Earth_Spirit_Geomagnetic_Grip; the lists are named after the keys its Spawn reads
#include "server_entities.h"
#include "particle_index.h"
#include "tier1/utlvector.h"

class CDAC_Ability_Earth_Spirit_Geomagnetic_Grip : public CDAC_Ability {
public:
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // slot 255, server.dll:0x163800

    int32_t m_iProjectile;                   // +0x538
    ParticleIndex_t m_nFXIndex;              // +0x53c
    CUtlVector<float> m_vecSpeed;            // +0x540
    CUtlVector<int32_t> m_vecWidth;          // +0x558
    CUtlVector<int32_t> m_vecDamage;         // +0x570
    CUtlVector<float> m_vecSilenceDuration;  // +0x588
    CUtlVector<float> m_vecStunDuration;     // +0x5a0
};
static_assert(offsetof(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip, m_nFXIndex) == 0x53c, "m_nFXIndex");
static_assert(sizeof(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip) == 0x5b8, "CDAC_Ability_Earth_Spirit_Geomagnetic_Grip size");
