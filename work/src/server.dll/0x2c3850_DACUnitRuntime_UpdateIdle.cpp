// A DAC unit that waits for something to do: DACUnitRuntime::UpdateIdle (0x2c3850).
// src: schema enum modifierstate; keys "disable_movement", "disable_attack" of the unit definition; CDAC_NPC::m_pUnitData (+0x608)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "include/dac_unit_runtime_states.h"
#include "source2/server_entity_handle_lookup.h"

// server.dll:0x2c3850 (649 B)
void DACUnitRuntime::UpdateIdle()
{
    if (m_pMotionModifier) {
        if (m_pMotionModifier->UpdateMotion(gpGlobals->m_flTickInterval))
            ReserveOwnCell();
        return;
    }
    if (!g_pDACGameRules->m_bSuppressAttacks)
        ReserveOwnCell();
    if (HasState(m_pUnit, MODIFIER_STATE_STUNNED))
        return;
    if (EntityInstanceFromHandle(g_pEntityList, m_pUnit->m_hAbility)) {
        SetActivity(k_EDACUnitActivity_CastAbility);
        return;
    }
    if (!m_pUnit->GetCurrentEnemy())
        return;

    const DACUnitDef* pDefinition = g_pDACGameRules ? g_pDACGameManager->FindUnitDefinition(m_pUnit->m_nUnitID) : nullptr;
    if (pDefinition->m_bDisableAttack) {
        if (!m_pUnit->m_bIsPlaceableItem)
            FaceUnitTowards(m_pUnit, m_pUnit->GetCurrentEnemy());
        return;
    }
    const bool bInRange = m_pUnit->IsTargetInRange(m_pUnit->GetCurrentEnemy(), -1);
    const bool bBetterCell = CanStepToEffectCell();
    if (CanMove() && (bBetterCell || !bInRange))
        SetActivity(k_EDACUnitActivity_Move);
    else if (bInRange)
        SetActivity(k_EDACUnitActivity_Attack);
}
