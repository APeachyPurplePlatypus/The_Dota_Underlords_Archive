// src: RTTI CBaseViewModel slot 69; public Source SDK baseviewmodel.cpp CBaseViewModel::SetTransmit, baseanimating.cpp SetTransmit
#include "source2/server_viewmodel.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_rope_keyframe.h"

inline bool IsMarkedForTransmit(const CBaseEntity* pEntity, const void* pInfo) { // guess: name
    CEntityIndex idx = pEntity->GetEntityIndex();
    const CRopeCheckTransmitInfo* info = static_cast<const CRopeCheckTransmitInfo*>(pInfo);
    return (info->m_pTransmitBits[static_cast<uint32_t>(idx.Get()) >> 5] & (1u << (idx.Get() & 31))) != 0;
}

// server.dll:0x7f0460 (270 B)
void CBaseViewModel::MarkForTransmit(void* pInfo, bool bForce) {
    // Are we already marked for transmission?
    if (IsMarkedForTransmit(this, pInfo))
        return;

    // body of the base class function (server.dll:0x3cd1f0)
    if (!IsMarkedForTransmit(this, pInfo))
        CBaseEntity::MarkForTransmit(pInfo, bForce);

    for (int i = 0; i < m_vecViewModelAux.Count(); i++) {
        CBaseEntity* pEntity = EntityInstanceFromHandle(g_pEntityList, m_vecViewModelAux[i]);
        if (pEntity)
            pEntity->MarkForTransmit(pInfo, bForce);
    }
}
