// src: disasm (server.dll:0x1d4680..0x1d4823, 419 B, 5 CHAININFO chunks);
//      RTTI (.?AVCDAC_NPC_Incident@@ at 0xdb8768, .?AVCDAC_NPC_History@@ via 0x1d4830);
//      guess - CDACGameRules::RecordIncident, GetCurrentCombatHistory.

#include <stdint.h>

#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_dac_npc_incident.h"

class CDACGameRulesIncidentRecorder : public CDACGameRules {
public:
    CDAC_NPC_History* GetCurrentCombatHistory();
    void RecordIncident(uint32_t nIncidentType, void* pSourceUnit, void* pTargetUnit, float flMagnitude);
};

void CDACGameRulesIncidentRecorder::RecordIncident(uint32_t nIncidentType,
                                                   void* pSourceUnit,
                                                   void* pTargetUnit,
                                                   float flMagnitude)
{
    CDAC_NPC_History* pHistory = GetCurrentCombatHistory();
    if (!pHistory)
        return;

    CGlobalVarsBase* pGlobals = gpGlobals;
    float flFinishTime = (!pGlobals ? 0.0f : pGlobals->GetCurTime()) - 10000.0f;
    float flStartTime = flFinishTime - gpGlobals->m_flFrameTime;

    CDAC_NPC_Incident incident;
    incident.m_nIncidentType = nIncidentType;
    incident.m_flStartTime = flStartTime;
    incident.m_flFinishTime = flFinishTime;
    incident.m_pSourceUnit = pSourceUnit;
    incident.m_pTargetUnit = pTargetUnit;
    incident.m_flMagnitude = flMagnitude;
    pHistory->m_vecIncidents.AddToTail(incident);
}
