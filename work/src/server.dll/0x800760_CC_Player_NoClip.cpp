// src: str "noclip" (command registration server.dll:0x68ca0); public Source SDK game/server/client.cpp CC_Player_NoClip,
//      EnableNoClip, DisableNoClip
#include "source2/client_command_args.h"
#include "source2/server_entity_index_lookup.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pszText);
const uint8_t MOVETYPE_NOCLIP = 8; // src: public Source SDK const.h MoveType_t

extern int LOG_CONSOLE; // src: server.dll:0x127ca98 (same name as src/tus/tier1_cojobmgr_jobs.cpp)
extern ConVar* sv_cheats; // src: server.dll:0x12b5660

void EnableNoClip(CBasePlayer* pPlayer);  // src: server.dll:0x8004e0 (public SDK name)
void DisableNoClip(CBasePlayer* pPlayer); // src: server.dll:0x8005c0 (public SDK name)

// server.dll:0x800760
void CC_Player_NoClip(const CCommandContext& context, const CCommand& args) {
    if (!sv_cheats->GetInt()) {
        if (LoggingSystem_IsChannelEnabled(LOG_CONSOLE, LS_ASSERT))
            LoggingSystem_Log(LOG_CONSOLE, LS_ASSERT, "sv_cheats must be set to 1\n");
        return;
    }
    CBasePlayer* pPlayer = UTIL_GetCommandClient();
    if (pPlayer && pPlayer->IsPlayer()) {
        if (args.ArgC() >= 2) {
            bool bEnable = V_atoi(args[1]) != 0;
            if (bEnable && pPlayer->m_MoveType != MOVETYPE_NOCLIP)
                EnableNoClip(pPlayer);
            else if (!bEnable && pPlayer->m_MoveType == MOVETYPE_NOCLIP)
                DisableNoClip(pPlayer);
        } else {
            if (pPlayer->m_MoveType != MOVETYPE_NOCLIP)
                EnableNoClip(pPlayer);
            else
                DisableNoClip(pPlayer);
        }
    }
}
