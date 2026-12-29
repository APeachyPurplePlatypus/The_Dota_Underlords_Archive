// src: RTTI (.?AVCBaseGameStats_Driver@@ in server.dll, vtable slot 11 = GameDeactivate);
//      str ("EVENT_LEVELSHUTDOWN:  with negative elapsed time (rt %f starttime %f)\n");
//      imp (tier0.dll!Warning);
//      public Source SDK game/shared/gamestats.cpp (CBaseGameStats_Driver::LevelShutdownPostEntity)

#include "source2/server_base_gamestats_driver.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

// server.dll:0x861630 (297 B, 3-chunk chain)
void CBaseGameStats_Driver::GameDeactivate(const EventGameDeactivate_t& msg) {
    (void)msg;
    if (!m_bInLevel) {
        return;
    }

    if (BaseGameStatsDriverDetail::gpGlobals->m_eLoadType == BaseGameStatsDriverDetail::MapLoad_Background) {
        return;
    }

    float flRealTime = BaseGameStatsDriverDetail::gpGlobals->m_flRealTime;
    float flElapsed = flRealTime - m_flLevelStartTime;
    if (flElapsed < 0.0f) {
        Warning("EVENT_LEVELSHUTDOWN:  with negative elapsed time (rt %f starttime %f)\n",
                static_cast<double>(flRealTime), static_cast<double>(m_flLevelStartTime));
        flElapsed = 0.0f;
    }

    BaseGameStatsDriverDetail::IBaseGameStatsSink* pStats = BaseGameStatsDriverDetail::g_pBaseGameStats;
    m_flTotalTimeInLevels += flElapsed;
    ++m_nNumLevels;

    pStats->Event_LevelShutdown(flElapsed);

    if (BaseGameStatsDriverDetail::g_pBaseGameStats->UseOldFormat()) {
        if (BaseGameStatsDriverDetail::g_pBaseGameStats->AutoSave_OnShutdown()) {
            BaseGameStatsDriverDetail::g_pBaseGameStats->InitStats(true);
        }
        if (BaseGameStatsDriverDetail::g_pBaseGameStats->AutoUpload_OnShutdown()) {
            BaseGameStatsDriverDetail::g_pBaseGameStats->UploadStatsFileNOW();
        }
    } else {
        CollectData(BaseGameStatsDriverDetail::STATSEND_LEVELSHUTDOWN);
        if (BaseGameStatsDriverDetail::g_pBaseGameStats->AutoUpload_OnLevelShutdown()) {
            SendData();
        }
    }

    m_bInLevel = false;
}
