// src: str (21 server.dll Engine/DAC ConCommands: 0x2acc50..0x9dc8b0, 27 .pdata rows / 2,411 B);
//      reads frozen client_command_args.h, server_entities.h, gameentitysystem.h, gameeventmanager.h, tier1/utlmemory.h read-only.
// Reconstructed Source 2 server Engine & DAC console commands.
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_engine_dac_concommands.h"

using namespace ServerEngineCmdDetail;

// server.dll:0x2acc50 (21 B) - dac_server_msg_report
void CC_DAC_ServerMsgReport(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    GetDACServerNetStats()->PrintMessageReport();
}

// server.dll:0x2ad070 (53 B) - dac_server_net_buffer_report
void CC_DAC_ServerNetBufferReport(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    int32_t nMode;
    if (args.ArgC() > 1) {
        nMode = V_atoi(args.m_ppArgv[1]);
    } else {
        nMode = -1;
    }
    GetDACServerNetStats()->PrintNetBufferReport(nMode);
}

// server.dll:0x2c0dd0 (162 B) - dac_destroy_npcs
void CC_DAC_DestroyNPCs(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    CUtlVectorMemAlloc<void*> vecTemp;
    vecTemp.m_Memory.m_pMemory = g_DACActiveNPCs.m_Memory.m_pMemory;
    vecTemp.m_Memory.m_nAllocationCount = g_DACActiveNPCs.m_Memory.m_nAllocationCount;
    vecTemp.m_Memory.m_nGrowSize = g_DACActiveNPCs.m_Memory.m_nGrowSize;
    vecTemp.m_Size = g_DACActiveNPCs.m_Size;
    g_DACActiveNPCs.m_Memory.m_nAllocationCount = 0;
    g_DACActiveNPCs.m_Memory.m_nGrowSize = 0;
    g_DACActiveNPCs.m_Memory.m_pMemory = nullptr;
    g_DACActiveNPCs.m_Size = 0;
    void** pCur = vecTemp.Base();
    void** pEnd = pCur + vecTemp.Count();
    for (; pCur != pEnd; ++pCur) {
        void* pNpc = *pCur;
        if (pNpc) {
            RemoveServerEntity(g_pServerEntSystem, pNpc);
        }
    }
}

// server.dll:0x320120 (179 B) - server_dump_state
void CC_Server_DumpState(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    Msg("Current State: %u - Lobby: %s\n", g_unServerState, g_pServerLobby ? "Yes" : "No");
    if (g_unMatchReservation) {
        Msg("\tMatch reservation: %llu\n", g_unMatchReservation);
    }
    uint32_t nSched = g_unScheduledShutdownTime;
    if (nSched) {
        const char* pszMsg = g_pszScheduledShutdownMsg ? g_pszScheduledShutdownMsg : "";
        Msg("\tScheduled Shutdown: %u (%u seconds from now) Msg: %s\n", nSched, nSched - g_unServerCurTime, pszMsg);
    }
    uint32_t nMax = g_unMaxUptimeShutdownTime;
    if (nMax) {
        uint32_t nNow = g_unServerCurTime;
        uint32_t nTarget = (nMax > nNow) ? nMax : nNow;
        Msg("\tMax uptime scheduled Shutdown: %u (%u seconds from now)\n", nMax, nTarget - nNow);
    }
}

// server.dll:0x3be8e0 (3ch: 0x3be8e0, 0x3be927, 0x3be953, total 121 B) - timeofday_reload
void CC_TimeOfDay_Reload(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    CEntityClassIterator iter(nullptr, "env_time_of_day", nullptr, 0);
    CTimeOfDayEntity* pEntity = static_cast<CTimeOfDayEntity*>(iter.Next());
    if (pEntity) {
        pEntity->ReloadTimeOfDay();
        return;
    }
    for (int32_t i = 0; i < g_TimeOfDayPreviewers.m_nCount; ++i) {
        g_TimeOfDayPreviewers.m_ppItems[i]->ReloadPreview();
    }
}

