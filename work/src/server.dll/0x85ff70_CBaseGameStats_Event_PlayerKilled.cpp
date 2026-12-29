// src: str "CBaseGameStats::Event_PlayerKilled [%s] [%dth death]\n",
//      "  Player died %dth time in level [%s]!!!\n",
//      "  Player died, but not in a level!!!\n";
//      RTTI .?AVCBaseGameStats@@ vtable server.dll:0xf2b138 slot 19;
//      public Source SDK game/shared/gamestats.cpp CBaseGameStats::Event_PlayerKilled.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gamestats.h"

inline const char* MapName() { return g_StatsCurrentMapName.m_pString ? g_StatsCurrentMapName.m_pString : ""; }

void CBaseGameStats::Event_PlayerKilled(CBasePlayer* pPlayer, const CTakeDamageInfo& info) {
    ++m_BasicStats.m_Summary.m_nDeaths;

    if (g_bStatsInLevel) {
        BasicGameStatsRecord_t* map = m_BasicStats.FindOrAddRecordForMap(MapName());
        int nDeaths = map->m_nDeaths + 1;
        map->m_nDeaths = nDeaths;
        StatsLog("  Player died %dth time in level [%s]!!!\n", nDeaths, MapName());
    } else {
        StatsLog("  Player died, but not in a level!!!\n");
    }

    StatsLog("CBaseGameStats::Event_PlayerKilled [%s] [%dth death]\n", pPlayer->GetPlayerName(), m_BasicStats.m_Summary.m_nDeaths);
}
