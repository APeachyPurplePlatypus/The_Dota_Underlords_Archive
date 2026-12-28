// src: schema CDAC_NPC::m_nUnitState64 (+0x450); schema enum modifierstate MODIFIER_STATE_NO_PATHFINDING_CELL_RESERVATION;
//      schema enum modifierfunction MODIFIER_EVENT_ON_STATE_CHANGED
#include "include/dac_modifier_events.h"
#include "source2/dac_pathfinder.h"
#include "source2/entity_handle_parts.h"

void DispatchModifierEvent(modifierfunction eEvent, const CModifierParams& params); // src: server.dll:0x2a5700 guess: name
void AddModifierState(CDAC_NPC* pUnit, uint32_t eState);                             // src: server.dll:0x2b1fd0 guess: name
int64_t CalculateUnitStates(CDAC_ModifierManager* pManager, bool bUnknown1, bool bUnknown2); // src: server.dll:0x2a7a60 guess: name

static const float k_flReserveWithoutTimeLimit = -1.0f; // src: guess - the default of the last parameter of 0x2b0df0

// server.dll:0x2b1d90 (575 B): brings the state bits of the unit in line with its modifiers. guess: name
void UpdateUnitStates(CDAC_NPC* pUnit, bool bUnknown)
{
    int64_t nNewStates = CalculateUnitStates(pUnit->m_pModifierManager, bUnknown, bUnknown);
    if (nNewStates == pUnit->m_nUnitState64)
        return;

    int64_t nStateBit = 1;
    int64_t nChangedStates = nNewStates ^ pUnit->m_nUnitState64;
    for (int i = 0; i < MODIFIER_STATE_LAST; ++i, nStateBit <<= 1) {
        if (!(nStateBit & nChangedStates))
            continue;
        if (nNewStates & nStateBit) {
            AddModifierState(pUnit, i);
            continue;
        }

        int64_t nOldStates = pUnit->m_nUnitState64;
        pUnit->m_nUnitState64 &= ~(1LL << i);
        if (nOldStates == pUnit->m_nUnitState64)
            continue;

        CModifierParams params;
        SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(params.hunit), pUnit);
        DispatchModifierEvent(MODIFIER_EVENT_ON_STATE_CHANGED, params);

        if (i == MODIFIER_STATE_NO_PATHFINDING_CELL_RESERVATION)
            ReserveCellForUnit(pUnit, pUnit->m_pGameSceneNode->GetAbsOrigin(), k_flReserveWithoutTimeLimit);
    }
}
