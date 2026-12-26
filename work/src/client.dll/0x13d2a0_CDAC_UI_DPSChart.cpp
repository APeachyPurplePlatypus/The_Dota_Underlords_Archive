// src: RTTI CDAC_UI_DPSChart, client.dll:0x13d2a0, panorama::IUIPanelClient slot 26.
#include "include/dac_event_progression.h"
#include "source2/client_ui_dps_chart.h"
#include "source2/tier1/fmtstr.h"

using namespace panorama;

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*);

bool CDAC_UI_DPSChart::BSetProperty(CPanoramaSymbol name, const char* value) {
    static CPanoramaSymbol playerSlot("playerslot");
    static CPanoramaSymbol chart("chart");

    if (name == playerSlot) {
        AddClass("DashboardProfile");
        SetDialogVariable("playerStateLevel", static_cast<int>(GetPlayerLevel()));
    } else if (name == chart) {
        SetDialogVariableLocString("chart_type", CFmtStr("dac_chart_type_%s", value));
        AddClass(value);
        if (!V_stricmp_fast(value, "dps"))
            m_chartType = DPS;
        else if (!V_stricmp_fast(value, "damagedealt"))
            m_chartType = DamageDealt;
        else if (!V_stricmp_fast(value, "damagetaken"))
            m_chartType = DamageTaken;
        else if (!V_stricmp_fast(value, "healingdone"))
            m_chartType = HealingDone;
        else if (!V_stricmp_fast(value, "kills"))
            m_chartType = Kills;
        else if (!V_stricmp_fast(value, "disabledone"))
            m_chartType = DisableDone;
    }
    return true;
}

bool CDAC_UI_DPSChart::OnShowPlayerBattleStats() {
    static CPanoramaSymbol display("display");
    static CPanoramaSymbol showPlayerBattleStats("ShowPlayerBattleStats");

    GetParentClient()->SwitchClass(display, showPlayerBattleStats);
    GetParentClient()->m_pPanel->ApplyStyles(true);
    return true;
}

bool CDAC_UI_DPSChart::OnShowEnemyBattleStats() {
    static CPanoramaSymbol display("display");
    static CPanoramaSymbol showEnemyBattleStats("ShowEnemyBattleStats");

    GetParentClient()->SwitchClass(display, showEnemyBattleStats);
    GetParentClient()->m_pPanel->ApplyStyles(true);
    return true;
}
