// src: RTTI .?AVCColorCorrectionSystem@@ slot 15; Source SDK game/server/colorcorrection.cpp:
//      CColorCorrectionSystem::LevelInitPostEntity.
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_color_correction_system.h"
#include "source2/server_game_clients.h"

// src: public Source SDK util.cpp UTIL_GetLocalPlayer; the lookup of server_local_player.h with the player test returning early
inline CBasePlayer* LocalPlayer() {
    if (gpGlobals->m_nMaxClients != 1)
        return nullptr;
    CBaseEntity* pEntity = FindWorldEntityByIndex(g_pWorldEntitySystem, 1);
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<CBasePlayer*>(pEntity);
}

// src: server.dll:0x906800 (CNetworkEntityHandle<CBaseEntity, CBasePlayer_NetworkVar_m_hColorCorrectionCtrl>::Set)
const CBaseEntity* ColorCorrectionCtrlHandle_Set(CBaseHandle* pHandle, const CBaseEntity* pController);

// server.dll:0x8082e0 (316 B)
void CColorCorrectionSystem::LevelInitPostEntity() {
    InitMasterController();

    CBasePlayer* pPlayer = LocalPlayer();
    if (pPlayer && !EntitySystemInstance(EntitySystemHandle(pPlayer->m_hColorCorrectionCtrl)))
        ColorCorrectionCtrlHandle_Set(&pPlayer->m_hColorCorrectionCtrl, EntityInstanceFromHandle(g_pEntityList, g_pColorCorrectionSystem->m_hMasterController));
}