// server.dll:0x727050 (244 B) - save_set_subdirectory
void CC_Save_SetSubdirectory(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() != 2) {
        if (LoggingSystem_IsChannelEnabled(g_nLogSaveRestore, LS_WARNING)) {
            LoggingSystem_Log(g_nLogSaveRestore, LS_WARNING,
                "Usage: save_set_subdirectory <subdirectory>. Use \"save_clear_subdirectory\" to clear active save sub directory \n");
        }
        if (g_pSaveEntitySystem && LoggingSystem_IsChannelEnabled(g_nLogSaveRestore, LS_WARNING)) {
            LoggingSystem_Log(g_nLogSaveRestore, LS_WARNING,
                "Current Sub Directory : Save\\%s\n",
                static_cast<IEntity2SaveRestore*>(g_pSaveEntitySystem->m_pListenerAux)->GetSaveDirectory());
        }
        return;
    }
    if (g_pSaveEntitySystem) {
        static_cast<IEntity2SaveRestore*>(g_pSaveEntitySystem->m_pListenerAux)->SetSaveDirectory(args.m_ppArgv[1]);
        if (LoggingSystem_IsChannelEnabled(g_nLogSaveRestore, LS_WARNING)) {
            LoggingSystem_Log(g_nLogSaveRestore, LS_WARNING,
                "Save Restore: Save Directory set as Save\\%s\\ \n",
                args.Arg(1));
        }
    }
}

// server.dll:0x727150 (94 B) - save_clear_subdirectory
void CC_Save_ClearSubdirectory(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!g_pSaveEntitySystem) {
        return;
    }
    static_cast<IEntity2SaveRestore*>(g_pSaveEntitySystem->m_pListenerAux)->SetSaveDirectory("");
    if (LoggingSystem_IsChannelEnabled(g_nLogSaveRestore, LS_WARNING)) {
        LoggingSystem_Log(g_nLogSaveRestore, LS_WARNING, "Save Restore: Save Directory Cleared. Set as Save\\ \n");
    }
}

// server.dll:0x731b50 (129 B) - autosavedangerous
void CC_AutosaveDangerous(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    IEntity2SaveRestore* pSave = static_cast<IEntity2SaveRestore*>(g_pSaveEntitySystem->m_pListenerAux);
    if (!pSave) {
        if (LoggingSystem_IsChannelEnabled(g_nLogSaveCommands, LS_ASSERT)) {
            LoggingSystem_Log(g_nLogSaveCommands, LS_ASSERT, "SV:  can't %s, no IEntity2SaveRestore\n", args.Arg(0));
        }
        return;
    }
    pSave->SaveGame(true, "autosavedangerous", args);
}

// server.dll:0x731be0 (129 B) - autosave
void CC_Autosave(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    IEntity2SaveRestore* pSave = static_cast<IEntity2SaveRestore*>(g_pSaveEntitySystem->m_pListenerAux);
    if (!pSave) {
        if (LoggingSystem_IsChannelEnabled(g_nLogSaveCommands, LS_ASSERT)) {
            LoggingSystem_Log(g_nLogSaveCommands, LS_ASSERT, "SV:  can't %s, no IEntity2SaveRestore\n", args.Arg(0));
        }
        return;
    }
    pSave->SaveGame(false, "autosave", args);
}

// server.dll:0x731c70 (90 B) - autosavedangerousissafe
void CC_AutosaveDangerousIsSafe(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    IEntity2SaveRestore* pSave = static_cast<IEntity2SaveRestore*>(g_pSaveEntitySystem->m_pListenerAux);
    if (!pSave) {
        if (LoggingSystem_IsChannelEnabled(g_nLogSaveCommands, LS_ASSERT)) {
            LoggingSystem_Log(g_nLogSaveCommands, LS_ASSERT, "SV:  can't autosavedangerousissafe, no IEntity2SaveRestore\n");
        }
        return;
    }
    pSave->MarkAutosaveSafe();
}

// server.dll:0x731cd0 (112 B) - save_finish_async
void CC_Save_FinishAsync(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    IEntity2SaveRestore* pSave = static_cast<IEntity2SaveRestore*>(g_pSaveEntitySystem->m_pListenerAux);
    if (!pSave) {
        if (LoggingSystem_IsChannelEnabled(g_nLogSaveCommands, LS_ASSERT)) {
            LoggingSystem_Log(g_nLogSaveCommands, LS_ASSERT, "SV:  can't %s, no IEntity2SaveRestore\n", args.Arg(0));
        }
        return;
    }
    pSave->FinishAsyncSave();
}

// server.dll:0x74db90 (3ch: 0x74db90, 0x74dba0, 0x74dbf2, total 104 B) - net_reloadgameevents
void CC_Net_ReloadGameEvents(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    for (int32_t i = 0; i < g_GameEventFiles.m_nCount; ++i) {
        const CGameEventFileEntry& entry = g_GameEventFiles.m_pEntries[i];
        const char* pszFile = entry.m_pszFilename ? entry.m_pszFilename : "";
        (&g_ServerGameEventMgr)->LoadEventsFromFile(pszFile, entry.m_nFlags);
    }
}

