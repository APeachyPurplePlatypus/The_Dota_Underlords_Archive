#pragma once
// Inline bodies of CTakeDamageInfo with Init and the default constructor expanded; takedamageinfo_ctor_inlines.h has the others.
// Include server_entities.h first (it defines CBaseEntity and vec3_origin, server.dll:0x12557a0). src: public Source SDK 2013
// game/shared/takedamageinfo.h / .cpp.
#include "takedamageinfo_ctor_inlines.h"

inline void CTakeDamageInfo::Init(CBaseEntity* pInflictor, CBaseEntity* pAttacker, CBaseEntity* pWeapon, const Vector& damageForce,
                                  const Vector& damagePosition, const Vector& reportedPosition, float flDamage, int bitsDamageType, int iCustomDamage) {
    m_nDamageTaken = 0;
    SetHandlePartsFromEntity(m_hInflictor, pInflictor);
    if (pAttacker)
        SetHandlePartsFromEntity(m_hAttacker, pAttacker);
    else
        SetHandlePartsFromEntity(m_hAttacker, pInflictor);

    SetHandlePartsFromEntity(m_hWeapon, pWeapon);

    m_flDamage = flDamage;
    m_flBaseDamage = BASEDAMAGE_NOT_SPECIFIED;
    m_bitsDamageType = bitsDamageType;
    m_iDamageCustom = iCustomDamage;
    m_flMaxDamage = flDamage;
    m_vecDamageForce = damageForce;
    m_vecDamagePosition = damagePosition;
    m_vecReportedPosition = reportedPosition;
    m_vecDamageDirection.x = m_vecDamageDirection.y = m_vecDamageDirection.z = 0.0f;
    m_iAmmoType = -1;
    m_flRadius = 0.0f;
    m_flOriginalDamage = 0.0f;
    m_pUnknown60 = nullptr;
    m_bCanBeBlocked = false;
    m_bCanHeadshot = true;
    m_flStabilityDamage = 0.0f;
    m_bitsDotaDamageType = 0;
    m_flCombatLogCreditFactor = 1.0f;
    m_nDACGlobalMeterEntity = 0;
    m_bAllowFriendlyFire = true;
    m_hScriptInstance = nullptr;
}

// src: the expansion in server.dll:0x7c1af6..0x7c1bb0
inline CTakeDamageInfo::CTakeDamageInfo() {
    Init(nullptr, nullptr, nullptr, vec3_origin, vec3_origin, vec3_origin, 0.0f, 0, 0);
}
