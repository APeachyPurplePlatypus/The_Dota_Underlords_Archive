// src: guess - iterate an entity's present components, optionally returning class info.
// server.dll 0xb158f0, client.dll 0xa6aa80. The server caller at 0x3edef1
// starts the cursor at -1 and prints the names at class info +0x10 and +0x18.
#include "source2/entity_component_iteration.h"

// src: guess - return the component itself for contained storage, dereference referenced storage.
static CEntityComponent* GetEntityComponent(CEntityIdentity* identity, int index) {
    auto entityClass = static_cast<CEntityClass*>(identity->m_pClass);
    uint16_t offset = entityClass->m_ComponentOffsets[index].m_nOffset;
    auto instance = identity->m_pInstance;
    if (offset == 0xffff || !instance)
        return nullptr;

    auto storage = reinterpret_cast<char*>(instance) + offset;
    return g_pComponentContained[index] ? reinterpret_cast<CEntityComponent*>(storage)
                                        : *reinterpret_cast<CEntityComponent**>(storage);
}

// src: guess - advance through the component registry and report the next present component.
CEntityComponent* NextEntityComponent(CEntityIdentity* identity, int64_t& cursor,
                                      EntityComponentClassInfo_t** info) {
    int count = GetComponentCount(g_pEntitySystem);
    CEntityComponent* component = nullptr;
    int64_t index = cursor + 1;
    for (; index < count; ++index) {
        component = GetEntityComponent(identity, static_cast<int>(index));
        if (component)
            break;
    }
    cursor = index;
    if (info) {
        if (component)
            *info = GetComponentHelper(g_pEntitySystem, static_cast<int>(index))->m_pClassInfo;
        else
            *info = nullptr;
    }
    return component;
}
