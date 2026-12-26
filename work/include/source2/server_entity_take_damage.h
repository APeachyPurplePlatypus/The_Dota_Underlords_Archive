#pragma once
// CBaseEntity::TakeDamage, as the server code expands it at each call (30 places, e.g. server.dll:0x7f9885..0x7f98eb, 0x7d1163).
// With the ConVar "use_new_damage_system" an entity that has a damage component goes through the component.
#include "server_entities.h"
#include "server_entity_component.h"
#include "takedamageinfo.h"

class CDamageComponent; // schema server.dll.json

extern ConVar use_new_damage_system; // src: server.dll:0x127f440; str "use_new_damage_system"
extern int g_nDamageComponentIndex;  // src: server.dll:0x11f87d0; guess: name

#define EF_DELETE_IN_PROGRESS (1 << 9) // public Source 2 SDK entityidentity.h

// guess: name (public Source 2 SDK tests the identity flag directly)
inline bool IsDeleteInProgress(const CEntityIdentity* pIdentity) { return (pIdentity->m_flags & EF_DELETE_IN_PROGRESS) != 0; }

// guess: name
inline uint16_t DamageComponentOffset(const CEntityIdentity* pIdentity) { return EntityComponentOffset(pIdentity, g_nDamageComponentIndex); }

// guess: name. The component is a member of the entity, unlike the body component, which is a pointer. The one expression is needed:
// with early returns or with the offset in a local the users 0x7f9830, 0x8f29f0 and 0x81b100 get other registers.
inline CDamageComponent* GetDamageComponent(const CEntityIdentity* pIdentity) {
    return pIdentity && use_new_damage_system.GetBool() && pIdentity->m_pInstance && DamageComponentOffset(pIdentity) != INVALID_COMPONENT_OFFSET
        ? reinterpret_cast<CDamageComponent*>(reinterpret_cast<uint8_t*>(pIdentity->m_pInstance) + DamageComponentOffset(pIdentity))
        : nullptr;
}

inline int CBaseEntity::TakeDamage(const CTakeDamageInfo& info) {
    if (!IsDeleteInProgress(m_pEntity)) {
        if (GetDamageComponent(m_pEntity))
            return TakeDamageNew(info);
        return TakeDamageOld(info);
    }
    return 0;
}
