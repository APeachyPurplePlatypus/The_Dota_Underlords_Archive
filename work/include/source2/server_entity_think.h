#pragma once
// The think functions of an entity as the server code calls them: a think belongs to a context, named by a string token; the
// empty token is the entity's own think. src: public Source SDK baseentity.h SetThink, SetNextThink, SetContextThink.
#include "source2/server_entities.h"

#define TICK_NEVER_THINK (-1) // public Source SDK

typedef void (CBaseEntity::*BASEPTR)(); // public Source SDK baseentity.h

struct ThinkContextToken {
    ThinkContextToken() : m_nHashCode(0) {}
    explicit ThinkContextToken(uint32_t nHashCode) : m_nHashCode(nHashCode) {}
    uint32_t m_nHashCode;
};

void Entity_SetNextThink(CBaseEntity* pSelf, float flThinkTime, ThinkContextToken context);                               // src: server.dll:0x3a5ac0
void Entity_SetThink(CBaseEntity* pSelf, BASEPTR pfnThink, float flNextThink, ThinkContextToken context, void* pExtra);    // src: server.dll:0x3a5850
