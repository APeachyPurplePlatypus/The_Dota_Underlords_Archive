#pragma once
// Response contexts of an entity (CBaseEntity::m_ResponseContexts).
// src: public Source SDK game/server/baseentity.h ResponseContext_t, baseentity.cpp FindContextByName / GetContextName / RemoveContext;
//      24-byte elements with the name first: server.dll:0x7ddbc0.
#include "server_entities.h"
#include "tier1/utlvector.h"

struct ResponseContext_t {
    CUtlSymbolLarge m_iszName;  // +0x00
    CUtlSymbolLarge m_iszValue; // +0x08
    float m_fExpirationTime;    // +0x10
};
static_assert(sizeof(ResponseContext_t) == 0x18, "ResponseContext_t size");

inline CUtlVector<ResponseContext_t>& EntityContexts(CBaseEntity* pEntity) { // guess: name (the member is declared untyped)
    return reinterpret_cast<CUtlVector<ResponseContext_t>&>(pEntity->m_ResponseContexts);
}
