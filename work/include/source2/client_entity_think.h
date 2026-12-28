#pragma once
// The think functions of an entity as the client code calls them (the server half is server_entity_think.h).
// src: public Source SDK c_baseentity.h SetThink, SetNextThink, SetNextClientThink
#include "client_entities.h"
#include "client_think_list.h"

// guess: the class. The shipped code passes 8 bytes; C_BaseEntity itself has more than one base and so a larger member pointer.
typedef void (CEntityInstance::*ENTITYTHINKPTR)();

void Entity_SetThink(C_BaseEntity* pSelf, ENTITYTHINKPTR pfnThink, float flNextThink, CUtlStringToken context, void* pExtra); // src: client.dll:0x25ba60
void Entity_SetNextThink(C_BaseEntity* pSelf, float flThinkTime, CUtlStringToken context);                                    // src: client.dll:0x25bd40
extern void Entity_ClientThinkThunk(); // src: client.dll:0x08fbfc (calls C_BaseEntity slot 126, ClientThink)

// public Source SDK c_baseentity.cpp C_BaseEntity::SetNextClientThink
inline void SetNextClientThink(C_BaseEntity* pEntity, float flNextThink) {
    g_ClientThinkList.SetNextClientThink(pEntity->GetEntityHandle(), CUtlStringToken(), &Entity_ClientThinkThunk, flNextThink);
}

// public Source SDK baseentity.h; the tick -1 means never
inline float GetNextThink(const C_BaseEntity* pEntity) {
    if (pEntity->m_nNextThinkTick == -1)
        return -1;
    return g_pClientGlobalVars->m_flTickInterval * pEntity->m_nNextThinkTick;
}