// server.dll:0x7e1b80 (85 B) - ent_teleport
void CC_Ent_Teleport(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        Msg("Format: ent_teleport <entity name>\n");
        return;
    }
    ITeleportableEntity* pEnt;
    Vector vecPos;
    if (FindTeleportTarget(args, &pEnt, &vecPos, false)) {
        pEnt->Teleport(&vecPos, nullptr, nullptr);
    }
}

// server.dll:0x81c0b0 (3ch: 0x81c0b0, 0x81c0d8, 0x81c148, total 186 B) - dbghist_addline
void CC_DbgHist_AddLine(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 3) {
        Warning("Incorrect parameters. Format: <category id> <line>\n");
        return;
    }
    int32_t nCategory = atoi(args.m_ppArgv[1]);
    const char* pszLine = (args.ArgC() <= 2) ? "" : args.m_ppArgv[2];
    IEntity2SaveRestore* pSave = static_cast<IEntity2SaveRestore*>(g_pSaveEntitySystem->m_pListenerAux);
    if (pSave && pSave->IsRestoring()) {
        if (LoggingSystem_IsChannelEnabled(g_nLogDbgHist, LS_MESSAGE)) {
            LoggingSystem_Log(g_nLogDbgHist, LS_MESSAGE, "GetDebugHistoryWritable not available during restore.\n");
        }
        return;
    }
    CDebugHistory* pHist = GetDebugHistoryWritable();
    if (pHist) {
        DebugHistory_AddLine(pHist, nCategory, pszLine);
    }
}

// server.dll:0x865110 (35 B) - dump_globals
void CC_DumpGlobals(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    DumpGlobalStates((&g_GlobalStateTable)->GetGlobalStates(), false);
}

// server.dll:0x86e210 (167 B) - tv_msg
void CC_TV_Msg(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszMsg = args.ArgS();
    if (!g_pHLTVServer) {
        ConMsg("SourceTV not active.\n");
        return;
    }
    IGameEvent* pEvent = g_pGameEventManager->CreateEvent("hltv_message", true, nullptr);
    if (pEvent) {
        pEvent->SetString("text", pszMsg);
        FireHLTVDirectorEvent(&g_HLTVDirector, pEvent, false);
        g_pGameEventManager->FreeEvent(pEvent);
    }
}

// server.dll:0x9478a0 (73 B) - scene_flush
void CC_Scene_Flush(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (LoggingSystem_IsChannelEnabled(g_nLogChoreoChannel, LS_WARNING)) {
        LoggingSystem_Log(g_nLogChoreoChannel, LS_WARNING, "flushing & reloading scenes.cache\n");
    }
    g_pSceneFileCache->Reload();
    ++g_nSceneFlushCount;
}

// server.dll:0x960c20 (58 B) - sv_soundscape_printdebuginfo
void CC_SV_SoundscapePrintDebugInfo(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    int32_t nPlayerIndex = g_nCmdClientIdx + 1;
    if (ServerCmdIsDedicated() && nPlayerIndex > 0) {
        return;
    }
    if (nPlayerIndex > 1) {
        return;
    }
    if (g_pSoundscapeDebugTarget) {
        PrintSoundscapeDebugInfo();
    }
}

// server.dll:0x96dcf0 (113 B) - vr_vrfly_does_noclip
void CC_VR_VRFlyDoesNoclip(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() == 1) {
        Msg("vr_vrfly_does_noclip: %d", g_bVRFlyDoesNoclip ? 1 : 0);
        return;
    }
    bool bEnable = (args.Arg(1)[0] == '1');
    if (bEnable != g_bVRFlyDoesNoclip) {
        g_bVRFlyDoesNoclip = bEnable;
        if (g_pVREngineServer && g_pVREngineServer->IsInGame()) {
            ApplyVRFlyNoclipChange();
        }
    }
}

// server.dll:0x98c4f0 (83 B) - server_game_time
void CC_ServerGameTime(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    CGlobalVarsBase* pGlobals = gpGlobals;
    float flTime;
    if (!pGlobals) {
        flTime = 0.0f;
    } else {
        flTime = pGlobals->GetCurTime();
    }
    Msg("Server game time: %f\n", static_cast<double>(flTime));
}

// server.dll:0x9dc8b0 (64 B) - sv_dev_simulate_gcdown
void CC_SV_DevSimulateGCDown(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    CServerGCClientHost* pHost = g_pServerGCClient;
    bool bDown = pHost->m_bSimulateGCDown;
    if (args.ArgC() > 1) {
        bDown = (V_atoi(args.m_ppArgv[1]) != 0);
        pHost = g_pServerGCClient;
    }
    SetSimulateGCDown(pHost->m_aClientBytes, bDown);
}
