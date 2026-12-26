// src: RTTI (.?AVCBaseGameStats@@ in server.dll, vtable 0xe14968);
//      str (`"CBaseGameStats::Event_Init [%dth session]\n"`,
//           `"CBaseGameStats::Event_Commentary [%d]\n"`,
//           `"Incrementing %s by %f at pos (%d, %d, %d)\n"`);
//      schema (work/schemas/server.dll.json via work/include/source2/server_gamestats.h)
// Reconstructed Source 2 server CBaseGameStats methods (3 RVAs / 344 B):
//   Event_Init (0x85fb70, 208 B), Event_Commentary (0x860020, 78 B),
//   Event_IncrementCountedStatistic (0x8608c0, 58 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gamestats.h"

// server.dll:0x85fb70 (208 B)
void CBaseGameStats::Event_Init() {
    if (g_bStatsUseSummary) {
        m_BasicStats.m_Summary.m_bSteam = false;
    }
    if (g_bStatsInLevel) {
        BasicGameStatsRecord_t* pMap = m_BasicStats.FindOrAddRecordForMap(
            g_StatsCurrentMapName.m_pString ? g_StatsCurrentMapName.m_pString : "");
        pMap->m_bSteam = false;
    }
    IGameStatsSteamCheck* pSteam = g_pStatsSteamCheck;
    m_bSteam = false;

    bool bCyberCafe = pSteam->IsCyberCafe();
    if (g_bStatsUseSummary) {
        m_BasicStats.m_Summary.m_bCyberCafe = bCyberCafe;
    }
    if (g_bStatsInLevel) {
        BasicGameStatsRecord_t* pMap = m_BasicStats.FindOrAddRecordForMap(
            g_StatsCurrentMapName.m_pString ? g_StatsCurrentMapName.m_pString : "");
        pMap->m_bCyberCafe = bCyberCafe;
    }
    IGameStatsVideoInfo* pVideo = g_pStatsVideoInfo;
    m_bCyberCafe = bCyberCafe;

    m_nDXLevel = pVideo->GetDXLevel();
    ++m_BasicStats.m_Summary.m_nCount;
    StatsLog("CBaseGameStats::Event_Init [%dth session]\n", m_BasicStats.m_Summary.m_nCount);
}

// server.dll:0x860020 (78 B)
void CBaseGameStats::Event_Commentary() {
    if (g_bStatsInLevel) {
        BasicGameStatsRecord_t* pMap = m_BasicStats.FindOrAddRecordForMap(
            g_StatsCurrentMapName.m_pString ? g_StatsCurrentMapName.m_pString : "");
        ++pMap->m_nCommentary;
    }
    ++m_BasicStats.m_Summary.m_nCommentary;
    StatsLog("CBaseGameStats::Event_Commentary [%d]\n", m_BasicStats.m_Summary.m_nCommentary);
}

// server.dll:0x8608c0 (58 B)
void CBaseGameStats::Event_IncrementCountedStatistic(
    const Vector& vecAbsOrigin,
    const char* pszStatName,
    float flIncrementAmount) {
    StatsLog(
        "Incrementing %s by %f at pos (%d, %d, %d)\n",
        pszStatName,
        static_cast<double>(flIncrementAmount),
        static_cast<int32_t>(vecAbsOrigin.x),
        static_cast<int32_t>(vecAbsOrigin.y),
        static_cast<int32_t>(vecAbsOrigin.z));
}
