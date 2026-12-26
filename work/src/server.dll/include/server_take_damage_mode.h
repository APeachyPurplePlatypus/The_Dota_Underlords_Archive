#pragma once
// A change of CBaseEntity::m_takedamage as the server code expands it: the networked member, then the attribute with the same value.
// src: server.dll:0x7d1c30, 0x843fc0 (Event_Killed), 0x8427c0 (CBreakable::UpdateHealth), 0x841fd0 (CBreakable::StartTouch).
#include "../../../include/source2/server_entity_attributes.h"
#include "networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_takedamage)

// public Source SDK const.h
enum { DAMAGE_NO = 0, DAMAGE_EVENTS_ONLY = 1, DAMAGE_YES = 2 };

// guess: name
inline void SetTakeDamage(CBaseEntity* pEntity, uint8_t nTakeDamage) {
    SetNetworkVar<CBaseEntity_NetworkVar_m_takedamage>(pEntity->m_takedamage, nTakeDamage);
    SetEntityAttribute(pEntity->m_pEntity, g_takeDamageAttribute, nTakeDamage);
}
