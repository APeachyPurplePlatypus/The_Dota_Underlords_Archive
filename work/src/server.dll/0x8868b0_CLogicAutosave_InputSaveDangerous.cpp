// src: CLogicAutosave data description (server.dll:0x886540), str "InputSaveDangerous".
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/engine_server_gc.h"
#include "source2/server_curtime.h"
#include "source2/server_engine_dac_concommands.h"
#include "source2/server_gameinterface.h"
#include "source2/server_local_player.h"
#include "source2/server_logic_autosave.h"
#include "source2/variant.h"

static float GetSaveDelaySeconds(const CVariant& value) {
    return (value.m_type == FIELD_FLOAT64) ? static_cast<float>(value.m_dValue) : value.m_flValue;
}

// server.dll:0x8868b0 (514 B)
void CLogicAutosave::InputSaveDangerous(inputdata_t& inputdata) {
    constexpr int localPlayerIndex = 1;
    CBasePlayer* pPlayer = gpGlobals ? WorldPlayerByIndex(localPlayerIndex) : nullptr;

    const bool canCommitPreviousSave =
        g_pServerGameDLL->m_flAutoSaveDangerousTime != 0.0f &&
        CurTime() <= g_pServerGameDLL->m_flAutoSaveDangerousTime &&
        (pPlayer->m_flDeathTime == 0.0f || pPlayer->m_flDeathTime > CurTime());
    if (canCommitPreviousSave) {
        g_pEngineServerGC->ServerCommand("autosavedangerousissafe\n");
    }

    if (m_bForceNewLevelUnit) {
        static_cast<ServerEngineCmdDetail::IEntity2SaveRestore*>(
            ServerEngineCmdDetail::g_pSaveEntitySystem->m_pListenerAux)->ClearSaveDir();
    }

    if (pPlayer->m_iHealth < m_minHitPoints)
        return;

    g_pEngineServerGC->ServerCommand("autosavedangerous\n");
    const float flNow = CurTime();
    const float flSaveTime = GetSaveDelaySeconds(inputdata.value) + flNow;
    CSource2Server* pServer = g_pServerGameDLL;
    pServer->m_flAutoSaveDangerousTime = flSaveTime;
    pServer->m_flAutoSaveDangerousMinHealthToCommit = static_cast<float>(m_minHitPointsToCommit);
}
