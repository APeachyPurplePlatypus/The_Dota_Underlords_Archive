// A DAC unit on its way over the board: DACUnitRuntime::HeadForCurrentCell (0x2c3ae0), MoveToCurrentEnemy (0x2c42e0).
// src: schema CountdownTimer, enum modifierstate; RTTI CDAC_Pathfinder (global 0x12751d0); CDAC_NPC::m_pUnitData (+0x608)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "include/dac_unit_runtime_states.h"

// server.dll:0x2c3ae0 (438 B)
void DACUnitRuntime::HeadForCurrentCell()
{
    if (CDAC_PathfindingCell* pCell = m_Path.GetCurrentCell()) {
        m_vecGoal = BoardPositionToWorld(pCell->m_Position);
        ReserveCell(m_pUnit, pCell);
    }
    if (HasState(m_pUnit, MODIFIER_STATE_NO_UNIT_COLLISION) && m_Path.GetLastCell())
        ReserveCell(m_pUnit, m_Path.GetLastCell());
}

// server.dll:0x2c42e0 (476 B)
void DACUnitRuntime::MoveToCurrentEnemy()
{
    if (m_pUnit->IsSpecialAttackActive() || !CanMove()) {
        SetActivity(k_EDACUnitActivity_None);
        return;
    }
    UpdateMotionModifier(!m_bActive);
    if (!m_pUnit->GetCurrentEnemy()) {
        SetActivity(k_EDACUnitActivity_None);
        return;
    }
    m_eActivity = k_EDACUnitActivity_Move;
    if (MovesFreely(m_pUnit)) {
        m_vecGoal = UnitOrigin(m_pUnit->GetCurrentEnemy());
        return;
    }
    if (!m_pUnit->GetCurrentEnemy()) {
        SetActivity(k_EDACUnitActivity_None);
        return;
    }
    m_Path.Clear();
    if (!MovesFreely(m_pUnit)) {
        switch (g_DACPathfinder.FindPath(&m_Path, m_pUnit, m_pUnit->GetCurrentEnemy(), true, true)) {
        case k_EDACPathResult_Found:
            break;
        case k_EDACPathResult_NoMoveNeeded:
            SetActivity(m_pUnit->IsTargetInRange(m_pUnit->GetCurrentEnemy(), -1) ? k_EDACUnitActivity_Attack : k_EDACUnitActivity_None);
            return;
        default:
            SetActivity(k_EDACUnitActivity_None);
            return;
        }
    }
    HeadForCurrentCell();
}
