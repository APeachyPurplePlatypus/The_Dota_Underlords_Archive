#pragma once
// src: str (21 server.dll Engine/DAC ConCommands: 0x2acc50..0x9dc8b0, 27 .pdata rows / 2,411 B;
//           "env_time_of_day", "flushing & reloading scenes.cache\n", "Server game time: %f\n",
//           "Format: ent_teleport <entity name>\n", "SV:  can't autosavedangerousissafe, no IEntity2SaveRestore\n",
//           "Save Restore: Save Directory Cleared. Set as Save\\ \n", "SV:  can't %s, no IEntity2SaveRestore\n",
//           "vr_vrfly_does_noclip: %d", "autosavedangerous", "autosave", "SourceTV not active.\n",
//           "Incorrect parameters. Format: <category id> <line>\n");
//      imp (tier0.dll!Msg, tier0.dll!ConMsg, tier0.dll!Warning, tier0.dll!V_atoi,
//           tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log);
//      reads frozen client_command_args.h, server_entities.h, gameentitysystem.h, gameeventmanager.h, tier1/utlmemory.h read-only.
// Standalone Source 2 server Engine & DAC ConCommand handlers header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_command_args.h"
#include "source2/server_entities.h"
#include "source2/gameeventmanager.h"
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlmap.h"
#include "source2/steamnetworkingtypes.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pStr);
extern "C" int atoi(const char* pStr);

class CDebugHistory;
class CLoadingSpawnGroup;
class CSaveRestoreBlockSet;

namespace ServerEngineCmdDetail {

// src: guess - account and connection indexes inferred from server.dll:0x2a88d0 and 0x39e820.
struct ServerConnection;
struct CDACServerNetStats {
    CUtlMap<uint32_t, ServerConnection*, int, CDefLess<uint32_t>> m_byAccount;
    CUtlVector<ServerConnection*> m_connections;
    CUtlMap<HSteamNetConnection, ServerConnection*, int, CDefLess<HSteamNetConnection>> m_byHandle;
    HSteamNetPollGroup m_hPollGroup;

    void ProcessClientMessage(uint32_t accountID, const void* data, int size); // src: guess - server.dll:0x2ac160

    void PrintMessageReport();                // src: server.dll:0x2ac8c0
    void PrintNetBufferReport(int32_t nMode); // src: server.dll:0x2acc70
};

static_assert(offsetof(CDACServerNetStats, m_hPollGroup) == 0x78, "Server poll group");

struct CEntityClassIterator {
    CEntityClassIterator(void* pStart, const char* pszClassname, void* pFilter, int32_t nFlags); // src: server.dll:0xb1c8f0
    void* Next(); // src: server.dll:0xb2a3f0

    uint64_t m_aIterFields[6]; // +0x00..+0x30
};

struct CTimeOfDayEntity {
    void ReloadTimeOfDay(); // src: server.dll:0x3bd380
};

struct CTimeOfDayPreviewer {
    void ReloadPreview(); // src: server.dll:0x3be3d0
};

struct CTimeOfDayPreviewerList {
    int32_t m_nCount;                 // +0x00
    CTimeOfDayPreviewer** m_ppItems;  // +0x08
};
static_assert(offsetof(CTimeOfDayPreviewerList, m_ppItems) == 0x08, "CTimeOfDayPreviewerList::m_ppItems");

class IEntity2SaveRestore {
public:
    virtual void Sr00(); virtual void Sr01(); virtual void Sr02();
    virtual bool IsRestoring();                                                        // slot 3 (+0x18)
    // slot 4 (+0x20): server.dll:0x742cf5. guess: every name
    virtual void RestoreSpawnGroupEntities(CSaveRestoreBlockSet* pBlockSet, void* pSource, CLoadingSpawnGroup* pGroup, int nArg, void* pInfo, void* pContext, void* pResult);
    virtual void Sr05(); virtual void Sr06(); virtual void Sr07();
    virtual void Sr08(); virtual void Sr09(); virtual void Sr10();
    virtual void ClearSaveDir();                                                       // slot 11 (+0x58): server.dll:0x72f2a0; str "SAVE/"; name guess (Source SDK CLogicAutosave::InputSave calls engine->ClearSaveDir() here)
    virtual void Sr12(); virtual void Sr13(); virtual void Sr14(); virtual void Sr15();
    virtual void Sr16(); virtual void Sr17(); virtual void Sr18(); virtual void Sr19();
    virtual void Sr20(); virtual void Sr21(); virtual void Sr22(); virtual void Sr23();
    virtual void Sr24(); virtual void Sr25(); virtual void Sr26();
    virtual void SaveGame(bool bDangerous, const char* pszName, const CCommand& args); // slot 27 (+0xd8)
    virtual void MarkAutosaveSafe();                                                   // slot 28 (+0xe0)
    virtual void Sr29(); virtual void Sr30(); virtual void Sr31(); virtual void Sr32();
    virtual void Sr33(); virtual void Sr34(); virtual void Sr35(); virtual void Sr36();
    virtual void SetSaveDirectory(const char* pszDir);                                 // slot 37 (+0x128)
    virtual const char* GetSaveDirectory();                                            // slot 38 (+0x130)

