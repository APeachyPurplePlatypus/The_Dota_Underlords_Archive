// src: RTTI CBaseGameStats_Driver / CBaseGameStats; imp tier0.dll!V_stricmp_fast
//      (public Source SDK game/shared/gamestats.cpp CBaseGameStats_Driver::PossibleMapChange)
#include <cstddef>
#include <cstdint>
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

// src: server_entities.h CGlobalVarsBase layout (mapname at +0x38)
struct CGlobalVarsBase {
    float m_flRealTime;       // +0x00
    int32_t m_nFrameCount;    // +0x04
    float m_flAbsFrameTime;   // +0x08
    float m_flFrameTime;      // +0x0c
    float m_flCurTime;        // +0x10
    int32_t m_nMaxClients;    // +0x14
    int32_t m_nTickCount;     // +0x18
    float m_flTickInterval;   // +0x1c
    void* m_pReserved20;      // +0x20
    void (*m_pfnInit)(int);   // +0x28
    bool m_bInSimulation;     // +0x30
    bool m_bTimeValid;        // +0x31
    const char* m_pszMapName; // +0x38
};

extern CGlobalVarsBase* gpGlobals;

// src: SDK gamestats.h virtual order; slots used here: 0, 6, 41, 42, 45, 50
class CBaseGameStats {
public:
    virtual bool UseOldFormat(); // +0x00
    virtual bool GsSlot01();
    virtual bool GsSlot02();
    virtual bool GsSlot03();
    virtual void Event_Init();
    virtual void Event_Shutdown();
    virtual void Event_MapChange(const char* szOldMapName, const char* szNewMapName); // +0x30
    virtual void GsSlot07();
    virtual void GsSlot08();
    virtual void GsSlot09();
    virtual void GsSlot10();
    virtual void GsSlot11();
    virtual void GsSlot12();
    virtual void GsSlot13();
    virtual void GsSlot14();
    virtual void GsSlot15();
    virtual void GsSlot16();
    virtual void GsSlot17();
    virtual void GsSlot18();
    virtual void GsSlot19();
    virtual void GsSlot20();
    virtual void GsSlot21();
    virtual void GsSlot22();
    virtual void GsSlot23();
    virtual void GsSlot24();
    virtual void GsSlot25();
    virtual void GsSlot26();
    virtual void GsSlot27();
    virtual void GsSlot28();
    virtual void GsSlot29();
    virtual void GsSlot30();
    virtual void GsSlot31();
    virtual void GsSlot32();
    virtual void GsSlot33();
    virtual void GsSlot34();
    virtual void GsSlot35();
    virtual void GsSlot36();
    virtual void GsSlot37();
    virtual void GsSlot38();
    virtual void GsSlot39();
    virtual void GsSlot40();
    virtual bool SaveToFileNOW(bool bForceSyncWrite = false); // +0x148
    virtual bool UploadStatsFileNOW();                        // +0x150
    virtual void GsSlot43();
    virtual void GsSlot44();
    virtual bool AutoSave_OnMapChange(); // +0x168
    virtual void GsSlot46();
    virtual void GsSlot47();
    virtual void GsSlot48();
    virtual void GsSlot49();
    virtual bool AutoUpload_OnMapChange(); // +0x190
};

extern CBaseGameStats* gamestats;

// src: server_base_gamestats_driver.h member layout (sizeof 0x1688); +0x12f0 is the SDK m_PrevMapName CUtlString
struct BasicGameStatsRecord_t {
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
static_assert(sizeof(BasicGameStatsRecord_t) == 0x38, "BasicGameStatsRecord_t size");

class CBaseGameStats_Driver {
public:
    virtual ~CBaseGameStats_Driver();
    void PossibleMapChange();

    const char* m_pszGameSystemName;                  // +0x0008 (CAutoGameSystem)
    void* m_pState;                                   // +0x0010 (CBaseGameSystem)
    BasicGameStatsRecord_t m_MapStatRecords[85];      // +0x0018..+0x12b0
    void* m_pMapName;                                 // +0x12b0
    void* m_pStatsPath;                               // +0x12b8
    float m_flLevelStartTime;                         // +0x12c0
    float m_flPauseStartTime;                         // +0x12c4
    int32_t m_nMapLoadCount;                          // +0x12c8
    int32_t m_nMapShutdownCount;                      // +0x12cc
    bool m_bShuttingDown;                             // +0x12d0
    bool m_bInLevel;                                  // +0x12d1
    bool m_bPaused;                                   // +0x12d2
    bool m_bFirstLevel;                               // +0x12d3
    int32_t m_nVersion;                               // +0x12d4
    uint64_t m_nSessionStartTime;                     // +0x12d8
    uint64_t m_nLastSaveTime;                         // +0x12e0
    uint64_t m_nAccumulatedTime;                      // +0x12e8
    CUtlString m_PrevMapName;                         // +0x12f0
};
static_assert(offsetof(CBaseGameStats_Driver, m_PrevMapName) == 0x12f0, "m_PrevMapName");

void CBaseGameStats_Driver::PossibleMapChange() {
    // detect and copy map changes
    if (V_stricmp_fast(m_PrevMapName.String(), gpGlobals->m_pszMapName)) {
        CUtlString PrevMapBackup = m_PrevMapName;

        m_PrevMapName = gpGlobals->m_pszMapName;

        gamestats->Event_MapChange(PrevMapBackup.String(), gpGlobals->m_pszMapName);

        if (gamestats->UseOldFormat()) {
            if (gamestats->AutoSave_OnMapChange())
                gamestats->SaveToFileNOW();

            if (gamestats->AutoUpload_OnMapChange())
                gamestats->UploadStatsFileNOW();
        }
    }
}
