#pragma once
// Client entity lookup by entity index, as the console commands expand it (client.dll:0x263372..0x2633ed).
// src: public Source 2 SDK entity2/entitysystem.h CEntitySystem::GetEntityIdentity / GetEntityInstance (CEntityIndex) and
//      entityidentity.h; public Source SDK game/client/cdll_util.cpp UTIL_PlayerByIndex.
#include "source2/client_entities.h"
#include "source2/gameentitysystem.h"
#include "source2/entity_index_in_use.h"

extern CGameEntitySystem* g_pClientEntitySystem; // src: client.dll:0x118d6b0 (a copy of g_pGameEntitySystem 0x111b040, made at 0x707522)

// src: public Source SDK client entity list GetEnt; indices below -1 are refused before the list is read
inline C_BaseEntity* ClientEntityByIndex(CEntityIndex nIndex) {
    if (nIndex.Get() < -1)
        return nullptr;
    return reinterpret_cast<C_BaseEntity*>(EntityInUseByIndex(&g_pClientEntitySystem->m_EntityList, nIndex));
}

inline C_BasePlayer* UTIL_PlayerByIndex(CEntityIndex nEntIndex) {
    if (nEntIndex.Get() < 1 || nEntIndex.Get() > g_pClientGlobalVars->m_nMaxClients)
        return nullptr;
    C_BaseEntity* pEntity = ClientEntityByIndex(nEntIndex);
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<C_BasePlayer*>(pEntity);
}

// src: public Source SDK game/server/baseentity.cpp GetNextCommandEntity (the entities a console command names: the picked one,
//      by index, or by name); client.dll:0x79ebb0, server twin 0x790ad0
C_BaseEntity* GetNextCommandEntity(C_BasePlayer* pPlayer, const char* name, C_BaseEntity* ent);
