#pragma once
// src: public Source SDK baseentity_shared.h CBaseEntity::AddEffects, RemoveEffects, as the shipped server code expands them.
// Matched with it: server.dll:0x7c98b0.
#include "source2/server_entities.h"

enum { EF_NODRAW = 0x020 }; // public Source SDK const.h

// src: server.dll:0x1298bdc; file-local as in the other recorded entity sources (its address never escapes).
static int32_t s_nUpdateTransmitStateDepth;

inline void DispatchUpdateTransmitState(CBaseEntity* pEntity) {
    if (pEntity->m_pEntity && !pEntity->m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nUpdateTransmitStateDepth;
        pEntity->UpdateTransmitState();
        --s_nUpdateTransmitStateDepth;
    }
}

// The bodies of slots 267 and 268 of CBaseViewModel (server.dll:0x436640, 0x4365d0).
inline void AddEffects(CBaseEntity* pEntity, int nEffects) {
    pEntity->SetEffects(pEntity->m_fEffects | nEffects);
    if (nEffects & EF_NODRAW)
        DispatchUpdateTransmitState(pEntity);
}

inline void RemoveEffects(CBaseEntity* pEntity, int nEffects) {
    pEntity->SetEffects(pEntity->m_fEffects & ~nEffects);
    if (nEffects & EF_NODRAW) {
        pEntity->m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60;
        DispatchUpdateTransmitState(pEntity);
    }
}
