// src: RTTI CDAC_UI_DPSChart (client.dll ctor 0x13cca0), str events "DACDPSBarSet" (0x13d800) & "DACDPSBarRotate" (0x13db60)
#include "source2/client_ui_dps_chart.h"

using namespace panorama;

// src: str - "DACDPSBarSet" handler on CDAC_UI_DPSChart (client.dll:0x13d800)
bool CDAC_UI_DPSChart_OnDPSBarSet(CDAC_UI_DPSChart* pChart, int nType) {
    static CPanoramaSymbol type("type");
    static CPanoramaSymbol dpsActive("DPSActive");
    static CPanoramaSymbol damageDealtActive("DamageDealtActive");
    static CPanoramaSymbol damageTakenActive("DamageTakenActive");
    static CPanoramaSymbol healingDoneActive("HealingDoneActive");
    static CPanoramaSymbol killsActive("KillsActive");
    static CPanoramaSymbol disableDoneActive("DisableDoneActive");

    switch (nType) {
    case 0:
        pChart->GetParentClient()->SwitchClass(type, damageDealtActive);
        break;
    case 1:
        pChart->GetParentClient()->SwitchClass(type, dpsActive);
        break;
    case 2:
        pChart->GetParentClient()->SwitchClass(type, damageTakenActive);
        break;
    case 3:
        pChart->GetParentClient()->SwitchClass(type, healingDoneActive);
        break;
    case 4:
        pChart->GetParentClient()->SwitchClass(type, killsActive);
        break;
    case 5:
        pChart->GetParentClient()->SwitchClass(type, disableDoneActive);
        break;
    default:
        break;
    }
    return true;
}

// src: str - "DACDPSBarRotate" handler on CDAC_UI_DPSChart (client.dll:0x13db60)
bool CDAC_UI_DPSChart_OnDPSBarRotate(CDAC_UI_DPSChart* pChart) {
    static CPanoramaSymbol type("type");
    static CPanoramaSymbol dpsActive("DPSActive");
    static CPanoramaSymbol damageDealtActive("DamageDealtActive");
    static CPanoramaSymbol damageTakenActive("DamageTakenActive");
    static CPanoramaSymbol healingDoneActive("HealingDoneActive");
    static CPanoramaSymbol killsActive("KillsActive");
    static CPanoramaSymbol disableDoneActive("DisableDoneActive");

    switch (pChart->m_chartType) {
    case CDAC_UI_DPSChart::DamageDealt:
        pChart->GetParentClient()->SwitchClass(type, dpsActive);
        break;
    case CDAC_UI_DPSChart::DPS:
        pChart->GetParentClient()->SwitchClass(type, damageTakenActive);
        break;
    case CDAC_UI_DPSChart::DamageTaken:
        pChart->GetParentClient()->SwitchClass(type, healingDoneActive);
        break;
    case CDAC_UI_DPSChart::HealingDone:
        pChart->GetParentClient()->SwitchClass(type, killsActive);
        break;
    case CDAC_UI_DPSChart::Kills:
        pChart->GetParentClient()->SwitchClass(type, disableDoneActive);
        break;
    case CDAC_UI_DPSChart::DisableDone:
        pChart->GetParentClient()->SwitchClass(type, damageDealtActive);
        break;
    default:
        break;
    }
    return true;
}
