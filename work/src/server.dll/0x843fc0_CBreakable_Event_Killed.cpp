// src: RTTI .?AVCPhysBox@@ slot 98 (CBreakable body): CBaseEntity::Event_Killed (0x7d1c30) without the removal.
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_breakable.h"
#include "include/server_take_damage_mode.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_lifeState)

// public Source SDK const.h
enum { LIFE_DEAD = 2 };

// server.dll:0x843fc0 (337 B)
void CBreakable::Event_Killed(const CTakeDamageInfo& info) {
    CBaseEntity* pAttacker = EntityInstanceFromHandle(g_pEntityList, info.m_hAttacker);
    if (pAttacker)
        pAttacker->Event_KilledOther(this, info);

    SetTakeDamage(this, DAMAGE_NO);
    SetNetworkVar<CBaseEntity_NetworkVar_m_lifeState>(m_lifeState, static_cast<uint8_t>(LIFE_DEAD));
}
