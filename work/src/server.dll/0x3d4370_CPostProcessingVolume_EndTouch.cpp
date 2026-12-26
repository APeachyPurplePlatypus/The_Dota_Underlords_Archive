// src: RTTI .?AVCPostProcessingVolume@@ slot 119.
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
    CBaseHandle hVolume;
    SetHandlePartsFromEntity(hVolume, reinterpret_cast<const CEntityInstance*>(pVolume));
    PostProcessingVolumes_FindAndRemove(pPlayer->m_Local.m_PostProcessingVolumes, hVolume);
}

void Server_BaseTriggerEndTouch(CBaseTrigger* pSelf, CBaseEntity* pOther); // src: server.dll:0x970360

// server.dll:0x3d4370 (142 B)
void CPostProcessingVolume::EndTouch(CBaseEntity* pOther) {
    Server_BaseTriggerEndTouch(this, pOther);
    if (m_bMaster)
        return;
    if (pOther && pOther->IsPlayer())
        PlayerRemovePostProcessVolume(static_cast<CBasePlayer*>(pOther), this);
}
