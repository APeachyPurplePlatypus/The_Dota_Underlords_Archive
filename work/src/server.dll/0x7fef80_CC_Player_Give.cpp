// src: str "item_suit", "give: Encountered unknown entity class name"; public Source SDK game/server/client.cpp CC_Player_Give
//      (console command give)
#include "source2/client_command_args.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/entity_spawner_key_values.h"

extern ConVar* sv_cheats; // src: server.dll:0x12b5660
extern CGameEntitySystem* g_pGameEntitySystem; // src: server.dll:0x12538a0

extern "C" __declspec(dllimport) void Warning(const char* pszFormat, ...);
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pszFirst, const char* pszSecond);
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) char* V_strlower_fast(char* pStr);                         // src: imp:tier0.dll!V_strlower_fast

// server.dll:0x7fef80 (491 B)
void CC_Player_Give(const CCommandContext& context, const CCommand& args) {
    CBasePlayer* pPlayer = UTIL_GetCommandClient();
    if (pPlayer && pPlayer->IsPlayer() && (gpGlobals->m_nMaxClients == 1 || sv_cheats->GetBool()) && args.ArgC() >= 2) {
        char szItemName[256];
        _V_strncpy(szItemName, args[1], sizeof(szItemName));
        V_strlower_fast(szItemName);

        // The suit is given without its pickup sound
        if (!V_stricmp_fast(szItemName, "item_suit")) {
            pPlayer->EquipSuit(false);
            return;
        }

        if (!FindEntityClass(g_pGameEntitySystem, szItemName, nullptr)) {
            Warning("give: Encountered unknown entity class name \"%s\"\n", szItemName);
            return;
        }

        CUtlSymbolLarge iszItem = g_pGameEntitySystem->AllocPooledString(szItemName);
        pPlayer->GiveNamedItem(iszItem.String());
    }
}
