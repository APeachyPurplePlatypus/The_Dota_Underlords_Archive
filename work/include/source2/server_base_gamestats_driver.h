#pragma once
// src: RTTI (.?AVCBaseGameStats_Driver@@ in server.dll, COL off=0x0);
//      reads entity_common.h & client_dac_input.h (CUserCmd) read-only.
// Standalone Source 2 server CBaseGameStats_Driver header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "entity_common.h"
#include "client_dac_input.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

namespace BaseGameStatsDriverDetail {

class IBaseGameStatsSink {
public:
    virtual void Gs00(); virtual void Gs01(); virtual void Gs02(); virtual void Gs03();
    virtual void Gs04(); virtual void Gs05(); virtual void Gs06(); virtual void Gs07();
    virtual void Gs08(); virtual void Gs09();
    virtual void OnLevelShutdown(); // slot 10 (+0x50)
    virtual void Gs11();
    virtual void ClearStats();      // slot 12 (+0x60)
    virtual void Gs13(); virtual void Gs14(); virtual void Gs15(); virtual void Gs16();
    virtual void Gs17(); virtual void Gs18(); virtual void Gs19(); virtual void Gs20();
    virtual void Gs21(); virtual void Gs22(); virtual void Gs23(); virtual void Gs24();
    virtual void Gs25(); virtual void Gs26(); virtual void Gs27(); virtual void Gs28();
    virtual void Gs29(); virtual void Gs30(); virtual void Gs31(); virtual void Gs32();
    virtual void Gs33(); virtual void Gs34(); virtual void Gs35(); virtual void Gs36();
    virtual void Gs37(); virtual void Gs38(); virtual void Gs39(); virtual void Gs40();
    virtual void InitStats(int32_t nMode); // slot 41 (+0x148)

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
    void LevelShutdownPreEntity(); // server.dll:0x861e50 (27 B)

    BaseGameStatsDriverDetail::CBasicGameStatsRecord m_MapStatRecords[85]; // +0x0018..+0x12b0
    void* m_pMapName;                                         // +0x12b0
    void* m_pStatsPath;                                       // +0x12b8
    float m_flLevelStartTime;                                 // +0x12c0
    float m_flPauseStartTime;                                 // +0x12c4
    int32_t m_nMapLoadCount;                                  // +0x12c8
    int32_t m_nMapShutdownCount;                              // +0x12cc
    bool m_bShuttingDown;                                     // +0x12d0
    bool m_bInLevel;                                          // +0x12d1
    bool m_bPaused;                                           // +0x12d2
    bool m_bFirstLevel;                                       // +0x12d3
    int32_t m_nVersion;                                       // +0x12d4
    uint64_t m_nSessionStartTime;                             // +0x12d8
    uint64_t m_nLastSaveTime;                                 // +0x12e0
    uint64_t m_nAccumulatedTime;                              // +0x12e8
    BaseGameStatsDriverDetail::CGameStatsKVHolder m_KVHolder; // +0x12f0..+0x12f8
    void* m_pActiveSession;                                   // +0x12f8
    void* m_pCustomData;                                      // +0x1300
    int32_t m_nLastCommandTick;                               // +0x1308
    int32_t m_nLastCommandNumber;                             // +0x130c
    float m_flLastInputTime;                                  // +0x1310
    float m_flLastSaveInterval;                               // +0x1314
    uint64_t m_nClientSteamID;                                // +0x1318
    uint64_t m_nServerSteamID;                                // +0x1320
    uint64_t m_nMatchID;                                      // +0x1328
    CUserCmd m_LastUserCmd;                                   // +0x1330..+0x1680 (frozen CUserCmd sizeof 0x350)
    uint64_t m_nPauseState;                                   // +0x1680..+0x1688
};
static_assert(offsetof(CBaseGameStats_Driver, m_KVHolder) == 0x12f0, "m_KVHolder");
static_assert(offsetof(CBaseGameStats_Driver, m_LastUserCmd) == 0x1330, "m_LastUserCmd");
static_assert(sizeof(CBaseGameStats_Driver) == 0x1688, "CBaseGameStats_Driver size");

void CC_ResetGameStats(); // server.dll:0x861f80 (93 B)
