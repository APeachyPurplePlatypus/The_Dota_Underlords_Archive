// src: RTTI (.?AVCInlineJob_CMsgGCToServerAddSpectator@@); dac_gcmessages_server.proto
//      (CMsgGCToServerAddSpectator, CMsgGCToServerAddSpectatorResponse)
#define GAME_DLL
#include "source2/server_dac_gamerules_w20.h"
#include "../server.dll/include/dac_server_lobby.h"

class CInlineJob_CMsgGCToServerAddSpectator {
public:
    // guess: name
    void HandleRequest(void* pUnused, const CMsgGCToServerAddSpectator& msgRequest, CMsgGCToServerAddSpectatorResponse& msgResponse);
};

inline CDACGameRules* DACGameRules() { return static_cast<CDACGameRules*>(g_pGameRules); }

// server.dll:0x31fa90 (140 B)
void CInlineJob_CMsgGCToServerAddSpectator::HandleRequest(void* pUnused, const CMsgGCToServerAddSpectator& msgRequest,
                                                          CMsgGCToServerAddSpectatorResponse& msgResponse) {
    msgResponse.set_account_to_spectate(msgRequest.account_to_spectate());
    if (!g_pServerLobby || !g_pServerLobby->m_pLobby || !DACGameRules() ||
        msgRequest.lobby_id() != g_pServerLobby->m_pLobby->Obj().lobby_id()) {
        msgResponse.set_result(CMsgGCToServerAddSpectatorResponse::k_eInternalError);
        return;
    }

    if (!DACGameRules()->AddSpectator(msgRequest.account_id())) {
        msgResponse.set_result(CMsgGCToServerAddSpectatorResponse::k_eServerFull);
        return;
    }

    msgResponse.set_result(CMsgGCToServerAddSpectatorResponse::k_eSuccess);
}