    void FinishAsyncSave(); // src: server.dll:0x728a70
};

struct CGameEventFileEntry {
    const char* m_pszFilename; // +0x00
    int32_t m_nFlags;          // +0x08
    int32_t m_nReserved;       // +0x0c
};
static_assert(sizeof(CGameEventFileEntry) == 0x10, "CGameEventFileEntry size");

struct CGameEventFileList {
    int32_t m_nCount;                  // +0x00
    CGameEventFileEntry* m_pEntries;   // +0x08
};

class IServerGameEventManager {
public:
    virtual ~IServerGameEventManager();
    virtual void LoadEventsFromFile(const char* pszFilename, int32_t nFlags); // slot 1 (+0x08)
};

class ITeleportableEntity {
public:
    virtual void Tp000(); virtual void Tp001(); virtual void Tp002(); virtual void Tp003();
    virtual void Tp004(); virtual void Tp005(); virtual void Tp006(); virtual void Tp007();
    virtual void Tp008(); virtual void Tp009(); virtual void Tp010(); virtual void Tp011();
    virtual void Tp012(); virtual void Tp013(); virtual void Tp014(); virtual void Tp015();
    virtual void Tp016(); virtual void Tp017(); virtual void Tp018(); virtual void Tp019();
    virtual void Tp020(); virtual void Tp021(); virtual void Tp022(); virtual void Tp023();
    virtual void Tp024(); virtual void Tp025(); virtual void Tp026(); virtual void Tp027();
    virtual void Tp028(); virtual void Tp029(); virtual void Tp030(); virtual void Tp031();
    virtual void Tp032(); virtual void Tp033(); virtual void Tp034(); virtual void Tp035();
    virtual void Tp036(); virtual void Tp037(); virtual void Tp038(); virtual void Tp039();
    virtual void Tp040(); virtual void Tp041(); virtual void Tp042(); virtual void Tp043();
    virtual void Tp044(); virtual void Tp045(); virtual void Tp046(); virtual void Tp047();
    virtual void Tp048(); virtual void Tp049(); virtual void Tp050(); virtual void Tp051();
    virtual void Tp052(); virtual void Tp053(); virtual void Tp054(); virtual void Tp055();
    virtual void Tp056(); virtual void Tp057(); virtual void Tp058(); virtual void Tp059();
    virtual void Tp060(); virtual void Tp061(); virtual void Tp062(); virtual void Tp063();
    virtual void Tp064(); virtual void Tp065(); virtual void Tp066(); virtual void Tp067();
    virtual void Tp068(); virtual void Tp069(); virtual void Tp070(); virtual void Tp071();
    virtual void Tp072(); virtual void Tp073(); virtual void Tp074(); virtual void Tp075();
    virtual void Tp076(); virtual void Tp077(); virtual void Tp078(); virtual void Tp079();
    virtual void Tp080(); virtual void Tp081(); virtual void Tp082(); virtual void Tp083();
    virtual void Tp084(); virtual void Tp085(); virtual void Tp086(); virtual void Tp087();
    virtual void Tp088(); virtual void Tp089(); virtual void Tp090(); virtual void Tp091();
    virtual void Tp092(); virtual void Tp093(); virtual void Tp094(); virtual void Tp095();
    virtual void Tp096(); virtual void Tp097(); virtual void Tp098(); virtual void Tp099();
    virtual void Tp100(); virtual void Tp101(); virtual void Tp102(); virtual void Tp103();
    virtual void Tp104(); virtual void Tp105(); virtual void Tp106(); virtual void Tp107();
    virtual void Tp108(); virtual void Tp109(); virtual void Tp110(); virtual void Tp111();
    virtual void Tp112(); virtual void Tp113(); virtual void Tp114(); virtual void Tp115();
    virtual void Tp116(); virtual void Tp117(); virtual void Tp118(); virtual void Tp119();
    virtual void Tp120(); virtual void Tp121(); virtual void Tp122(); virtual void Tp123();
    virtual void Tp124(); virtual void Tp125(); virtual void Tp126(); virtual void Tp127();
    virtual void Tp128(); virtual void Tp129(); virtual void Tp130(); virtual void Tp131();
    virtual void Tp132(); virtual void Tp133();
    virtual void Teleport(const Vector* pOrigin, const void* pAngles, const void* pVelocity); // slot 134 (+0x430)
};

class IGlobalStateTable {
public:
    virtual void Gs00(); virtual void Gs01(); virtual void Gs02(); virtual void Gs03();
    virtual void Gs04(); virtual void Gs05(); virtual void Gs06(); virtual void Gs07();
    virtual void Gs08(); virtual void Gs09(); virtual void Gs10(); virtual void Gs11();
    virtual void Gs12(); virtual void Gs13(); virtual void Gs14();
    virtual void* GetGlobalStates(); // slot 15 (+0x78)
};

// src: server.dll:0x93de00, cache query output at rsp+0x20.
// guess: names and types of the unused summary fields follow their store widths.
struct SceneSummary_t {
    uint32_t m_nDurationMS = 0;
    float m_flValue = 0.0f;
    bool m_bFlag = false;
    const char* m_pData = nullptr;
};
static_assert(sizeof(SceneSummary_t) == 0x18, "SceneSummary_t size");

class ISceneFileCache {
public:
    virtual void Sc00(); virtual void Sc01(); virtual void Sc02(); virtual void Sc03();
    virtual void Sc04(); virtual void Sc05(); virtual void Sc06(); virtual void Sc07();
    virtual void Sc08(); virtual void Sc09(); virtual void Sc10(); virtual void Sc11();
    virtual void Sc12();
    virtual bool GetSceneSummary(const char* filename, SceneSummary_t& summary); // slot 13 (+0x68)
    virtual void Reload(); // slot 14 (+0x70)
};

class IVREngineServer {
public:
    virtual void Vr00(); virtual void Vr01(); virtual void Vr02(); virtual void Vr03();
    virtual void Vr04(); virtual void Vr05(); virtual void Vr06(); virtual void Vr07();
    virtual void Vr08(); virtual void Vr09(); virtual void Vr10(); virtual void Vr11();
    virtual void Vr12(); virtual void Vr13(); virtual void Vr14(); virtual void Vr15();
    virtual void Vr16(); virtual void Vr17(); virtual void Vr18(); virtual void Vr19();
    virtual void Vr20(); virtual void Vr21(); virtual void Vr22(); virtual void Vr23();
    virtual void Vr24(); virtual void Vr25(); virtual void Vr26(); virtual void Vr27();
    virtual void Vr28(); virtual void Vr29(); virtual void Vr30(); virtual void Vr31();
    virtual void Vr32(); virtual void Vr33(); virtual void Vr34(); virtual void Vr35();
    virtual void Vr36(); virtual void Vr37(); virtual void Vr38(); virtual void Vr39();
    virtual void Vr40(); virtual void Vr41(); virtual void Vr42(); virtual void Vr43();
    virtual void Vr44(); virtual void Vr45(); virtual void Vr46(); virtual void Vr47();
    virtual void Vr48(); virtual void Vr49(); virtual void Vr50(); virtual void Vr51();
    virtual void Vr52(); virtual void Vr53(); virtual void Vr54(); virtual void Vr55();
    virtual void Vr56(); virtual void Vr57(); virtual void Vr58(); virtual void Vr59();
    virtual void Vr60(); virtual void Vr61(); virtual void Vr62(); virtual void Vr63();
    virtual void Vr64(); virtual void Vr65(); virtual void Vr66(); virtual void Vr67();
    virtual void Vr68(); virtual void Vr69(); virtual void Vr70(); virtual void Vr71();
    virtual void Vr72(); virtual void Vr73(); virtual void Vr74(); virtual void Vr75();
    virtual void Vr76(); virtual void Vr77(); virtual void Vr78(); virtual void Vr79();
    virtual void Vr80(); virtual void Vr81(); virtual void Vr82(); virtual void Vr83();
    virtual void Vr84(); virtual void Vr85(); virtual void Vr86(); virtual void Vr87();
    virtual void Vr88(); virtual void Vr89(); virtual void Vr90(); virtual void Vr91();
    virtual void Vr92(); virtual void Vr93(); virtual void Vr94(); virtual void Vr95();
    virtual void Vr96();
    virtual bool IsInGame(); // slot 97 (+0x308)
};

struct CServerGCClientHost {
    uint64_t m_aHostFields[6];      // +0x000..+0x030
    uint8_t m_aClientBytes[0x2c9];  // +0x030..+0x2f9
    bool m_bSimulateGCDown;         // +0x2f9
};
static_assert(offsetof(CServerGCClientHost, m_bSimulateGCDown) == 0x2f9, "CServerGCClientHost::m_bSimulateGCDown");

extern CUtlVectorMemAlloc<void*> g_DACActiveNPCs;       // src: server.dll:0x1274078
extern void* g_pServerEntSystem;                        // src: server.dll:0x12538a0
extern uint32_t g_unServerCurTime;                      // src: server.dll:0x1253e7c
extern uint32_t g_unMaxUptimeShutdownTime;              // src: server.dll:0x1275cac
extern uint32_t g_unScheduledShutdownTime;              // src: server.dll:0x1275cb0
extern const char* g_pszScheduledShutdownMsg;           // src: server.dll:0x1275cb8
extern uint32_t g_unServerState;                        // src: server.dll:0x1275cc0
extern void* g_pServerLobby;                            // src: server.dll:0x1275ce0
extern uint64_t g_unMatchReservation;                   // src: server.dll:0x1275ce8
extern CTimeOfDayPreviewerList g_TimeOfDayPreviewers;   // src: server.dll:0x1277a78
extern CGameEntitySystem* g_pSaveEntitySystem;          // src: server.dll:0x12b3880
extern int g_nLogSaveRestore;                           // src: server.dll:0x127ca98
extern int g_nLogSaveCommands;                          // src: server.dll:0x1289198
extern CGameEventFileList g_GameEventFiles;             // src: server.dll:0x11f6c08
extern IServerGameEventManager g_ServerGameEventMgr;    // src: server.dll:0x11f6b50
extern int g_nLogDbgHist;                               // src: server.dll:0x127ebec
extern IGlobalStateTable g_GlobalStateTable;            // src: server.dll:0x11f8db0
extern void* g_HLTVDirector;                            // src: server.dll:0x11f8f50
extern void* g_pHLTVServer;                             // src: server.dll:0x11f8f80
extern int g_nLogChoreoChannel;                         // src: server.dll:0x1286438
extern ISceneFileCache* g_pSceneFileCache;              // src: server.dll:0x12b5f98
extern int32_t g_nSceneFlushCount;                      // src: server.dll:0x11e1230
extern int32_t g_nCmdClientIdx;                         // src: server.dll:0x127eeb8
extern void* g_pSoundscapeDebugTarget;                  // src: server.dll:0x126e6d0
extern bool g_bVRFlyDoesNoclip;                         // src: server.dll:0x11e7d88
extern IVREngineServer* g_pVREngineServer;              // src: server.dll:0x12543f8
extern CServerGCClientHost* g_pServerGCClient;          // src: server.dll:0x12bdac8

CDACServerNetStats* GetDACServerNetStats();                             // src: server.dll:0x2a88d0
void RemoveServerEntity(void* pEntSys, void* pEnt);                     // src: server.dll:0xb2b7e0
bool FindTeleportTarget(const CCommand& args, ITeleportableEntity** ppEnt, Vector* pPos, bool bFlag); // src: server.dll:0x7e1680
CDebugHistory* GetDebugHistoryWritable();                               // src: server.dll:0x81be60
void DebugHistory_AddLine(CDebugHistory* pHist, int32_t nCategory, const char* pszLine); // src: server.dll:0x81b930
void DumpGlobalStates(void* pTable, bool bVerbose);                     // src: server.dll:0x75ba40
void FireHLTVDirectorEvent(void* pDirector, IGameEvent* pEvent, bool bFlag); // src: server.dll:0x86aa20
bool ServerCmdIsDedicated();                                            // src: server.dll:0xbfefc0
void PrintSoundscapeDebugInfo();                                        // src: server.dll:0x960c60
void ApplyVRFlyNoclipChange();                                          // src: server.dll:0x96de40
void SetSimulateGCDown(void* pClient, bool bDown);                      // src: server.dll:0xb4c340

} // namespace ServerEngineCmdDetail

