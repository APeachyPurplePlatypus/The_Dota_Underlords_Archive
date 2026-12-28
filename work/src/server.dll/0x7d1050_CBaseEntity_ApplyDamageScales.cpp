// src: RTTI .?AVCBaseEntity@@ slot 30; the damage scaling that opens CBaseEntity::TakeDamage in the Source SDK
//      game/server/baseentity.cpp (attacker's scale, then the receiver's).
#include "source2/server_entity_handle_lookup.h"

// src: public Source SDK takedamageinfo.h GetAttacker, ScaleDamage
inline CBaseEntity* GetAttacker(const CTakeDamageInfo& info) {
    return EntityInstanceFromHandle(g_pEntityList, info.m_hAttacker);
}

inline void ScaleDamage(CTakeDamageInfo& info, float flScaleAmount) {
    info.m_flDamage *= flScaleAmount;
}

// server.dll:0x7d1050 (164 B)
void CBaseEntity::ApplyDamageScales(CTakeDamageInfo& info) {
    CBaseEntity* pAttacker = GetAttacker(info);
    if (pAttacker)
        ScaleDamage(info, pAttacker->GetAttackDamageScale(this));
    ScaleDamage(info, GetReceivedDamageScale(pAttacker));
}
