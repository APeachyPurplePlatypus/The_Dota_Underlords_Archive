#pragma once
// src: RTTI .?AVCResourcePrecacherGameSystem@@ (vtables server.dll:0xe1d5b8, client.dll:0xd65688; static objects server.dll:0x11f2610,
//      client.dll:0x10aaa80). The only own IGameSystem slot is 12, SpawnGroupPrecache (server.dll:0x3d4560, client.dll:0x2918f0):
//      it looks up the spawn group of the event, calls the callback found there and removes the entry.
// guess: member names and the name of the callback struct
#include "entity_common.h"
#include "tier1/utlmap.h"

struct EventSpawnGroupPrecache_t;

struct SpawnGroupPrecacheCallback_t {
    void* m_pContext;                                                       // +0x00 first argument of the call
    void (*m_pfnPrecache)(void* pContext, const EventSpawnGroupPrecache_t& msg); // +0x08
};
static_assert(sizeof(SpawnGroupPrecacheCallback_t) == 0x10, "SpawnGroupPrecacheCallback_t size");

// spawn group handle -> callback, at +0x18 of the system
typedef CUtlMap<uint32_t, SpawnGroupPrecacheCallback_t> SpawnGroupPrecacheMap_t;
