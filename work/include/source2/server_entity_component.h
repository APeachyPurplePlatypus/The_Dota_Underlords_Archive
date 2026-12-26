#pragma once
// The component of an entity that its class registered under an index, as the server code expands it at each use
// (server.dll:0x7f107b, 0x8f49bb, 0x7ba9fd). guess: names
#include "source2/server_entities.h"
#include "source2/entity_class_init.h"

enum { INVALID_COMPONENT_OFFSET = 0xffff };

extern int g_nBodyComponentIndex; // src: server.dll:0x11ee720; guess: name

// The offset of the component inside the instance, INVALID_COMPONENT_OFFSET when the class has no such component.
inline uint16_t EntityComponentOffset(const CEntityIdentity* pIdentity, int nComponentIndex) {
    const CEntityClass* pClass = static_cast<const CEntityClass*>(pIdentity->m_pClass);
    return pClass->m_ComponentOffsets.Base()[nComponentIndex].m_nOffset;
}

inline CBodyComponentServer* GetBodyComponent(const CEntityIdentity* pIdentity) {
    if (uint8_t* pInstance = reinterpret_cast<uint8_t*>(pIdentity->m_pInstance)) {
        uint16_t nOffset = EntityComponentOffset(pIdentity, g_nBodyComponentIndex);
        if (nOffset != INVALID_COMPONENT_OFFSET)
            return *reinterpret_cast<CBodyComponentServer**>(pInstance + nOffset);
    }
    return nullptr;
}