void CC_DAC_ServerMsgReport(const CCommandContext& ctx, const CCommand& args);         // server.dll:0x2acc50 (21 B)
void CC_DAC_ServerNetBufferReport(const CCommandContext& ctx, const CCommand& args);   // server.dll:0x2ad070 (53 B)
void CC_DAC_DestroyNPCs(const CCommandContext& ctx, const CCommand& args);             // server.dll:0x2c0dd0 (162 B)
void CC_Server_DumpState(const CCommandContext& ctx, const CCommand& args);            // server.dll:0x320120 (179 B)
void CC_TimeOfDay_Reload(const CCommandContext& ctx, const CCommand& args);            // server.dll:0x3be8e0 (3ch, 121 B)
void CC_Save_SetSubdirectory(const CCommandContext& ctx, const CCommand& args);        // server.dll:0x727050 (244 B)
void CC_Save_ClearSubdirectory(const CCommandContext& ctx, const CCommand& args);      // server.dll:0x727150 (94 B)
void CC_AutosaveDangerous(const CCommandContext& ctx, const CCommand& args);           // server.dll:0x731b50 (129 B)
void CC_Autosave(const CCommandContext& ctx, const CCommand& args);                    // server.dll:0x731be0 (129 B)
void CC_AutosaveDangerousIsSafe(const CCommandContext& ctx, const CCommand& args);     // server.dll:0x731c70 (90 B)
void CC_Save_FinishAsync(const CCommandContext& ctx, const CCommand& args);            // server.dll:0x731cd0 (112 B)
void CC_Net_ReloadGameEvents(const CCommandContext& ctx, const CCommand& args);        // server.dll:0x74db90 (3ch, 104 B)
void CC_Ent_Teleport(const CCommandContext& ctx, const CCommand& args);                // server.dll:0x7e1b80 (85 B)
void CC_DbgHist_AddLine(const CCommandContext& ctx, const CCommand& args);             // server.dll:0x81c0b0 (3ch, 186 B)
void CC_DumpGlobals(const CCommandContext& ctx, const CCommand& args);                 // server.dll:0x865110 (35 B)
void CC_TV_Msg(const CCommandContext& ctx, const CCommand& args);                      // server.dll:0x86e210 (167 B)
void CC_Scene_Flush(const CCommandContext& ctx, const CCommand& args);                 // server.dll:0x9478a0 (73 B)
void CC_SV_SoundscapePrintDebugInfo(const CCommandContext& ctx, const CCommand& args); // server.dll:0x960c20 (58 B)
void CC_VR_VRFlyDoesNoclip(const CCommandContext& ctx, const CCommand& args);          // server.dll:0x96dcf0 (113 B)
void CC_ServerGameTime(const CCommandContext& ctx, const CCommand& args);              // server.dll:0x98c4f0 (83 B)
void CC_SV_DevSimulateGCDown(const CCommandContext& ctx, const CCommand& args);        // server.dll:0x9dc8b0 (64 B)
