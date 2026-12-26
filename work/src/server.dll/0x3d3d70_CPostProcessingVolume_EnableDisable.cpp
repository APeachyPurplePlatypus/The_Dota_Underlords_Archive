// src: RTTI .?AVCPostProcessingVolume@@ slots 215 and 216.
#define GAME_DLL
#include "source2/server_entity_index_lookup.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_postprocessing.h"
#include "source2/server_collision_attribute_change.h"
#include "include/networkvar_plain_member.h"

bool PostProcessingVolumes_FindAndRemove(void* pVolumes, const CBaseHandle& hVolume); // src: server.dll:0x9069c0 (CUtlVector FindAndRemove over m_Local.m_PostProcessingVolumes)

NETWORK_VAR_CHANGER(CBaseTrigger, m_bDisabled)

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

// server.dll:0x3d3d70 (456 B)
void CPostProcessingVolume::Enable() {
    SetNetworkVar<CBaseTrigger_NetworkVar_m_bDisabled>(m_bDisabled, false);
    CollisionProp_AddFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);

    if (m_bMaster && gpGlobals) {
        for (int i = 1; i <= gpGlobals->m_nMaxClients; ++i) {
            CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
            if (pPlayer && pPlayer->IsPlayer() && pPlayer->m_iConnected != PLAYER_DISCONNECTED)
                Server_PlayerAddPostProcessVolume(pPlayer, this);
        }
    }
}

// server.dll:0x3d3f40 (542 B)
void CPostProcessingVolume::Disable() {
    SetNetworkVar<CBaseTrigger_NetworkVar_m_bDisabled>(m_bDisabled, true);
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);

    if (gpGlobals) {
        for (int i = 1; i <= gpGlobals->m_nMaxClients; ++i) {
            CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
            if (pPlayer && pPlayer->IsPlayer() && pPlayer->m_iConnected != PLAYER_DISCONNECTED)
                PlayerRemovePostProcessVolume(pPlayer, this);
        }
    }
}
