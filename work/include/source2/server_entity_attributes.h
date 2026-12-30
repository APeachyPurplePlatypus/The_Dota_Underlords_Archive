#pragma once
// Attributes of a server entity: a dictionary in its identity, made on first use.
// src: server.dll:0x7d1c30 and 0x843fc0 (CBaseEntity and CBreakable Event_Killed); the dictionary is saverestore_ops_p20.h.
#ifdef CLIENT_DLL
#include "source2/client_entities.h"
#else
#include "source2/server_entities.h"
#endif
#include "source2/saverestore_ops_p20.h"

// guess: name and layout. The dictionary key is the low 27 bits of the attribute's hash.
struct AttributeKey_t {
    uint32_t m_nHash : 27;
    uint32_t m_nFlags : 5;
};
static_assert(sizeof(AttributeKey_t) == 4, "AttributeKey_t size");

extern const AttributeKey_t g_takeDamageAttribute; // src: server.dll:0xfb6ee0 (0xa588900a), written with every change of m_takedamage; guess: name

// guess: name
inline CAttributeDict* EntityAttributes(CEntityIdentity* pIdentity) {
    CAttrDictEntityOwner* pOwner = reinterpret_cast<CAttrDictEntityOwner*>(pIdentity);
    if (!pOwner->m_pAttrDict)
        pOwner->m_pAttrDict = new CAttributeDict;
    return pOwner->m_pAttrDict;
}

// guess: name
inline void SetEntityAttribute(CEntityIdentity* pIdentity, AttributeKey_t key, uint32_t nValue) {
    EntityAttributes(pIdentity)->m_List.SetAttribute(key.m_nHash, nValue, nullptr);
}

// src: guess - server.dll:0x436060 reads an integer from the entity attribute dictionary.
int EntityGetAttributeIntValue(CEntityInstance* pEntity, CUtlStringToken name, int nDefault);
