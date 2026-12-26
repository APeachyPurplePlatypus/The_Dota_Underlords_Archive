#pragma once
// src: RTTI .?AVCTriggerHurt@@; schema work/schemas/server.dll.json CTriggerHurt (sizeof 0x880, 14 fields,
//      base CBaseTrigger 0x7e0, whose m_hTouchingEntities +0x7c0 is a CUtlVector of entity handles).
// Fields declared up to the last one used (m_hurtEntities). include/CTriggerHurt.h declares the same class up to
// m_thinkAlways (do not include both). Entity handle lookups through include/w174_dac_entity_lookup.h.
#include "w174_dac_entity_lookup.h"
#include "../../../include/source2/server_trigger.h"

class CTriggerHurt : public CBaseTrigger {
public:
    // server.dll:0x9723e0: damages every touching entity for one period and returns how many were hurt
    // (SDK name HurtAllTouchers; called by the hurt think functions with their period).
    int32_t FUN_9723e0(float flPeriod);
    // server.dll:0x971a70: damages one entity, returns whether it was hurt (SDK name HurtEntity).
    bool FUN_971a70(CBaseEntity* pOther, float flDamage);

    // CBaseTrigger::m_hTouchingEntities (+0x7c0) as the handle vector it is (the shared header keeps it raw).
    const CUtlVector<CHandle<CBaseEntity>>* GetTouchingEntities() const {
        return reinterpret_cast<const CUtlVector<CHandle<CBaseEntity>>*>(&m_hTouchingEntities);
    }

    float m_flOriginalDamage;                          // +0x7e0
    float m_flDamage;                                  // +0x7e4
    float m_flDamageCap;                               // +0x7e8
    float m_flLastDmgTime;                             // +0x7ec
    float m_flForgivenessDelay;                        // +0x7f0
    uint32_t m_bitsDamageInflict;                      // +0x7f4
    int32_t m_damageModel;                             // +0x7f8
    uint32_t m_bNoDmgForce;                            // +0x7fc
    Vector m_vDamageForce;                             // +0x800
    bool m_thinkAlways;                                // +0x80c
    float m_hurtThinkPeriod;                           // +0x810
    CTriggerIOOutput m_OnHurt;                         // +0x818
    CTriggerIOOutput m_OnHurtPlayer;                   // +0x840
    CUtlVector<CHandle<CBaseEntity>> m_hurtEntities;   // +0x868
};
static_assert(offsetof(CTriggerHurt, m_flOriginalDamage) == 0x7e0, "CTriggerHurt::m_flOriginalDamage");
static_assert(offsetof(CTriggerHurt, m_damageModel) == 0x7f8, "CTriggerHurt::m_damageModel");
static_assert(offsetof(CTriggerHurt, m_thinkAlways) == 0x80c, "CTriggerHurt::m_thinkAlways");
static_assert(offsetof(CTriggerHurt, m_hurtThinkPeriod) == 0x810, "CTriggerHurt::m_hurtThinkPeriod");
static_assert(offsetof(CTriggerHurt, m_OnHurt) == 0x818, "CTriggerHurt::m_OnHurt");
static_assert(offsetof(CTriggerHurt, m_hurtEntities) == 0x868, "CTriggerHurt::m_hurtEntities");
static_assert(sizeof(CTriggerHurt) == 0x880, "CTriggerHurt size");

// guess: Source SDK triggers.h name (damage model 1 doubles the damage while it hurts and forgives it later).
enum { DAMAGEMODEL_NORMAL = 0, DAMAGEMODEL_DOUBLE_FORGIVENESS = 1 };
