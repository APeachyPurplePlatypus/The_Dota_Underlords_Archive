// src: RTTI (.?AVCGunTarget@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_gun_target.h);
//      public Source SDK 2013 game/server/guntarget.cpp CGunTarget::Stop;
//      called by CGunTarget::OnTakeDamage (server.dll:0x866380).

#include "source2/server_gun_target.h"
#include "source2/server_entity_attributes.h"
#include "source2/networkvar_plain_member.h"

namespace {
NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_takedamage)

enum { DAMAGE_NO = 0 };

inline void SetTakeDamageMode(CBaseEntity* pEntity, uint8_t nTakeDamage) {
    SetNetworkVar<CBaseEntity_NetworkVar_m_takedamage>(pEntity->m_takedamage, nTakeDamage);
    SetEntityAttribute(pEntity->m_pEntity, g_takeDamageAttribute, nTakeDamage);
}
} // namespace

// server.dll:0x8662a0 (214 B)
void CGunTarget::Stop() {
    SetAbsVelocity(g_TriggerVec3Origin);
    SetMoveDoneTime(-1.0f);
    SetTakeDamageMode(this, DAMAGE_NO);
}
