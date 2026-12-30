#pragma once
// src: RTTI (.?AVCBaseGameStats@@ in server.dll, vtable 0xe14968);
//      str (`"CBaseGameStats::Event_Init [%dth session]\n"`,
//           `"CBaseGameStats::Event_Commentary [%d]\n"`,
//           `"Incrementing %s by %f at pos (%d, %d, %d)\n"`);
//      schema (work/schemas/server.dll.json via work/include/source2/server_entities.h)
// Standalone Source 2 server CBaseGameStats header (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "tier1/utldict.h"

class CUtlBuffer;
class KeyValues;

// src: public SDK game/shared/gamestats.h StatSendType_t
enum StatSendType_t {
    STATSEND_LEVELSHUTDOWN,
    STATSEND_APPSHUTDOWN,
    STATSEND_NOTENOUGHPLAYERS,
};

struct BasicGameStatsRecord_t {
    int32_t m_nCount;           // +0x00
    int32_t m_nSeconds;         // +0x04
    int32_t m_nCommentary;      // +0x08
    int32_t m_nHDR;             // +0x0c
    int32_t m_nCaptions;        // +0x10
    int32_t m_nSkill[3];        // +0x14..+0x20
    bool m_bSteam;              // +0x20
    bool m_bCyberCafe;          // +0x21
    int32_t m_nDeaths;          // +0x24 (ParseFromBuffer, server.dll:0x862f20, stores an int)

    bool ParseFromBuffer(class CUtlBuffer& LoadBuffer, int iBufferStatsVersion); // server.dll:0x862f20
    void Clear() {
        m_nCount = 0;
        m_nSeconds = 0;
        m_nCommentary = 0;
        m_nHDR = 0;
        m_nCaptions = 0;
        m_bSteam = true;
        m_bCyberCafe = false;
        memset(m_nSkill, 0, sizeof(m_nSkill));
        m_nDeaths = 0;
    }
};
static_assert(sizeof(BasicGameStatsRecord_t) == 0x28, "BasicGameStatsRecord_t size"); // elements of the map tree, server.dll:0x8693d0
static_assert(offsetof(BasicGameStatsRecord_t, m_nCommentary) == 0x08, "BasicGameStatsRecord_t::m_nCommentary");
static_assert(offsetof(BasicGameStatsRecord_t, m_bSteam) == 0x20, "BasicGameStatsRecord_t::m_bSteam");
static_assert(offsetof(BasicGameStatsRecord_t, m_bCyberCafe) == 0x21, "BasicGameStatsRecord_t::m_bCyberCafe");

struct BasicGameStats_t {
    BasicGameStatsRecord_t* FindOrAddRecordForMap(const char* mapname); // src: server.dll:0x863620
    bool ParseFromBuffer(CUtlBuffer& LoadBuffer, int iBufferStatsVersion); // src: server.dll:0x863770
    void Clear() {
        m_nSecondsToCompleteGame = 0;
        m_Summary.Clear();
        m_MapTotals.RemoveAll();
    }

    int32_t m_nSecondsToCompleteGame;                                   // +0x00 (CBaseGameStats+0x08)
    BasicGameStatsRecord_t m_Summary;                                   // +0x04..+0x2c (CBaseGameStats+0x0c..+0x34)
    CUtlDict<BasicGameStatsRecord_t, unsigned short> m_MapTotals;       // +0x30..+0x58 (CBaseGameStats+0x38..+0x60)
};
static_assert(offsetof(BasicGameStats_t, m_Summary) == 0x04, "BasicGameStats_t::m_Summary");
static_assert(offsetof(BasicGameStats_t, m_MapTotals) == 0x30, "BasicGameStats_t::m_MapTotals");
static_assert(sizeof(BasicGameStats_t) == 0x58, "BasicGameStats_t size");

class IGameStatsSteamCheck {
public:
    virtual void GsSlot0(); virtual void GsSlot1(); virtual void GsSlot2(); virtual void GsSlot3();
    virtual void GsSlot4(); virtual void GsSlot5(); virtual void GsSlot6(); virtual void GsSlot7();
    virtual void GsSlot8(); virtual void GsSlot9(); virtual void GsSlot10();
    virtual bool UploadGameStats(const char* mapname, unsigned int blobversion, unsigned int blobsize, const void* pvBlobData); // slot 11 (+0x58): public SDK igamestatsuploader.h
    virtual void GsSlot12(); virtual void GsSlot13();
    virtual bool IsGameStatsLoggingEnabled();                           // slot 14 (+0x70): public SDK igamestatsuploader.h
    virtual void GetPseudoUniqueId(char* buf, size_t bufsize);          // slot 15 (+0x78): public SDK igamestatsuploader.h
    virtual bool IsCyberCafe(); // slot 16 (+0x80)
    virtual bool IsHDREnabled(); // slot 17 (+0x88): called by CBaseGameStats::Event_LevelInit (server.dll:0x85fc80) for SetHDRStatistic; guess: name from the SDK statistic it feeds
};

