// src: RTTI .?AVCGameMsg_k_EMsgClientConnectionStarted@@ (vtable client.dll:0xe42528, slot 2);
//      str "CDACClientSimulation::OnClientConnectionStarted", "msg.has_game_constants()", "870" (assert record 0xe426b8)
// The shipped code calls the out-of-line sized operator delete (client.dll:0xacbeb0).
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gamemessages.pb.h"
#include "source2/dac_client_simulation.h"
#include "source2/dac_game_constants.h"
#include "source2/tier0/dbg.h"

void CDACClientSimulation::OnClientConnectionStarted(const CMsgClientConnectionStarted& msg) {
    m_bInDeveloperMode = msg.in_developer_mode();
    m_bInOfflineMode = msg.in_offline_mode();
    m_bIsListenServerGame = msg.is_listen_server_game();
    m_bIsSingleHumanGame = msg.is_single_human_game();
    m_nMatchMode = msg.match_mode();
    m_nGameMode = msg.game_mode();

    AssertAt(msg.has_game_constants(),
             "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\dac_clientsimulation.cpp", 870);
    CDACGameConstants::DestroyConstants();
    CDACGameConstants::OnClientConnectionStarted(msg.game_constants());

    if (!m_bIsListenServerGame) {
        const int32_t nDefinitionSet = msg.game_manager().definition_set();
        g_pDACGameManager->ServerActivateDefinitionSet(&nDefinitionSet);
    }
}

class CGameMsg_k_EMsgClientConnectionStarted {
public:
    virtual void v0();
    virtual void v1();
    virtual void OnMessage(const CMsgClientConnectionStarted& msg);
};

// client.dll:0x66d650
void CGameMsg_k_EMsgClientConnectionStarted::OnMessage(const CMsgClientConnectionStarted& msg) {
    g_DACClientSimulation.OnClientConnectionStarted(msg);
}
