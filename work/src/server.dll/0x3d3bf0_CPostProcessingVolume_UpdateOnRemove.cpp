// src: RTTI .?AVCPostProcessingVolume@@ slot 10.
#include "source2/server_entity_index_lookup.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_postprocessing.h"

void Server_BaseEntityUpdateOnRemove(CBaseEntity* pSelf);                              // src: server.dll:0x7d5ab0
bool PostProcessingVolumes_FindAndRemove(void* pVolumes, const CBaseHandle& hVolume);  // src: server.dll:0x9069c0 (CUtlVector FindAndRemove over m_Local.m_PostProcessingVolumes)

// src: public Source 2 SDK CHandle(T*): the handle of an entity, invalid for none
inline CBaseHandle EntityHandleOf(const CBaseEntity* pEntity) {
    const CEntityInstance* pInstance = reinterpret_cast<const CEntityInstance*>(pEntity);
    return CBaseHandle(pInstance ? GetRefEHandleParts(pInstance).m_Index : CBaseHandle::INVALID_EHANDLE_INDEX);
}

// src: public Source SDK player.h RemovePostProcessingVolume
inline void PlayerRemovePostProcessVolume(CBasePlayer* pPlayer, CPostProcessingVolume* pVolume) {
    PostProcessingVolumes_FindAndRemove(pPlayer->m_Local.m_PostProcessingVolumes, EntityHandleOf(pVolume));
}

enum { PLAYER_DISCONNECTED = 2 }; // public Source SDK globals (PlayerConnectedState): PlayerDisconnecting

// server.dll:0x3d3bf0 (380 B)
void CPostProcessingVolume::UpdateOnRemove() {
    Server_BaseEntityUpdateOnRemove(this);

    if (gpGlobals) {
        for (int i = 1; i <= gpGlobals->m_nMaxClients; ++i) {
            CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
            if (pPlayer && pPlayer->IsPlayer() && pPlayer->m_iConnected != PLAYER_DISCONNECTED)
                PlayerRemovePostProcessVolume(pPlayer, this);
        }
    }

    StopListeningForAllEvents();
}
