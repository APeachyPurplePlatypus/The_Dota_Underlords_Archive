// src: disasm server.dll:0xa18100 (NavMergeMeshCompletion, 592 B, 3 chunks;
//      str "nav_merge_mesh", "maps/*_selected_*.txt", "MOD", "_selected_", "%s %s"),
//      server.dll:0xa04480 (NavSwitchMeshConCmd, 309 B, 7 chunks; str "Usage: switch_nav filename\n").
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/server_nav_commands.h"

// server.dll:0xa18100 (592 B, 3 chunks); guess: name
void NavMergeMeshCompletion(const char* pszPartial, CUtlVector<CUtlString>& commands) {
    const char* pszCmd = "nav_merge_mesh";
    int nCmdLen = static_cast<int>(strlen(pszCmd));
    pszPartial += nCmdLen + 1;
    int nPartialLen = static_cast<int>(strlen(pszPartial));

    FileFindHandle_t findHandle;
    const char* pszFilename = filesystem->FindFirstEx("maps/*_selected_*.txt", "MOD", &findHandle);
    while (pszFilename) {
        char szBase[260];
        _V_FileBase(pszFilename, szBase, sizeof(szBase));
        if (_V_strnicmp_fast(szBase, pszPartial, nPartialLen) == 0 && V_stristr_fast(szBase, "_selected_") != nullptr) {
            int idx = commands.AddToTail();
            commands[idx].Format("%s %s", pszCmd, szBase);
            if (commands.Count() == 64) {
                return;
            }
        }
        pszFilename = filesystem->FindNext(&findHandle);
    }
    filesystem->FindClose(&findHandle);
}

// server.dll:0xa04480 (309 B, 7 chunks); guess: name
void NavSwitchMeshConCmd(const CCommandContext& context, const CCommand& args) {
    (void)context;
    if (args.ArgC() != 2) {
        Msg("Usage: switch_nav filename\n");
        return;
    }
    char szBase[260];
    _V_FileBase(args[1], szBase, sizeof(szBase));
    CNavGameSystem* pNavSys = g_pNavGameSystem;
    SpawnGroupHandle_t hSpawnGroup = g_pSpawnGroupMgr->FindSpawnGroupHandleByName(szBase);
    if (hSpawnGroup == 0)
        return;
    int i = pNavSys->m_mapSpawnGroupNavMeshes.FindKey(hSpawnGroup);
    if (i != pNavSys->m_mapSpawnGroupNavMeshes.InvalidIndex())
        pNavSys->ActivateNavMesh(pNavSys->m_mapSpawnGroupNavMeshes[i], false);
}
