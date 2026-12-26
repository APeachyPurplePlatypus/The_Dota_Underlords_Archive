// src: RTTI .?AVCSpawnGroupMgrGameSystem@@ (vtables server.dll:0xe35a10 and, for +0x08, 0xe35aa8); str "spawn_group_activate",
//      "spawn_group_load", "spawn_group_unload", "spawn_group_list". Area game.
#define GAME_DLL
#include "source2/client_command_args.h"
#include "source2/server_spawngroup_mgr.h"
#include "source2/tier1/utldefops.h"

extern int LOG_SPAWNGROUP_MGR; // src: server.dll:0x127ebec, the server's general channel; guess: name

// server.dll:0x407990 (710 B). The implicit destructor, server.dll:0x407ca0 (501 B), comes with it.
CSpawnGroupMgrGameSystem::CSpawnGroupMgrGameSystem()
    : m_Activate(this, "spawn_group_activate", &CSpawnGroupMgrGameSystem::OnActivateCommand, "Activate specified spawngroup.", 0,
                 &CSpawnGroupMgrGameSystem::CompleteActivate),
      m_Load(this, "spawn_group_load", &CSpawnGroupMgrGameSystem::OnLoadCommand, "Load named spawn group.", 0,
             &CSpawnGroupMgrGameSystem::CompleteLoad),
      m_Unload(this, "spawn_group_unload", &CSpawnGroupMgrGameSystem::OnUnloadCommand, "Unload named spawn group.", 0,
               &CSpawnGroupMgrGameSystem::CompleteUnload),
      m_List(this, "spawn_group_list", &CSpawnGroupMgrGameSystem::OnListCommand, "List all spawn groups") {
    if (m_mapGroups.Count() <= 1) {
        m_mapGroups.SetLessFunc(DefLessFunc(SpawnGroupHandle_t));
    }
}

// server.dll:0x40c400 (136 B)
void CSpawnGroupMgrGameSystem::OnActivateCommand(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() != 2) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_WARNING)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_WARNING, "Usage:  %s <groupname>\n", args[0]);
        }
        return;
    }
    SpawnGroupHandle_t hSpawnGroup = FindSpawnGroupHandleByName(args[1]);
    if (hSpawnGroup) {
        ActivateSpawnGroup(hSpawnGroup);
    }
}
