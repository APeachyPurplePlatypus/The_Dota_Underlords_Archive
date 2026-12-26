// src: RTTI .?AVCGameRulesGameSystem@@ (client.dll, vtable slot 4);
//      str "%s:  CGameRulesGameSystem::GameShutdown uninstalled game rules\n" @ 0xe89f20, "CL" @ 0xd6d9f4
// Reconstructed Source 2 client CGameRulesGameSystem method (twin of server.dll:0x85c590):
//   GameShutdown (0x861b20, 132 B).

#include "../../include/source2/client_game_rules.h"
#include "../../include/source2/entity_common.h"

class CGameRulesGameSystem : public CAutoGameSystem {
public:
    void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4
};

// client.dll:0x861b20 (132 B)
void CGameRulesGameSystem::GameShutdown(const EventGameShutdown_t& msg) {
    if (g_pGameRules) {
        g_pGameRules->Unk_12();
        g_pGameRules->Unk_24();
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING)) {
            LoggingSystem_Log(
                g_nLogChannelGameRules,
                LS_WARNING,
                "%s:  CGameRulesGameSystem::GameShutdown uninstalled game rules\n",
                "CL");
        }
        delete g_pGameRules;
        g_pGameRules = nullptr;
    }
}
