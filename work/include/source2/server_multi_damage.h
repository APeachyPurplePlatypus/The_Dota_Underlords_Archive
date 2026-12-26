#pragma once
// src: public Source SDK game/shared/takedamageinfo.h CMultiDamage; data description server.dll:0x084b60 (m_hTarget at +0x98);
//      server.dll:0x96afd0 (ApplyMultiDamage)
#include "server_entities.h"
#include "entity_handle_parts.h"
#include "takedamageinfo.h"

class CMultiDamage : public CTakeDamageInfo {
public:
    void Init(CBaseEntity* pTarget, CBaseEntity* pInflictor, CBaseEntity* pAttacker, CBaseEntity* pWeapon, const Vector& damageForce,
              const Vector& damagePosition, const Vector& reportedPosition, float flDamage, int bitsDamageType, int iKillType) {
        SetHandlePartsFromEntity(m_hTarget, pTarget);
        CTakeDamageInfo::Init(pInflictor, pAttacker, pWeapon, damageForce, damagePosition, reportedPosition, flDamage, bitsDamageType, iKillType);
    }

    CHandle<CBaseEntity> m_hTarget; // +0x98
};
static_assert(sizeof(CMultiDamage) == 0xa0, "CMultiDamage size");

extern CMultiDamage g_MultiDamage; // src: server.dll:0x11fa880

// src: public Source SDK takedamageinfo.cpp; expanded in ApplyMultiDamage
inline void ClearMultiDamage() {
    g_MultiDamage.Init(nullptr, nullptr, nullptr, nullptr, vec3_origin, vec3_origin, vec3_origin, 0, 0, 0);
}

void ApplyMultiDamage(); // src: server.dll:0x96afd0
