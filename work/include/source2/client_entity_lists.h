#pragma once
// The per-purpose entity lists of c_baseentity.cpp: ten lists, each with its own mutex, and one list handle per list in every entity.
// src: str "C:\buildworker\dac_rel_win64\build\src\game\client\c_baseentity.cpp" (lines 0x13b8, 0x13d0); public Source SDK
//      game/client/c_baseentity.cpp C_BaseEntity::AddToEntityList / RemoveFromEntityList.
#include "client_entities.h"
#include "tier0_fastmutex.h"
#include "tier1/utllinkedlist.h"

const int CLIENT_ENTITY_LIST_COUNT = 10; // client.dll:0x7d0a08 (`cmp ebp, 0xa`); guess: name

// The type name is the one of the recorded list functions (client.dll:0x7e8ba0). Constructed as null and 0 (0x7e4225..0x7e4229).
struct EntityListEntityEntry_t {
    EntityListEntityEntry_t() : m_pEntity(nullptr), m_nValue(0) {}

    C_BaseEntity* m_pEntity; // +0x00
    int32_t m_nValue;        // +0x08 guess: name; the second argument of AddToEntityList
};
static_assert(sizeof(UtlLinkedListElem_t<EntityListEntityEntry_t, unsigned short>) == 0x18, "element of an entity list");

// guess: name
struct ClientEntityList_t {
    CUtlLinkedList<EntityListEntityEntry_t, unsigned short> m_Entities; // +0x00
    CThreadFastMutex m_Mutex;                                          // +0x28
};
static_assert(offsetof(ClientEntityList_t, m_Mutex) == 0x28, "ClientEntityList_t::m_Mutex");
static_assert(sizeof(ClientEntityList_t) == 0x38, "ClientEntityList_t size");

extern ClientEntityList_t g_ClientEntityLists[CLIENT_ENTITY_LIST_COUNT]; // src: client.dll:0x1164bd0
