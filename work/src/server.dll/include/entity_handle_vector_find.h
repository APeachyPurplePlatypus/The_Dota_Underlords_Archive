#pragma once
// src: public Source SDK utlvector.h CUtlVector::Find for a vector of entity handles. Two handles are equal when they refer to the
//      same entity: server.dll:0x972270, 0x888f20 and 0x886230 look both up for every element.
#include "../../../include/source2/server_entity_handle_lookup.h"

inline int FindEntity(const CUtlVector<CHandle<CBaseEntity>>& entities, const CBaseHandle& hEntity) {
    for (int i = 0; i < entities.Count(); ++i) {
        if (EntityInstanceFromHandle(g_pEntityList, entities.Element(i)) == EntityInstanceFromHandle(g_pEntityList, hEntity))
            return i;
    }
    return -1;
}
