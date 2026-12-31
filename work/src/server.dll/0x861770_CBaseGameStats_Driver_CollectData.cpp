// src: str "appid", "map", "mapname"; RTTI CBaseGameStats_Driver
//      (public Source SDK game/shared/gamestats.cpp CBaseGameStats_Driver::CollectData)
#include <cstddef>
#include <cstdint>
#include "source2/tier1/utlstring.h"
#include "source2/client_input_commands.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);

#define MAX_PATH 260

// src: server_entities.h KeyValues (0x14 B: 0xbdfb60 operator new / 0xbdfa00 ctor / 0xbdfeb0 AddSubKey /
//      0xbe8220 SetString / 0xbe8010 SetInt / 0xbe89b0 deleteThis)
class KeyValues {
public:
    static void* operator new(size_t nSize);
    static void operator delete(void* pMem);
    explicit KeyValues(const char* setName);

    void deleteThis();
    void AddSubKey(KeyValues* pSubkey);
    void SetString(const char* keyName, const char* value);
    void SetInt(const char* keyName, int value);

    uint32_t m_iKeyName;
    int32_t m_iValue;
    int32_t m_iDataType;
    int32_t m_nFlags;
    int32_t m_nNext;
};

// src: SDK gamestats.h CGamestatsData (sizeof 0x10: operator delete(p, 0x10))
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

enum StatSendType_t {
    STATSEND_LEVELSHUTDOWN,
    STATSEND_APPSHUTDOWN,
    STATSEND_NOTENOUGHPLAYERS,
};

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

class IVEngineServer {
public:
    virtual void EngSlot00();
    virtual void EngSlot01();
    virtual void EngSlot02();
    virtual void EngSlot03();
    virtual void EngSlot04();
    virtual void EngSlot05();
    virtual void EngSlot06();
    virtual void EngSlot07();
    virtual void EngSlot08();
    virtual void EngSlot09();
    virtual void EngSlot10();
    virtual void EngSlot11();
    virtual void EngSlot12();
    virtual void EngSlot13();
    virtual void EngSlot14();
    virtual int GetAppID(); // +0x78
    virtual void EngSlot16();
    virtual void EngSlot17();
    virtual void EngSlot18();
    virtual void EngSlot19();
    virtual void EngSlot20();
    virtual void EngSlot21();
    virtual void EngSlot22();
    virtual void EngSlot23();
    virtual void EngSlot24();
    virtual void EngSlot25();
    virtual void EngSlot26();
    virtual void EngSlot27();
    virtual void EngSlot28();
    virtual void EngSlot29();
    virtual void EngSlot30();
    virtual void EngSlot31();
    virtual void EngSlot32();
    virtual void EngSlot33();
    virtual void EngSlot34();
    virtual void EngSlot35();
    virtual void EngSlot36();
    virtual void EngSlot37();
    virtual void EngSlot38();
    virtual void EngSlot39();
    virtual void EngSlot40();
    virtual void EngSlot41();
    virtual void EngSlot42();
    virtual void EngSlot43();
    virtual void EngSlot44();
    virtual void EngSlot45();
    virtual void EngSlot46();
    virtual void EngSlot47();
    virtual void EngSlot48();
    virtual void EngSlot49();
    virtual void EngSlot50();
    virtual void EngSlot51();
    virtual void EngSlot52();
    virtual void EngSlot53();
    virtual void EngSlot54();
    virtual void EngSlot55();
    virtual void EngSlot56();
    virtual void EngSlot57();
    virtual void EngSlot58();
    virtual void EngSlot59();
    virtual void EngSlot60();
    virtual void EngSlot61();
    virtual void EngSlot62();
    virtual void EngSlot63();
    virtual void EngSlot64();
    virtual void EngSlot65();
    virtual void EngSlot66();
    virtual void EngSlot67();
    virtual void EngSlot68();
    virtual void EngSlot69();
    virtual void EngSlot70();
    virtual void EngSlot71();
    virtual void EngSlot72();
    virtual CGamestatsData* GetGamestatsData(); // +0x248
};

