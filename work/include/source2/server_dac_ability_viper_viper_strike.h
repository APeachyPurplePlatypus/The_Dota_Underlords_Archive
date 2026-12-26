#pragma once
// src: RTTI .?AVCDAC_Ability_Viper_ViperStrike@@ (vtable server.dll:0xd1a100, 271 slots, base CDAC_Ability); schema
//      work/schemas/server.dll.json (CDAC_Ability_Viper_ViperStrike 0x5e8); Spawn server.dll:0xdb830 loads the
//      ability keys into +0x540..+0x5d0; +0x538 is passed to the particle manager's DestroyParticle (0xdc9c0).
// Owner: worker ab2 (2026-11-29).
#include "server_entities.h"
#include "server_dac_particlemgr.h"

class CDAC_Ability_Viper_ViperStrike : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xdb830
    void* FindBestTarget() override;                         // slot 218: server.dll:0xdbba0
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;        // slot 219: server.dll:0xdbcc0
    void OnAbilityPhaseStart() override;                     // slot 243: server.dll:0xdbd70
    void OnSpellStart() override;                            // slot 245: server.dll:0xdc1f0
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // slot 255: server.dll:0xdc9b0

    ParticleIndex_t m_nFXIndex;               // +0x538 src: schema field m_nFXIndex (released when the projectile lands)
    CUtlVector<float> m_vecDuration;          // +0x540 src: ability key "duration"
    CUtlVector<int32_t> m_vecDamage;          // +0x558 src: ability key "damage"
    CUtlVector<int32_t> m_vecBonusMovementSpeed; // +0x570 src: ability key "bonus_movement_speed"
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x588 src: ability key "bonus_attack_speed"
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x5a0 src: ability key "projectile_speed"
    CUtlVector<int32_t> m_vecMaxCharges;      // +0x5b8 src: ability key "max_charges"
    CUtlVector<float> m_vecChargeRestoreTime; // +0x5d0 src: ability key "charge_restore_time"
};
static_assert(offsetof(CDAC_Ability_Viper_ViperStrike, m_vecDuration) == 0x540, "m_vecDuration");
static_assert(offsetof(CDAC_Ability_Viper_ViperStrike, m_vecChargeRestoreTime) == 0x5d0, "m_vecChargeRestoreTime");
static_assert(sizeof(CDAC_Ability_Viper_ViperStrike) == 0x5e8, "CDAC_Ability_Viper_ViperStrike size");
