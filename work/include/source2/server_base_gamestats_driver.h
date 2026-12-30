#pragma once
// src: RTTI (.?AVCBaseGameStats_Driver@@ in server.dll, COL off=0x0);
//      reads entity_common.h & client_dac_input.h (CUserCmd) read-only.
// Standalone Source 2 server CBaseGameStats_Driver header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "entity_common.h"
#include "usercmd.h"
#include "tier1/keyvalues.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

// src: public SDK game/shared/gamestats.h CGamestatsData (sizeof 0x10; server.dll:0x8612cf delete size 0x10)
class CGamestatsData {
public:
    ~CGamestatsData() {
        if (m_pKVData) {
            m_pKVData->deleteThis();
            m_pKVData = nullptr;
        }
    }

    KeyValues* m_pKVData; // +0x00
    bool m_bHaveData;     // +0x08
};
static_assert(sizeof(CGamestatsData) == 0x10, "CGamestatsData size");

namespace BaseGameStatsDriverDetail {

// src: public Source SDK eiface.h
enum MapLoadType_t {
    MapLoad_NewGame = 0,
    MapLoad_LoadGame,
    MapLoad_Transition,
    MapLoad_Background,
};

// src: public Source SDK globalvars_base.h (server.dll gpGlobals @ 0x125e630)
struct GlobalVars_t {
    float m_flRealTime;       // +0x00
    int32_t m_nFrameCount;    // +0x04
    float m_flAbsFrameTime;   // +0x08
    float m_flFrameTime;      // +0x0c
    float m_flCurTime;        // +0x10
    int32_t m_nMaxClients;    // +0x14
    int32_t m_nTickCount;     // +0x18
    float m_flTickInterval;   // +0x1c
    float m_flTimerTime;      // +0x20
    void (*m_pfnInit)(int);   // +0x28
    bool m_bInSimulation;     // +0x30
    bool m_bTimeValid;        // +0x31
    const char* m_pszMapName; // +0x38
    void* m_pReserved40;      // +0x40
    void* m_pReserved48;      // +0x48
    MapLoadType_t m_eLoadType; // +0x50
};
static_assert(offsetof(GlobalVars_t, m_eLoadType) == 0x50, "GlobalVars_t::m_eLoadType");
extern GlobalVars_t* gpGlobals; // src: server.dll:0x125e630

enum StatSendType_t {
    STATSEND_LEVELSHUTDOWN,
    STATSEND_APPSHUTDOWN,
    STATSEND_NOTENOUGHPLAYERS,
};

class IBaseGameStatsSink {
public:
    virtual bool UseOldFormat();                    // slot 0 (+0x00)
    virtual void Gs01();
    virtual bool AutoUpload_OnLevelShutdown();      // slot 2 (+0x10)
    virtual void Gs03();
    virtual void Gs04(); virtual void Gs05(); virtual void Gs06(); virtual void Gs07();
    virtual void Event_LevelShutdown(float flElapsed); // slot 8 (+0x40)
    virtual void Gs09();
    virtual void OnLevelShutdown();                 // slot 10 (+0x50)
    virtual void Gs11();
    virtual void ClearStats();                      // slot 12 (+0x60)
    virtual void Gs13(); virtual void Gs14(); virtual void Gs15(); virtual void Gs16();
    virtual void Gs17(); virtual void Gs18(); virtual void Gs19(); virtual void Gs20();
    virtual void Gs21(); virtual void Gs22(); virtual void Gs23(); virtual void Gs24();
    virtual void Gs25(); virtual void Gs26(); virtual void Gs27(); virtual void Gs28();
    virtual void Gs29(); virtual void Gs30(); virtual void Gs31(); virtual void Gs32();
    virtual void Gs33(); virtual void Gs34(); virtual void Gs35(); virtual void Gs36();
    virtual void Gs37(); virtual void Gs38(); virtual void Gs39(); virtual void Gs40();
    virtual bool InitStats(bool bForceSyncWrite);   // slot 41 (+0x148, SDK SaveToFileNOW)
    virtual bool UploadStatsFileNOW();              // slot 42 (+0x150)
    virtual void Gs43(); virtual void Gs44(); virtual void Gs45(); virtual void Gs46();
    virtual bool AutoSave_OnShutdown();             // slot 47 (+0x178)
    virtual void Gs48(); virtual void Gs49(); virtual void Gs50(); virtual void Gs51();
    virtual bool AutoUpload_OnShutdown();           // slot 52 (+0x1a0)

    void LogStatsMessage(const char* pszMsg); // src: server.dll:0x85f9f0
};

extern IBaseGameStatsSink* g_pBaseGameStats; // src: server.dll:0x11a4588
extern int32_t g_nGameStatsCommandClient;    // src: server.dll:0x127eeb8
bool IsGameStatsDedicatedServer();           // src: server.dll:0xbfefc0

struct CGameStatsKVHolder {
    void* m_pKV; // +0x00

    void DeleteThis(); // src: server.dll:0xbdd1b0

