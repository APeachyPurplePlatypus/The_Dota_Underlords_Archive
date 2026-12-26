#pragma once
// src: RTTI .?AV?$CCallResult@VCLeaderboardsController@@ULeaderboardFindResult_t@@@@ (vtable client.dll:0xda7000) and
//      ...ULeaderboardScoresDownloaded_t@@@@ (0xda7020) for the class name; public Steamworks SDK steam/isteamuserstats.h.
//      Layout from the static construction in client.dll:0x314810 and the methods 0x314a10, 0x314bb0, 0x3150b0, 0x3148f0.
//      Member and method names are guesses unless noted.
#include "steam_callback.h"
#include "client_steam_api_context.h"
#include "steamclientpublic.h"
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

extern "C" __declspec(dllimport) void* SteamInternal_ContextInit(void* pContextInitData);

// ---- steam/isteamuserstats.h ----
typedef uint64_t SteamLeaderboard_t;
typedef uint64_t SteamLeaderboardEntries_t;

enum ELeaderboardDataRequest {
    k_ELeaderboardDataRequestGlobal = 0,
    k_ELeaderboardDataRequestGlobalAroundUser = 1,
    k_ELeaderboardDataRequestFriends = 2,
};

struct LeaderboardEntry_t {
    CSteamID m_steamIDUser;
    int32_t m_nGlobalRank;
    int32_t m_nScore;
    int32_t m_cDetails;
    uint64_t m_hUGC;
};

struct LeaderboardFindResult_t {
    enum { k_iCallback = 1104 };
    SteamLeaderboard_t m_hSteamLeaderboard;
    uint8_t m_bLeaderboardFound;
};

struct LeaderboardScoresDownloaded_t {
    enum { k_iCallback = 1105 };
    SteamLeaderboard_t m_hSteamLeaderboard;
    SteamLeaderboardEntries_t m_hSteamLeaderboardEntries;
    int m_cEntryCount;
};

class ISteamUserStats {
public:
    // slots 0..21: the statistics and achievements, not called by the functions studied
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0; virtual void v21() = 0;
    virtual uint64_t FindOrCreateLeaderboard(const char* pchLeaderboardName, int eSortMethod, int eDisplayType) = 0; // slot 22
    virtual uint64_t FindLeaderboard(const char* pchLeaderboardName) = 0;                                            // slot 23
    virtual const char* GetLeaderboardName(SteamLeaderboard_t hSteamLeaderboard) = 0;                                // slot 24 (+0xc0)
    virtual int GetLeaderboardEntryCount(SteamLeaderboard_t hSteamLeaderboard) = 0;                                  // slot 25
    virtual int GetLeaderboardSortMethod(SteamLeaderboard_t hSteamLeaderboard) = 0;                                  // slot 26
    virtual int GetLeaderboardDisplayType(SteamLeaderboard_t hSteamLeaderboard) = 0;                                 // slot 27
    virtual uint64_t DownloadLeaderboardEntries(SteamLeaderboard_t hSteamLeaderboard, ELeaderboardDataRequest eRequest,
                                                int nRangeStart, int nRangeEnd) = 0;                                 // slot 28 (+0xe0)
    virtual uint64_t DownloadLeaderboardEntriesForUsers(SteamLeaderboard_t hSteamLeaderboard, CSteamID* prgUsers, int cUsers) = 0; // slot 29
    virtual bool GetDownloadedLeaderboardEntry(SteamLeaderboardEntries_t hSteamLeaderboardEntries, int index,
                                               LeaderboardEntry_t* pLeaderboardEntry, int32_t* pDetails, int cDetailsMax) = 0; // slot 30 (+0xf0)
};

// STEAM_DEFINE_USER_INTERFACE_ACCESSOR; context client.dll:0x1072210, init callback 0x3145e0
inline ISteamUserStats* SteamUserStats() {
    static void* s_CallbackCounterAndContext[3] = { (void*)&SteamAPI_Init_ISteamUserStats, 0, 0 };
    return *static_cast<ISteamUserStats**>(SteamInternal_ContextInit(s_CallbackCounterAndContext));
}

// ---- the controller ----
class CLeaderboardsController {
public:
    ~CLeaderboardsController(); // client.dll:0x3148f0

    void RequestLeaderboard(const char* pszName, bool bCreate);                 // client.dll:0x314db0
    void SetScore(const char* pszName, CSteamID steamID, int nScore);           // client.dll:0x3150b0

private:
    typedef CCallResult<CLeaderboardsController, LeaderboardFindResult_t> FindCallResult_t;
    typedef CCallResult<CLeaderboardsController, LeaderboardScoresDownloaded_t> ScoresCallResult_t;

    struct Entry_t {
        CSteamID m_steamID;            // +0x00
        int m_nGlobalRank;             // +0x08
        int m_nScore;                  // +0x0c
        CUtlVector<int32_t> m_vecDetails; // +0x10
    };
    struct Leaderboard_t {
        CUtlString m_strName;            // +0x00
        SteamLeaderboard_t m_hLeaderboard; // +0x08
        bool m_bDownloaded;              // +0x10
        CUtlVector<Entry_t> m_vecEntries; // +0x18
        ScoresCallResult_t m_CallResult; // +0x30
    };
    static_assert(sizeof(Entry_t) == 0x28, "Entry_t size");
    static_assert(sizeof(Leaderboard_t) == 0x58, "Leaderboard_t size");

    void OnLeaderboardFound(LeaderboardFindResult_t* pResult, bool bIOFailure);        // client.dll:0x314a10
    void OnScoresDownloaded(LeaderboardScoresDownloaded_t* pResult, bool bIOFailure);  // client.dll:0x314bb0

    CUtlVector<FindCallResult_t*> m_vecFindCalls;                // +0x00
    bool m_bGlobal;                                              // +0x18
    bool m_bAroundUser;                                          // +0x19 only read together with m_bGlobal
    CUtlHashMapLarge<const char*, Leaderboard_t*> m_mapLeaderboards; // +0x20
};
CLeaderboardsController& LeaderboardsController(); // client.dll:0x314810
