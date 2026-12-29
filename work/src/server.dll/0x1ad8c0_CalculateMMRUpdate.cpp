// src: server.dll:0x1ad8c0 (1,193 B, 3 chained chunks); file
//      "C:\buildworker\dac_rel_win64\build\src\game\shared\dac\dac_gamerules.cpp" lines 2663, 2684, 2710, 2717,
//      str "CalculateMMRUpdate", "lords_k > 0",
//      "Unexpected number of players/teams for rank update (%d)",
//      "Adjusted nEffectiveMatchSize %d -> %d!\n",
//      "MMR changes don't make sense %d,%d,%d,%d -> %d,%d,%d,%d",
//      "Player/team has been eliminated in place %u, but MMR changes did not converge? %d,%d,%d,%d -> %d,%d,%d,%d".
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/engine_server_gc.h"
#include "source2/tier0/dbg.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log
extern IEngineServerGC* g_pEngineServer; // src: server.dll:0x1254578 (copied from g_pEngineServer 0x12545b0 in CSource2Server::Connect 0x84a154)
extern int g_nDACGameRulesLogChannel;    // src: server.dll:0x12701ec ("DACGameRules")

// guess: struct name and unasserted field names; layout verified against every field accessed in server.dll:0x1ad8c0 (sizeof 0x48).
//        Asserted field names from AssertSiteInfo_t at 0xccd200 / 0xccd238: m_nFinalPlace, m_nMMRChangeOverallMin,
//        m_nMMRChangeCurrentMin, m_nMMRChangeCurrentMax, m_nMMRChangeOverallMax.
struct DACMMRUpdateEntry_t
{
    int32_t m_nFinalPlace;            // +0x00 src: assert 0xccd238 (`!a.m_nFinalPlace`)
    int32_t m_nTieBreaker;            // +0x04 guess: name (compared when m_nFinalPlace is equal)
    int32_t m_nPartyID;               // +0x08 guess: name (non-zero matching value skips opponent)
    int32_t m_nLordsExpectedScore;    // +0x0c guess: name (>= 0 uses Lord formula; < 0 uses placement table)
    bool m_bIsBot;                    // +0x10 guess: name (skipped by Lord players when non-zero)
    float m_flMMRMultiplier;          // +0x14 guess: name (scales placement table delta)
    uint64_t m_unAccountMask;         // +0x18 guess: name (bitmask of accounts in this player/team)
    int32_t m_nMMRChangeOverallMin;   // +0x20 src: assert 0xccd200 / 0xccd238
    int32_t m_nMMRChangeOverallMax;   // +0x24 src: assert 0xccd200 / 0xccd238
    int32_t m_nMMRChangeCurrentMin;   // +0x28 src: assert 0xccd200
    int32_t m_nMMRChangeCurrentMax;   // +0x2c src: assert 0xccd200
    int32_t m_nDefinitelyBeat;        // +0x30 guess: name
    int32_t m_nDefinitelyLostTo;      // +0x34 guess: name
    int32_t m_nCurrentlyAhead;        // +0x38 guess: name
    int32_t m_nCurrentlyBehind;       // +0x3c guess: name
    int32_t m_nCurrentlyTied;         // +0x40 guess: name
    int32_t m_nValidOpponents;        // +0x44 guess: name
};
static_assert(offsetof(DACMMRUpdateEntry_t, m_flMMRMultiplier) == 0x14, "DACMMRUpdateEntry_t::m_flMMRMultiplier");
static_assert(offsetof(DACMMRUpdateEntry_t, m_nMMRChangeOverallMin) == 0x20, "DACMMRUpdateEntry_t::m_nMMRChangeOverallMin");
static_assert(sizeof(DACMMRUpdateEntry_t) == 0x48, "DACMMRUpdateEntry_t size");

static const int k_nBaseRankDeltaTable[8][8] = { // src: server.dll:0xccec60
    {   0,   0,   0,   0,   0,   0,   0,    0 },
    {  15, -15,   0,   0,   0,   0,   0,    0 },
    {  33,   0, -33,   0,   0,   0,   0,    0 },
    {  50,  15, -15, -50,   0,   0,   0,    0 },
    {  63,  33,   0, -33, -63,   0,   0,    0 },
    {  75,  50,  15, -15, -50, -75,   0,    0 },
    {  88,  63,  33,   0, -33, -63, -88,    0 },
    { 100,  75,  50,  15, -15, -50, -75, -100 },
};

