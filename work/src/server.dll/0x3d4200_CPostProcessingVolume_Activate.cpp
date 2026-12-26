// src: RTTI CPostProcessingVolume (vtable server.dll:0xe1d918 slot 9); str "player_activate"
#include "source2/server_postprocessing.h"
#include "source2/server_entity_index_lookup.h"

void Server_BaseTriggerActivate(CBaseTrigger* pSelf, int nActivateType); // src: server.dll:0x96f490 (CBaseTrigger vtable slot 9)

// src: public Source SDK GameEventListener.h CGameEventListener::ListenForGameEvent (server side; inline as in server_achievements.h)
inline void CGameEventListener::ListenForGameEvent(const char* pszEventName) {
    IGameEventManager2* pMgr = g_pGameEventManager;
    m_bRegisteredForEvents = true;
    pMgr->AddListener(this, pszEventName, true);
}

// src: public Source SDK player.h PlayerConnectedState / CBasePlayer::IsConnected
enum PlayerConnectedState { PlayerConnected, PlayerDisconnecting, PlayerDisconnected };
inline bool IsPlayerConnected(const CBasePlayer* pPlayer) {
    return pPlayer->m_iConnected != PlayerDisconnected;
}

// server.dll:0x3d4200. A master volume applies to every connected player, now and when one joins
void CPostProcessingVolume::Activate(int nActivateType) {
    Server_BaseTriggerActivate(this, nActivateType);
    if (!m_bMaster)
        return;
    ListenForGameEvent("player_activate");
    if (!gpGlobals)
        return;
    for (int i = 1; i <= gpGlobals->m_nMaxClients; i++) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (pPlayer && pPlayer->IsPlayer() && IsPlayerConnected(pPlayer))
            Server_PlayerAddPostProcessVolume(pPlayer, this);
    }
}
