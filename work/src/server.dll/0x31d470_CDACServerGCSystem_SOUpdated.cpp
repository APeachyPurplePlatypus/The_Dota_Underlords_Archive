// src: RTTI - CDACServerGCSystem, GCSDK::ISharedObjectListener slot 1
// src: str - "SOUpdated type = %d owner = %s event=%d\n"
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_gc_lobby.h"

// src: guess - updates require all three objects to belong to the active owner.
static CDACActiveLobbyState* FindActiveLobby(CDACServerGCSystem* system, const GCSDK::CSOID& owner)
{
    auto* lobby = reinterpret_cast<CDACActiveLobbyState*>(system->m_pActiveLobby);
    if (lobby && lobby->m_pLobbySO && lobby->m_pStaticSO && lobby->m_pDynamicSO &&
        lobby->m_Owner.m_type == owner.m_type && lobby->m_Owner.m_id == owner.m_id)
        return lobby;
    return nullptr;
}

static void UpdateLobby(CDACServerGCSystem* system, GCSDK::CSOID owner, const GCSDK::CSharedObject* object)
{
    if (object->GetTypeID() == k_nLobbyTypeID) {
        if (auto* lobby = FindActiveLobby(system, owner))
            OnLobbyUpdated(system, reinterpret_cast<CDACActiveLobbyRecord*>(lobby),
                           reinterpret_cast<const CDACLobbySO*>(object));
    }
    if (object->GetTypeID() == k_nServerStaticLobbyTypeID) {
        if (auto* lobby = FindActiveLobby(system, owner)) {
            const auto& updated = static_cast<const CDACServerStaticLobby*>(object)->Obj();
            if (ProtoBufMessagesDiffer(lobby->m_StaticLobby, updated))
                lobby->m_StaticLobby = updated;
        }
    }
    if (object->GetTypeID() == k_nServerDynamicLobbyTypeID) {
        if (auto* lobby = FindActiveLobby(system, owner))
            OnServerDynamicLobbyUpdated(system, lobby, reinterpret_cast<const CDACServerDynamicLobbySO*>(object));
    }
}

void CDACServerGCSystem::SOUpdated(GCSDK::CSOID owner, const GCSDK::CSharedObject* object, int32_t event)
{
    constexpr size_t ownerTextCapacity = 128;
    char ownerText[ownerTextCapacity];
    Msg("SOUpdated type = %d owner = %s event=%d\n", object->GetTypeID(), Server_RenderSOID(ownerText, owner), event);
    UpdateLobby(this, owner, object);
}
