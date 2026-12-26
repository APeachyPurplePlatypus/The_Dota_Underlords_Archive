// A DAC unit starts its ability: DACUnitRuntime::StartCast (0x2c6290).
// src: slots of CDAC_Ability (server_entities.h); protobuf CMsgCombatEvent_StartGesture; CDAC_NPC::m_pUnitData (+0x608)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "include/dac_unit_runtime_cell.h"
#include "include/dac_ability_can_cast.h"
#include "source2/server_dac_combat_gesture.h"
#include "source2/server_entity_handle_lookup.h"

// server.dll:0x2c6290 (702 B)
void DACUnitRuntime::StartCast()
{
    CDAC_Ability* pAbility = static_cast<CDAC_Ability*>(EntityInstanceFromHandle(g_pEntityList, m_pUnit->m_hAbility));
    if (!pAbility || !CanCastNow(pAbility) || !HasValidCastTarget() || !m_pUnit->IsAlive()) {
        SetActivity(k_EDACUnitActivity_None);
        return;
    }
    m_bCastDone = false;
    m_flCastTime = 0.0f;
    if (pAbility->IsItem()) {
        m_flCastPoint = 0.0f;
        m_flCastDuration = 0.0001f;
    } else {
        m_flCastPoint = pAbility->GetEffectiveCastPoint();
        m_flCastDuration = GetEffectiveAnimationLength(pAbility) + 0.01;
        const int nActivity = pAbility->GetAbilityNameToken();
        if (nActivity != -1)
            RecordStartGesture(m_pUnit, nActivity, 0.1f, 0.1f, 1, m_flCastDuration);
    }
    pAbility->OnAbilityPhaseStart();
    ReserveOwnCell();
}
