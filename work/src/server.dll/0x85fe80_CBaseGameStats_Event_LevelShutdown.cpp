// src: str "CBaseGameStats::Event_LevelShutdown [%s] %.2f elapsed %d total\n"; RTTI CBaseGameStats
//      (public Source SDK game/shared/gamestats.cpp CBaseGameStats::Event_LevelShutdown)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gamestats.h"

inline const char* MapName() { return g_StatsCurrentMapName.m_pString ? g_StatsCurrentMapName.m_pString : ""; }

void CBaseGameStats::Event_LevelShutdown(float flElapsed) {
    BasicGameStatsRecord_t* map = m_BasicStats.FindOrAddRecordForMap(MapName());
    int nElapsed = (int)flElapsed;
    BasicGameStatsRecord_t& summary = gamestats->m_BasicStats.m_Summary;
    map->m_nSeconds += nElapsed;
    int nTotalSeconds = summary.m_nSeconds + nElapsed;
    summary.m_nSeconds = nTotalSeconds;
    StatsLog("CBaseGameStats::Event_LevelShutdown [%s] %.2f elapsed %d total\n", MapName(), flElapsed,
             nTotalSeconds);
}
