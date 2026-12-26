// src: public Source SDK 2013 game/server/baseentity.cpp CBaseEntity::SendOnKilledGameEvent; str "entity_killed", "damagebits"
#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/gameeventmanager.h"

static inline int ENTINDEX(const CBaseEntity* pEnt)
{
    CEntityIndex nIndex = pEnt->GetEntityIndex();
    return nIndex.Get();
}

static inline CBaseEntity* GetAttacker(const CTakeDamageInfo& info) { return EntityInstanceFromHandle(g_pEntityList, info.m_hAttacker); }
static inline CBaseEntity* GetInflictor(const CTakeDamageInfo& info) { return EntityInstanceFromHandle(g_pEntityList, info.m_hInflictor); }

// server.dll:0x7d1d90 (495 B)
void CBaseEntity::SendOnKilledGameEvent(const CTakeDamageInfo& info)
{
    IGameEvent* event = g_pGameEventManager->CreateEvent("entity_killed");
    if (event) {
        event->SetInt("entindex_killed", ENTINDEX(this));
        if (GetAttacker(info))
            event->SetInt("entindex_attacker", ENTINDEX(GetAttacker(info)));
        if (GetInflictor(info))
            event->SetInt("entindex_inflictor", ENTINDEX(GetInflictor(info)));
        event->SetInt("damagebits", info.m_bitsDamageType);
        g_pGameEventManager->FireEvent(event);
    }

    m_OnKilled.FireOutput(GetInflictor(info), this);
}