void CalculateMMRUpdate(CUtlVector<DACMMRUpdateEntry_t>& vecPlayers, int lords_k)
{
    for (DACMMRUpdateEntry_t& a : vecPlayers)
    {
        uint64_t unSeenMask = a.m_unAccountMask;
        a.m_nDefinitelyBeat = 0;
        a.m_nDefinitelyLostTo = 0;
        a.m_nCurrentlyAhead = 0;
        a.m_nCurrentlyBehind = 0;
        a.m_nCurrentlyTied = 0;
        a.m_nValidOpponents = 0;

        for (const DACMMRUpdateEntry_t& b : vecPlayers)
        {
            if (b.m_unAccountMask & unSeenMask)
                continue;
            if (a.m_nPartyID != 0 && a.m_nPartyID == b.m_nPartyID)
                continue;
            if (a.m_nLordsExpectedScore >= 0 && b.m_bIsBot)
                continue;

            ++a.m_nValidOpponents;
            unSeenMask |= b.m_unAccountMask;

            if (a.m_nFinalPlace < b.m_nFinalPlace)
                ++a.m_nDefinitelyBeat;
            else if (a.m_nFinalPlace > b.m_nFinalPlace)
                ++a.m_nDefinitelyLostTo;
            else if (a.m_nTieBreaker > b.m_nTieBreaker)
                ++a.m_nCurrentlyAhead;
            else if (a.m_nTieBreaker < b.m_nTieBreaker)
                ++a.m_nCurrentlyBehind;
            else
                ++a.m_nCurrentlyTied;
        }

        int nCurrMinBeat = a.m_nDefinitelyBeat + a.m_nCurrentlyAhead;
        int nCurrMaxBeat = nCurrMinBeat + a.m_nCurrentlyTied;
        int nMaxBeat = nCurrMaxBeat + a.m_nCurrentlyBehind;

        if (a.m_nLordsExpectedScore >= 0)
        {
            AssertAt(lords_k > 0,
                     "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_gamerules.cpp", 2663);
            a.m_nMMRChangeOverallMin = lords_k * a.m_nDefinitelyBeat - a.m_nLordsExpectedScore;
            a.m_nMMRChangeOverallMax = nMaxBeat * lords_k - a.m_nLordsExpectedScore;
            a.m_nMMRChangeCurrentMin = nCurrMinBeat * lords_k - a.m_nLordsExpectedScore;
            a.m_nMMRChangeCurrentMax = nCurrMaxBeat * lords_k - a.m_nLordsExpectedScore;
        }
        else
        {
            int nEffectiveMatchSize = a.m_nValidOpponents + 1;
            if (vecPlayers.Count() < 8)
            {
                if (g_pEngineServer->GetSteamUniverse() == k_EUniversePublic && g_pEngineServerGC->GetAppID() == 1046930u)
                {
                    static AssertSiteState_t s_AssertState;
                    static const AssertSiteInfo_t s_AssertInfo = {
                        &s_AssertState, nullptr,
                        "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_gamerules.cpp",
                        __FUNCTION__, "false", "2684", 0x14
                    };
                    if (AssertMsg_ConditionFailed(&s_AssertInfo, "Unexpected number of players/teams for rank update (%d)", vecPlayers.Count()))
                        __debugbreak();
                }
                else
                {
                    int nAdjusted = nEffectiveMatchSize - vecPlayers.Count() + 8;
                    if (nAdjusted < 4)
                        nAdjusted = 4;
                    // Shipped severity is 2 (Source 2 LS_WARNING; utlmemory.h names value 2 LS_ASSERT).
                    if (LoggingSystem_IsChannelEnabled(g_nDACGameRulesLogChannel, LS_ASSERT))
                        LoggingSystem_Log(g_nDACGameRulesLogChannel, LS_ASSERT, "Adjusted nEffectiveMatchSize %d -> %d!\n", nEffectiveMatchSize, nAdjusted);
                    nEffectiveMatchSize = nAdjusted;
                }
            }

            int nPlaceOverallMin = nEffectiveMatchSize - a.m_nDefinitelyBeat;
            int nDeltaOverallMin = (nPlaceOverallMin >= 1 && nPlaceOverallMin <= nEffectiveMatchSize && nEffectiveMatchSize >= 2 && nEffectiveMatchSize <= 8)
                ? k_nBaseRankDeltaTable[nEffectiveMatchSize - 1][nPlaceOverallMin - 1] : 0;
            a.m_nMMRChangeOverallMin = static_cast<int>(floorf(static_cast<float>(nDeltaOverallMin) * a.m_flMMRMultiplier + 0.5f));

            int nPlaceOverallMax = nEffectiveMatchSize - nMaxBeat;
            int nDeltaOverallMax = (nPlaceOverallMax >= 1 && nPlaceOverallMax <= nEffectiveMatchSize && nEffectiveMatchSize >= 2 && nEffectiveMatchSize <= 8)
                ? k_nBaseRankDeltaTable[nEffectiveMatchSize - 1][nPlaceOverallMax - 1] : 0;
            a.m_nMMRChangeOverallMax = static_cast<int>(floorf(static_cast<float>(nDeltaOverallMax) * a.m_flMMRMultiplier + 0.5f));

            int nPlaceCurrentMin = nEffectiveMatchSize - nCurrMinBeat;
            int nDeltaCurrentMin = (nPlaceCurrentMin >= 1 && nPlaceCurrentMin <= nEffectiveMatchSize && nEffectiveMatchSize >= 2 && nEffectiveMatchSize <= 8)
                ? k_nBaseRankDeltaTable[nEffectiveMatchSize - 1][nPlaceCurrentMin - 1] : 0;
            a.m_nMMRChangeCurrentMin = static_cast<int>(floorf(static_cast<float>(nDeltaCurrentMin) * a.m_flMMRMultiplier + 0.5f));

            int nPlaceCurrentMax = nEffectiveMatchSize - nCurrMaxBeat;
            int nDeltaCurrentMax = (nPlaceCurrentMax >= 1 && nPlaceCurrentMax <= nEffectiveMatchSize && nEffectiveMatchSize >= 2 && nEffectiveMatchSize <= 8)
                ? k_nBaseRankDeltaTable[nEffectiveMatchSize - 1][nPlaceCurrentMax - 1] : 0;
            a.m_nMMRChangeCurrentMax = static_cast<int>(floorf(static_cast<float>(nDeltaCurrentMax) * a.m_flMMRMultiplier + 0.5f));
        }

        if (!(a.m_nMMRChangeOverallMin <= a.m_nMMRChangeCurrentMin && a.m_nMMRChangeCurrentMin <= a.m_nMMRChangeCurrentMax && a.m_nMMRChangeCurrentMax <= a.m_nMMRChangeOverallMax))
        {
            static AssertSiteState_t s_AssertState;
            static const AssertSiteInfo_t s_AssertInfo = {
                &s_AssertState, nullptr,
                "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_gamerules.cpp",
                __FUNCTION__,
                "a.m_nMMRChangeOverallMin <= a.m_nMMRChangeCurrentMin && a.m_nMMRChangeCurrentMin <= a.m_nMMRChangeCurrentMax && a.m_nMMRChangeCurrentMax <= a.m_nMMRChangeOverallMax",
                "2710", 0x14
            };
            if (AssertMsg_ConditionFailed(&s_AssertInfo, "MMR changes don't make sense %d,%d,%d,%d -> %d,%d,%d,%d",
                                          a.m_nDefinitelyBeat, nCurrMinBeat, nCurrMaxBeat, nMaxBeat,
                                          a.m_nMMRChangeOverallMin, a.m_nMMRChangeCurrentMin, a.m_nMMRChangeCurrentMax, a.m_nMMRChangeOverallMax))
                __debugbreak();
        }

        if (!(!a.m_nFinalPlace || a.m_nMMRChangeOverallMin == a.m_nMMRChangeOverallMax))
        {
            static AssertSiteState_t s_AssertState;
            static const AssertSiteInfo_t s_AssertInfo = {
                &s_AssertState, nullptr,
                "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_gamerules.cpp",
                __FUNCTION__,
                "!a.m_nFinalPlace || a.m_nMMRChangeOverallMin == a.m_nMMRChangeOverallMax",
                "2717", 0x14
            };
            if (AssertMsg_ConditionFailed(&s_AssertInfo, "Player/team has been eliminated in place %u, but MMR changes did not converge? %d,%d,%d,%d -> %d,%d,%d,%d",
                                          a.m_nFinalPlace, a.m_nDefinitelyBeat, nCurrMinBeat, nCurrMaxBeat, nMaxBeat,
                                          a.m_nMMRChangeOverallMin, a.m_nMMRChangeCurrentMin, a.m_nMMRChangeCurrentMax, a.m_nMMRChangeOverallMax))
                __debugbreak();
        }
    }
}
