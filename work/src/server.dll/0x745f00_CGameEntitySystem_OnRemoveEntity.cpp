#include "source2/gameentitysystem.h"
#include "source2/server_entities.h"
#include "source2/entity_index_in_use.h"

// src: same handle conversion as CGameEntitySystem::OnAddEntity (client.dll:0x704e30).
static int EntityEntryIndex(CEntityHandle handle) {
    if (!handle.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return handle.GetEntryIndex();
}

// src: guess - server.dll:0x745f3c searches below the removed maximum.
static void UpdateMaxNetworkedIndex(CGameEntitySystem& system) {
    for (int index = system.m_nMaxNetworkedIndex - 1; index >= 0; --index) {
        if (IsIndexInUse(&system.m_EntityList, index)) {
            system.m_nMaxNetworkedIndex = index;
            return;
        }
    }
    system.m_nMaxNetworkedIndex = -1;
}

// src: RTTI CGameEntitySystem, SDK OnRemoveEntity (slot 15, server.dll:0x745f00, client.dll:0x704ed0).
void CGameEntitySystem::OnRemoveEntity(CEntityInstance* pEntity, CEntityHandle handle) {
    // guess: flag names from the count and listener tests at server.dll:0x745fa7 and 0x745fb7.
    constexpr unsigned countNonNetworked = 0x400;
    constexpr unsigned notifyOnDelete = 0x4;
    constexpr unsigned networkedLimit = MAX_TOTAL_ENTITIES / 2;

    const int index = EntityEntryIndex(handle);
    if (index < networkedLimit) {
        --m_nNumNetworkedEntities;
        if (index >= m_nMaxNetworkedIndex)
            UpdateMaxNetworkedIndex(*this);
    } else if (pEntity && (static_cast<CBaseEntity*>(pEntity)->GetHierarchyTransmitFlags() & countNonNetworked)) {
        --m_nNumNonNetworkedEntities;
    }

    if (!(pEntity->m_pEntity->m_flags & notifyOnDelete))
        return;

    for (int i = m_Listeners.Count() - 1; i >= 0; --i)
        m_Listeners[i]->OnEntityDeleted(pEntity);
}
