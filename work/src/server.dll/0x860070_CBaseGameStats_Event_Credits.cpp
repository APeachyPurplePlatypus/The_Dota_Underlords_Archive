// src: public SDK gamestats.cpp CBaseGameStats::Event_Credits (same body); str "CBaseGameStats::Event_Credits\n",
//      "EVENT_CREDITS with negative elapsed time (rt %f starttime %f)\n"; RTTI vtable server.dll:0xf2b138 slot 24.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gamestats.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

// server.dll:0x860070
void CBaseGameStats::Event_Credits() {
    StatsLog("CBaseGameStats::Event_Credits\n");

    float elapsed = 0.0f;
    if (g_bStatsInLevel)
        elapsed = gpGlobals->m_flRealTime - g_flStatsLevelStartTime;

    if (elapsed < 0.0f) {
        Warning("EVENT_CREDITS with negative elapsed time (rt %f starttime %f)\n", gpGlobals->m_flRealTime, g_flStatsLevelStartTime);
        elapsed = 0.0f;
    }

    // Only set this one time!!!
    if (gamestats->m_BasicStats.m_nSecondsToCompleteGame == 0) {
        if (gamestats->UserPlayedAllTheMaps()) {
            CBaseGameStats* pStats = gamestats;
            pStats->m_BasicStats.m_nSecondsToCompleteGame = elapsed + pStats->m_BasicStats.m_Summary.m_nSeconds;
            pStats->SaveToFileNOW();
        }
    }
}
