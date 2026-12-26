#include "source2/client_entities.h"
#include "source2/gameentitysystem.h"

static int EntityEntryIndex(CEntityHandle handle) {
    if (!handle.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return handle.GetEntryIndex();
}

// src: RTTI CGameEntitySystem, SDK OnAddEntity (slot 14, client.dll:0x704e30).
void CGameEntitySystem::OnAddEntity(CEntityInstance* pEntity, CEntityHandle handle) {
    const int index = EntityEntryIndex(handle);
    if (index < 0x4000) {
        ++m_nNumNetworkedEntities;
        if (index > m_nMaxNetworkedIndex)
            m_nMaxNetworkedIndex = index;
    } else if (pEntity && static_cast<C_BaseEntity*>(pEntity)->ShouldCountNonNetworkedEntity()) {
        ++m_nNumNonNetworkedEntities;
    }

    if (!pEntity)
        return;

    for (int i = m_Listeners.Count() - 1; i >= 0; --i)
        m_Listeners[i]->OnEntityCreated(pEntity);
}