class IGameStatsVideoInfo {
public:
    virtual void VdSlot0(); virtual void VdSlot1(); virtual void VdSlot2(); virtual void VdSlot3();
    virtual void VdSlot4(); virtual void VdSlot5(); virtual void VdSlot6(); virtual void VdSlot7();
    virtual void VdSlot8(); virtual void VdSlot9(); virtual void VdSlot10();
    virtual int32_t GetDXLevel(); // slot 11 (+0x58)
};

class CBaseGameStats {
public:
    // 53-slot vtable (RTTI .?AVCBaseGameStats@@, server.dll vtable 0xf2b138; no destructor slot). Names: the
    // "CBaseGameStats::Event_*" log strings of the bodies and the public SDK gamestats.h order for the rest of the
    // Event block; slots nobody here calls or overrides stay numbered.
    virtual bool UseOldFormat();                                                  // slot 0  (+0x00), public SDK gamestats.h
    virtual bool AddDataForSend(KeyValues* pKV, StatSendType_t sendType);         // slot 1  (+0x08), public SDK gamestats.h
    virtual bool GsVSlot2();
    virtual bool StatTrackingEnabledForMod();                                     // slot 3  (+0x18), public SDK gamestats.h
    virtual void Event_Init();                             // slot 4  server.dll:0x85fb70 (208 B)
    virtual void Event_Shutdown();                         // slot 5  server.dll:0x85fc40 (45 B)
    virtual void Event_MapChange(const char* szOldMapName, const char* szNewMapName); // slot 6 server.dll:0x85fc70; guess: SDK order between Event_Shutdown and Event_LevelInit
    virtual void Event_LevelInit();                        // slot 7  server.dll:0x85fc80 (508 B chain; parked near miss, work/cal/w238/gs/)
    virtual void Event_LevelShutdown(float flElapsed);     // slot 8  server.dll:0x85fe80 (144 B)
    virtual void Event_SaveGame();                         // slot 9  server.dll:0x85ff10; guess: SDK order
    virtual void Event_LoadGame();                         // slot 10 server.dll:0x85ff40; guess: SDK order
    virtual CBaseGameStats* OnInit(CBaseGameStats* pGameStats, const char* gamedir); // slot 11 (+0x58): public SDK gamestats.h
    virtual void GsVSlot12();
    virtual bool HaveValidData();                           // slot 13 (+0x68): public SDK gamestats.h
    virtual bool ShouldTrackStandardStats();                // slot 14 (+0x70): public SDK gamestats.h
    virtual void GsVSlot15();
    virtual const char* GetStatSaveFileName();              // slot 16 (+0x80): public SDK gamestats.h
    virtual const char* GetStatUploadRegistryKeyName();     // slot 17 (+0x88): public SDK gamestats.h
    virtual bool UserPlayedAllTheMaps();                   // slot 18 (+0x90): SDK name, tested by Event_Credits (server.dll:0x860070)
    virtual void Event_PlayerKilled(CBasePlayer* pPlayer, const CTakeDamageInfo& info); // slot 19 server.dll:0x85ff70 (172 B)
    virtual void Event_PlayerConnected(CBasePlayer* pBasePlayer);    // slot 20 server.dll:0x8606a0 (44 B)
    virtual void Event_PlayerDisconnected(CBasePlayer* pBasePlayer); // slot 21 server.dll:0x8606d0 (44 B)
    virtual void GsVSlot22();
    virtual void Event_PlayerKilledOther(CBasePlayer* pAttacker, CBaseEntity* pVictim, const CTakeDamageInfo& info); // slot 23 server.dll:0x860700 (78 B)
    virtual void Event_Credits();                          // slot 24 server.dll:0x860070 (182 B)
    virtual void Event_Commentary();                       // slot 25 server.dll:0x860020 (78 B)
    virtual void GsVSlot26(); virtual void GsVSlot27(); virtual void GsVSlot28();
    virtual void Event_WeaponFired(CBasePlayer* pShooter, bool bPrimary, const char* pchWeaponName); // slot 29 server.dll:0x860750 (96 B)
    virtual void Event_WeaponHit(CBasePlayer* pShooter, bool bPrimary, const char* pchWeaponName, const CTakeDamageInfo& info); // slot 30 server.dll:0x8607b0 (125 B)
    virtual void GsVSlot31(); virtual void GsVSlot32();
    virtual void Event_PlayerEnteredGodMode(CBasePlayer* pBasePlayer);          // slot 33 server.dll:0x860830 (44 B)
    virtual void Event_PlayerEnteredNoClip(CBasePlayer* pBasePlayer);           // slot 34 server.dll:0x860860 (44 B)
    virtual void Event_DecrementPlayerEnteredNoClip(CBasePlayer* pBasePlayer);  // slot 35 server.dll:0x860890 (44 B)
    virtual void Event_IncrementCountedStatistic(const Vector& vecAbsOrigin, const char* pszStatName, float flIncrementAmount); // slot 36 server.dll:0x8608c0 (58 B)
    virtual void GsVSlot37();
    virtual void LoadCustomDataFromBuffer(CUtlBuffer& LoadBuffer); // slot 38 (+0x130): public SDK gamestats.h
    virtual void LoadingEvent_PlayerIDDifferentThanLoadedStats();  // slot 39 (+0x138): public SDK gamestats.h
    virtual bool LoadFromFile();                              // slot 40 (+0x140): public SDK gamestats.h
    virtual void SaveToFileNOW(bool bForceSyncWrite = false); // slot 41 (+0x148): SDK name, Event_Credits (server.dll:0x860070)
    virtual bool UploadStatsFileNOW();                        // slot 42 (+0x150): SDK name, CBaseGameStats_Driver::Shutdown (server.dll:0x861280)
    virtual bool AutoSave_OnInit();                           // slot 43 (+0x158): public SDK gamestats.h
    virtual bool AutoSave_OnShutdown();                       // slot 44 (+0x160): SDK name, CBaseGameStats_Driver::Shutdown (server.dll:0x861242)
    virtual void GsVSlot45(); virtual void GsVSlot46(); virtual void GsVSlot47();
    virtual bool AutoUpload_OnInit();                         // slot 48 (+0x180): public SDK gamestats.h
    virtual bool AutoUpload_OnShutdown();                     // slot 49 (+0x188): SDK name, CBaseGameStats_Driver::Shutdown (server.dll:0x861268)
    virtual void GsVSlot50(); virtual void GsVSlot51(); virtual void GsVSlot52();

