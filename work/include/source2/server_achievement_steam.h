#pragma once
// Steam side of the server achievements.
// src: public Steamworks SDK isteamgameserverstats.h, isteamuserstats.h, steam_api_internal.h; public Source SDK 2013
//      baseachievement.cpp; imp steam_api64.dll!SteamInternal_ContextInit
#include <stdint.h>

#include "server_base_achievement.h"
#include "steamclientpublic.h"

extern "C" __declspec(dllimport) void* SteamInternal_ContextInit(void* pContextInitData);

// src: str "SteamGameServerStats001", "ISteamGameServerStats::GetStat failed to get progress value ..." (server.dll:0x097310)
class ISteamGameServerStats {
public:
    // The compiler puts overloaded virtual functions into the table in reverse order.
    virtual uint64_t RequestUserStats(CSteamID steamIDUser) = 0;                                     // slot 0
    virtual bool GetUserStat(CSteamID steamIDUser, const char* pchName, int32_t* pData) = 0;         // slot 2
    virtual bool GetUserStat(CSteamID steamIDUser, const char* pchName, float* pData) = 0;           // slot 1
    virtual bool GetUserAchievement(CSteamID steamIDUser, const char* pchName, bool* pbAchieved) = 0; // slot 3
    virtual bool SetUserStat(CSteamID steamIDUser, const char* pchName, int32_t nData) = 0;          // slot 5
    virtual bool SetUserStat(CSteamID steamIDUser, const char* pchName, float fData) = 0;            // slot 4
    virtual bool UpdateUserAvgRateStat(CSteamID steamIDUser, const char* pchName, float flCountThisSession,
                                       double dSessionLength) = 0;                                   // slot 6
    virtual bool SetUserAchievement(CSteamID steamIDUser, const char* pchName) = 0;                  // slot 7
    virtual bool ClearUserAchievement(CSteamID steamIDUser, const char* pchName) = 0;                // slot 8
    virtual uint64_t StoreUserStats(CSteamID steamIDUser) = 0;                                       // slot 9
};

// src: public Steamworks SDK steam_gameserver.h (accessors and order of the members)
class CSteamGameServerAPIContext {
public:
    ISteamGameServerStats* SteamGameServerStats() const { return m_pSteamGameServerStats; }

private:
    void* m_pSteamClient;                           // +0x00
    void* m_pSteamGameServer;                       // +0x08
    void* m_pSteamGameServerUtils;                  // +0x10
    void* m_pSteamGameServerNetworking;             // +0x18
    ISteamGameServerStats* m_pSteamGameServerStats; // +0x20 server.dll:0x1282f80
};
extern CSteamGameServerAPIContext g_SteamGameServerAPIContext; // src: server.dll:0x1282f60

class ISteamUserStats {
public:
    virtual void StatsSlot0() = 0; virtual void StatsSlot1() = 0; virtual void StatsSlot2() = 0;
    virtual void StatsSlot3() = 0;
    virtual bool SetStat(const char* pchName, int32_t nData) = 0; // slot 4 (+0x20) SDK isteamuserstats.h
    virtual void StatsSlot5() = 0;
    virtual bool GetAchievement(const char* pchName, bool* pbAchieved) = 0; // slot 6 (+0x30)
};

extern void* g_SteamUserStatsContext[]; // src: server.dll:0x11380a8 (init function, counter, interface pointer)

inline ISteamUserStats* SteamUserStats() {
    return *static_cast<ISteamUserStats**>(SteamInternal_ContextInit(g_SteamUserStatsContext));
}

// src: public Source SDK 2013 (last test); the Steam query is from the shipped bodies server.dll:0x095ab0 and 0x097310
inline void CBaseAchievement::EvaluateNewAchievement() {
    if (SteamUserStats()) {
        bool bAchieved;
        SteamUserStats()->GetAchievement(GetName(), &bAchieved);
        m_bAchieved = bAchieved;
    }

    if (!IsAchieved() && m_iGoal > 0 && m_iCount >= m_iGoal)
        AwardAchievement(m_nUserSlot);
}

extern const char g_NumBitsInNibble[16]; // src: server.dll:0xef9d78 guess: name

// guess: name; adds up a table of the 16 nibble values
inline int CountBitsSet(uint64_t nBits) {
    int nCount = 0;
    while (nBits > 0) {
        nCount += g_NumBitsInNibble[nBits & 0xf];
        nBits >>= 4;
    }
    return nCount;
}
