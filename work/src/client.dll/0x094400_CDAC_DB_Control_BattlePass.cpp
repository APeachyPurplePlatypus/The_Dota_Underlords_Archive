// src: RTTI CDAC_DB_Control_BattlePass, client.dll:0x094400, CPanel2D slot 26.
#include "include/p8_daily_challenge_events.h"
#include "source2/client_dac_db_control_battlepass.h"

using namespace panorama;

bool CDAC_DB_Control_BattlePass::BSetProperty(CPanoramaSymbol symName, const char* value) {
    static const CPanoramaSymbol s_updateInGame("updateingame");
    static const CPanoramaSymbol s_manuallyUpdated("manuallyupdated");

    if (symName == s_updateInGame) {
        bool enabled = false;
        if (!FUN_b3bdc0(value, &enabled))
            return false;
        if (enabled)
            RegisterDailyChallengeUpdates(m_pQuestItemContainer);
        return true;
    }
    if (symName == s_manuallyUpdated) {
        m_bManuallyUpdated = true;
        return true;
    }
    return CPanel2D::BSetProperty(symName, value);
}
