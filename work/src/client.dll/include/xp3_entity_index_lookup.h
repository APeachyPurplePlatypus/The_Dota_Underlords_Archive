#pragma once
// src: RTTI .?AVCGameEntitySystem@@ (client.dll:0x111b040 = the client CGameEntitySystem, see w193_entity_lookup.h);
//      client.dll:0x73c726..0x73c770 (the expanded lookup in CLoopModeGame::OnPreDataUpdate).
// Entity identity by ENTITY INDEX (not by handle; the handle forms are in w193_entity_lookup.h): the index must be
// below MAX_TOTAL_ENTITIES - 1, its chunk must exist and the identity found must carry the same entry index.
// The identity chunks are read through CConcreteEntityListView (tier1_containers.h) as in w193_entity_lookup.h,
// because the shared CConcreteEntityList does not model them yet.

#include "../../../include/source2/client_entities.h"
#include "../../../include/source2/gameentitysystem.h"
#include "../../../include/source2/entityindex.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040

// guess: name (public Source 2 name of the same lookup: CEntitySystem::GetEntityIdentity(CEntityIndex)); a free
// function here because CEntitySystem's entity list member is not usable for it yet.
inline CEntityIdentity* GetEntityIdentity(CGameEntitySystem* pEntitySystem, CEntityIndex entnum) {
    if (static_cast<uint32_t>(entnum.Get()) > 0x7FFEu)
        return nullptr;
    int nChunk = entnum.Get() >> 9;
    if (static_cast<uint32_t>(nChunk) > 0x3Fu)
        return nullptr;
    CEntityIdentity* pChunk = reinterpret_cast<const CConcreteEntityListView*>(&pEntitySystem->m_EntityList)->m_pChunks[nChunk];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[entnum.Get() & 0x1FF];
    if (!pIdentity)
        return nullptr;
    if ((pIdentity->m_EHandle & 0x7FFFu) != static_cast<uint32_t>(entnum.Get()))
        return nullptr;
    return pIdentity;
}
