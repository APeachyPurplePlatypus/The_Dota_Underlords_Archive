// src: str "C:\buildworker\dac_rel_win64\build\src\game\gamecore\gameconfiguration.cpp",
//      "CGameConfiguration::ComputeMaxClients" (server.dll:0x3d6460, client.dll:0x292580, 713 B x 2);
//      protobuf CSVCMsg_GameSessionConfiguration (networkbasetypes.pb.h).
#include "source2/game_configuration.h"
#include "source2/tier1/utlmemory.h"
#include "networkbasetypes.pb.h"

static const char* const kGameConfigurationFile =
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\gamecore\\gameconfiguration.cpp";

static const int MAX_ABSOLUTE_CLIENTS = 64; // src: server.dll:0x3d6594 ("max players limited to %i", 64)

void CGameConfiguration::ComputeMaxClients(CSVCMsg_GameSessionConfiguration* pConfig) {
    int nMinPlayers;
    int nMaxPlayers;
    int nDefaultMaxPlayers;
    bool bMultiplayer;

    if (pConfig->is_background_map()) {
        nDefaultMaxPlayers = 1;
        nMaxPlayers = 1;
        nMinPlayers = 1;
        bMultiplayer = false;
    } else {
        bool bMulti;
        GetPlayerLimits(nMinPlayers, nMaxPlayers, nDefaultMaxPlayers, bMulti);
        if (nMinPlayers < 1) {
            UTL_ERROR(kGameConfigurationFile, 187, "CGameConfiguration::ComputeMaxClients",
                      "GetPlayerLimits:  min maxplayers must be >= 1 (%i)", nMinPlayers);
        }
        if (nDefaultMaxPlayers < 1) {
            UTL_ERROR(kGameConfigurationFile, 191, "CGameConfiguration::ComputeMaxClients",
                      "GetPlayerLimits:  default maxplayers must be >= 1 (%i)", nMinPlayers);
        }
        if (nMinPlayers > nMaxPlayers || nDefaultMaxPlayers > nMaxPlayers) {
            UTL_ERROR(kGameConfigurationFile, 196, "CGameConfiguration::ComputeMaxClients",
                      "GetPlayerLimits:  min maxplayers %i > max %i", nMinPlayers, nMaxPlayers);
        }
        if (nMaxPlayers > MAX_ABSOLUTE_CLIENTS) {
            UTL_ERROR(kGameConfigurationFile, 201, "CGameConfiguration::ComputeMaxClients",
                      "GetPlayerLimits:  max players limited to %i", MAX_ABSOLUTE_CLIENTS);
        }

        int nCmdLineMax = CommandLine()->ParmValue("-maxplayers", -1);
        if (nCmdLineMax >= 1) {
            nDefaultMaxPlayers = (nCmdLineMax < nMaxPlayers) ? nCmdLineMax : nMaxPlayers;
            nMaxPlayers = (nMinPlayers > nDefaultMaxPlayers) ? nMinPlayers : nDefaultMaxPlayers;
        }
        bMultiplayer = bMulti;
        if (nDefaultMaxPlayers > nMaxPlayers) {
            nDefaultMaxPlayers = nMaxPlayers;
        } else if (nDefaultMaxPlayers < nMinPlayers) {
            nDefaultMaxPlayers = nMinPlayers;
        }
    }

    pConfig->set_min_client_limit(nMinPlayers);
    pConfig->set_max_client_limit(nMaxPlayers);
    pConfig->set_max_clients(nDefaultMaxPlayers);
    pConfig->set_is_multiplayer(bMultiplayer);
}