    void StatsLog(const char* fmt, ...);                                                                                // src: server.dll:0x85f9f0
    void SetCaptionsStatistic(bool bClosedCaptionsEnabled);                                                             // SDK gamestats.h inline helpers (bodies with their users)
    void SetHDRStatistic(bool bHDREnabled);
    void SetSkillStatistic(int iSkillSetting);
    void SetSteamStatistic(bool bUsingSteam);
    void SetCyberCafeStatistic(bool bIsCyberCafeUser);
    void SetLogging(bool bState) { m_bLogging = bState ? true : false; }
    void SetLoggingToFile(bool bState) { m_bLoggingToFile = bState ? true : false; }

    BasicGameStats_t m_BasicStats; // +0x08..+0x60
    bool m_bSteam;                 // +0x60
    bool m_bCyberCafe;             // +0x61
    uint16_t m_nAlign62;           // +0x62
    int32_t m_nDXLevel;            // +0x64
    bool m_bLogging : 1;           // +0x68 bit 0 (StatsLog server.dll:0x85f9f0 tests `[this+0x68] & 3`, then each bit; SDK gamestats.h names)
    bool m_bLoggingToFile : 1;     // +0x68 bit 1
};
static_assert(offsetof(CBaseGameStats, m_BasicStats) == 0x08, "CBaseGameStats::m_BasicStats");
static_assert(offsetof(CBaseGameStats, m_bSteam) == 0x60, "CBaseGameStats::m_bSteam");
static_assert(offsetof(CBaseGameStats, m_bCyberCafe) == 0x61, "CBaseGameStats::m_bCyberCafe");
static_assert(offsetof(CBaseGameStats, m_nDXLevel) == 0x64, "CBaseGameStats::m_nDXLevel");

extern CUtlStringOwned g_StatsCurrentMapName;    // src: server.dll:0x1285080
extern int32_t g_iStatsLoadedVersion;            // src: server.dll:0x1285088
extern char g_szStatsLoadedUserID[17];           // src: server.dll:0x128508c
extern bool g_bStatsUploadEnabled;               // src: server.dll:0x128509d (CBGSDriver.m_bEnabled)
extern bool g_bStatsInLevel;                     // src: server.dll:0x128509f
extern float g_flStatsLevelStartTime;            // src: server.dll:0x12850b0 (SDK CBGSDriver.m_flLevelStartTime)
extern bool g_bStatsUseSummary;                  // src: server.dll:0x12850a0
extern int64_t g_tStatsLastUpload;               // src: server.dll:0x12850a8 (SDK CBGSDriver.m_tLastUpload)
extern IGameStatsSteamCheck* g_pStatsSteamCheck; // src: server.dll:0x12545d0
extern CBaseGameStats* gamestats;                // src: server.dll:0x11a4588 (SDK global; Event_LevelInit uses it for the map record)
extern IGameStatsVideoInfo* g_pStatsVideoInfo;   // src: server.dll:0x1254420
extern char g_szStatsPseudoUniqueID[20];         // src: server.dll:0x12b6098
