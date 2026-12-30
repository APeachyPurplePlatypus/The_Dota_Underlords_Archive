// src: RTTI .?AVCTriggerLook@@ slot 117; public Source SDK game/server/triggers.cpp CTriggerLook::StartTouch.
#define GAME_DLL
#include "source2/server_trigger_look.h"
#include "source2/server_entity_iteration.h"
#include "source2/server_curtime.h"
#include "source2/entity_handle_parts.h"

// The two lookups of server_entity_handle_lookup.h, but in one step with one null result: the shipped code tests that null result
// again. src: server.dll:0x975570, 0x975230 (the same expansion); guess: names
inline CBaseEntity* EntityInstanceInOneStep(const CConcreteEntityListView* pList, const CBaseHandle& hEntity) {
    if (hEntity.m_Index <= 0xFFFFFFFDu) {
        int nEntry = HandleEntryIndex(hEntity);
        CEntityIdentity* pChunk = pList->m_pChunks[nEntry / 512];
        CEntityIdentity* pIdentity = pChunk ? &pChunk[nEntry % 512] : nullptr;
        if (pIdentity && pIdentity->m_EHandle == hEntity.m_Index)
            return pIdentity->m_pInstance;
    }
    return nullptr;
}

inline CBaseEntity* EntitySystemInstanceInOneStep(CBaseHandle hEntity) {
    return EntityInstanceInOneStep(reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList), hEntity);
}

// A player with a head-mounted display touches through the avatar prop, whose owner is the player.
// src: the same expansion in server.dll:0x975230 and 0x975570; guess: name
inline CBaseEntity* TouchingPlayer(CBaseEntity* pOther) {
    if (pOther->EntSlot149())
        return EntitySystemInstanceInOneStep(EntitySystemHandle(pOther->m_hOwnerEntity));
    if (pOther->IsPlayer() && EntitySystemInstanceInOneStep(EntitySystemHandle(static_cast<CBasePlayer*>(pOther)->m_hPropHMDAvatar)))
        return nullptr;
    return pOther;
}

// server.dll:0x975230 (523 B, 5 chunks)
void CTriggerLook::StartTouch(CBaseEntity* pOther) {
    CBaseTrigger::StartTouch(pOther);

    pOther = TouchingPlayer(pOther);
    if (pOther && pOther->IsPlayer()) {
        if (m_flTimeoutDuration != 0.0f) {
            m_bTimeoutFired = false;
            SetHandlePartsFromEntity(m_hActivator, pOther);
            SetThink(static_cast<BASEPTR>(&CTriggerLook::TimeoutThink), 0.0f, CUtlStringToken(), nullptr);
            SetNextThink(CurTime() + m_flTimeoutDuration, CUtlStringToken());
        }
    }
}