extern IVEngineServer* engine;

class CBaseGameStats {
public:
    virtual bool UseOldFormat();                                          // +0x00
    virtual bool AddDataForSend(KeyValues* pKV, StatSendType_t sendType); // +0x08
};

extern CBaseGameStats* gamestats;

// src: server_base_gamestats_driver.h member layout (sizeof 0x1688)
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
    void CollectData(StatSendType_t sendType);

    const char* m_pszGameSystemName;             // +0x0008 (CAutoGameSystem)
    void* m_pState;                              // +0x0010 (CBaseGameSystem)
    BasicGameStatsRecord_t m_MapStatRecords[85]; // +0x0018..+0x12b0
    void* m_pMapName;                            // +0x12b0
    void* m_pStatsPath;                          // +0x12b8
    float m_flLevelStartTime;                    // +0x12c0
    float m_flPauseStartTime;                    // +0x12c4
    int32_t m_nMapLoadCount;                     // +0x12c8
    int32_t m_nMapShutdownCount;                 // +0x12cc
    bool m_bShuttingDown;                        // +0x12d0
    bool m_bInLevel;                             // +0x12d1
    bool m_bPaused;                              // +0x12d2
    bool m_bFirstLevel;                          // +0x12d3
    int32_t m_nVersion;                          // +0x12d4
    uint64_t m_nSessionStartTime;                // +0x12d8
    uint64_t m_nLastSaveTime;                    // +0x12e0
    uint64_t m_nAccumulatedTime;                 // +0x12e8
    CUtlString m_PrevMapName;                    // +0x12f0
    void* m_pActiveSession;                      // +0x12f8
    void* m_pCustomData;                         // +0x1300
    int32_t m_nLastCommandTick;                  // +0x1308
    int32_t m_nLastCommandNumber;                // +0x130c
    float m_flLastInputTime;                     // +0x1310
    float m_flLastSaveInterval;                  // +0x1314
    uint64_t m_nClientSteamID;                   // +0x1318
    uint64_t m_nServerSteamID;                   // +0x1320
    uint64_t m_nMatchID;                         // +0x1328
    CVerifiedUserCmd m_LastUserCmd;              // +0x1330..+0x1680
    CGamestatsData* m_pGamestatsData;            // +0x1680
};
static_assert(offsetof(CBaseGameStats_Driver, m_pGamestatsData) == 0x1680, "m_pGamestatsData");

void CBaseGameStats_Driver::CollectData(StatSendType_t sendType) {
    CGamestatsData* pGamestatsData = nullptr;
    // for server, check with the engine to see if there server stats data available
    pGamestatsData = engine->GetGamestatsData();
    if (pGamestatsData && m_pGamestatsData) {
        // shouldn't have any server data here
        delete m_pGamestatsData;
        m_pGamestatsData = nullptr;
    } else if (!pGamestatsData) {
        pGamestatsData = m_pGamestatsData;
    }
    KeyValues* pKV = pGamestatsData->m_pKVData;

    int iAppID = engine->GetAppID();
    pKV->SetInt("appid", iAppID);

    switch (sendType) {
    case STATSEND_LEVELSHUTDOWN: {
        // make a map node in the KeyValues to use for this level
        char szMap[MAX_PATH + 1] = "";
        _V_strncpy(szMap, gpGlobals->m_pszMapName, sizeof(szMap));
        if (!szMap[0])
            return;
        KeyValues* pKVMap = new KeyValues("map");
        pKV->AddSubKey(pKVMap);
        pKVMap->SetString("mapname", szMap);
        pKV = pKVMap;
    } break;
    case STATSEND_APPSHUTDOWN:
        break;
    default:
        break;
    }

    // add game-specific data
    pGamestatsData->m_bHaveData |= gamestats->AddDataForSend(pKV, sendType);
}