    inline ~CGameStatsKVHolder() {
        if (m_pKV) {
            DeleteThis();
        }
    }
};
static_assert(sizeof(CGameStatsKVHolder) == 0x08, "CGameStatsKVHolder size");

struct CBasicGameStatsRecord {
    int32_t m_nCount;
    int32_t m_nSeconds;
    int32_t m_nFirstPlayed;
    int32_t m_nLastPlayed;
    int32_t m_nCommentary;
    int32_t m_nHdr;
    int32_t m_nCaptions;
    int32_t m_nSkill[3];
    bool m_bSteam;
    bool m_bCyberCafe;
    int32_t m_nDeaths;
    int32_t m_nReserved;
    int32_t m_nReserved2;
};
static_assert(sizeof(CBasicGameStatsRecord) == 0x38, "CBasicGameStatsRecord size");

} // namespace BaseGameStatsDriverDetail

// ---- CBaseGameStats_Driver (sizeof 0x1688, inherits frozen CBaseGameSystem 0x18 & embeds frozen CUserCmd 0x350) ----
class CBaseGameStats_Driver : public CBaseGameSystem {
public:
    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GameInit(const EventGameInit_t& msg) override;
    void GameShutdown(const EventGameShutdown_t& msg) override;
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;
    void v22() override; void v23() override; void v24() override; void v25() override;
    void v26() override; void v27() override; void v28() override; void v29() override;
    void v30() override; void v31() override; void v32() override; void v33() override;
    const char* GetName() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;
    // Implicit ??_GCBaseGameStats_Driver (server.dll:0x85f990, 90 B)

    void FlushStatsToFile();       // src: server.dll:0x8613a0
    void CollectData(BaseGameStatsDriverDetail::StatSendType_t sendType); // src: server.dll:0x861770
    void SendData();               // src: server.dll:0x8618c0
    void ResetData();              // src: server.dll:0x861b50
    void LevelShutdownPreEntity(); // server.dll:0x861e50 (27 B)

    BaseGameStatsDriverDetail::CBasicGameStatsRecord m_MapStatRecords[85]; // +0x0018..+0x12b0
    void* m_pMapName;                                         // +0x12b0
    void* m_pStatsPath;                                       // +0x12b8
    float m_flLevelStartTimePrev;                             // +0x12c0
    float m_flPauseStartTime;                                 // +0x12c4
    int32_t m_nMapLoadCount;                                  // +0x12c8
    int32_t m_nMapShutdownCount;                              // +0x12cc
    bool m_bLegacyShuttingDown;                               // +0x12d0
    bool m_bInLevelLegacy;                                    // +0x12d1
    bool m_bPaused;                                           // +0x12d2
    bool m_bFirstLevel;                                       // +0x12d3
    int32_t m_nVersion;                                       // +0x12d4
    uint64_t m_nSessionStartTime;                             // +0x12d8
    int32_t m_nLastSaveTime;                                  // +0x12e0
    float m_flTotalTimeInLevels;                              // +0x12e4
    int32_t m_nNumLevels;                                     // +0x12e8
    int32_t m_nReserved12ec;                                  // +0x12ec
    BaseGameStatsDriverDetail::CGameStatsKVHolder m_KVHolder; // +0x12f0..+0x12f8
    void* m_pActiveSession;                                   // +0x12f8
    void* m_pCustomData;                                      // +0x1300
    int32_t m_nLastCommandTick;                               // +0x1308
    bool m_bWaitingForShutdown;                               // +0x130c
    bool m_bEnabled;                                          // +0x130d
    bool m_bShuttingDown;                                     // +0x130e (src: server.dll:0x86120f)
    bool m_bInLevel;                                          // +0x130f
    float m_flLastInputTime;                                  // +0x1310
    float m_flLastSaveInterval;                               // +0x1314
    int64_t m_tLastUpload;                                    // +0x1318 (src: server.dll:0x86114d, SDK time_t m_tLastUpload)
    float m_flLevelStartTime;                                 // +0x1320
    float m_flReserved1324;                                   // +0x1324
    uint64_t m_nMatchID;                                      // +0x1328
    CUserCmd m_LastUserCmd;                                   // +0x1330..+0x1678 (usercmd.h CUserCmd sizeof 0x348)
    bool m_bPauseActive;                                      // +0x1678 (src: server.dll:0x861e70)
    float m_flPauseStart;                                     // +0x167c (src: server.dll:0x861e70)
    CGamestatsData* m_pGamestatsData;                         // +0x1680..+0x1688 (src: server.dll:0x8612b3, 0x86178b)
};
static_assert(offsetof(CBaseGameStats_Driver, m_flTotalTimeInLevels) == 0x12e4, "m_flTotalTimeInLevels");
static_assert(offsetof(CBaseGameStats_Driver, m_nNumLevels) == 0x12e8, "m_nNumLevels");
static_assert(offsetof(CBaseGameStats_Driver, m_KVHolder) == 0x12f0, "m_KVHolder");
static_assert(offsetof(CBaseGameStats_Driver, m_bShuttingDown) == 0x130e, "m_bShuttingDown");
static_assert(offsetof(CBaseGameStats_Driver, m_bInLevel) == 0x130f, "m_bInLevel");
static_assert(offsetof(CBaseGameStats_Driver, m_flLevelStartTime) == 0x1320, "m_flLevelStartTime");
static_assert(offsetof(CBaseGameStats_Driver, m_LastUserCmd) == 0x1330, "m_LastUserCmd");
static_assert(offsetof(CBaseGameStats_Driver, m_pGamestatsData) == 0x1680, "m_pGamestatsData");
static_assert(sizeof(CBaseGameStats_Driver) == 0x1688, "CBaseGameStats_Driver size");

void CC_ResetGameStats(); // server.dll:0x861f80 (93 B)
