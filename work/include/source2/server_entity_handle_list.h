#pragma once
// Lists of entity handles: the handle of an entity, and the comparison CUtlVector::Find uses.
// Matched with it: server.dll:0x890a80, 0x09ea70.
#include "source2/entity_handle_parts.h" // HandleFromEntity
#include "source2/server_entity_handle_lookup.h"

// src: public Source SDK ehandle.h: two handles are equal when they give the same entity
template <class T>
inline bool operator==(const CHandle<T>& hLeft, const CHandle<T>& hRight) {
    return EntityInstanceFromHandle(g_pEntityList, hLeft) == EntityInstanceFromHandle(g_pEntityList, hRight);
}
