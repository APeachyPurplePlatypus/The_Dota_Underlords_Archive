// src: RTTI CLogicBranch; schema CLogicBranch (m_bInValue +0x440, m_Listeners +0x448, m_OnTrue +0x460,
//      m_OnFalse +0x488); str "_OnLogicBranchChanged"; datadesc server.dll:0x88592f ("InputSetValue" -> 0x885ea0).
// CLogicBranch value update (out of line at 0x8860d0; the SetValueTest/ToggleTest/Test inputs tail-call it)
// and the SetValue input, which inlines it with the outputs suppressed.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w190_logic_branch.h"

// server.dll:0x8860d0 (339 B in 7 chunks)
void CLogicBranch::FUN_8860d0(bool bNewValue, CBaseEntity* pActivator, LogicBranchFire_t eFire)
{
    if (m_bInValue != bNewValue)
    {
        m_bInValue = bNewValue;

        for (int i = 0; i < m_Listeners.Count(); i++)
        {
            CBaseEntity* pListener = EntityFromHandle(m_Listeners[i]);
            if (pListener)
            {
                FUN_b1dda0(g_pGameEntitySystem, pListener, "_OnLogicBranchChanged", this, this, 0.0f, 0);
            }
        }
    }

    if (eFire == LOGIC_BRANCH_FIRE)
    {
        if (m_bInValue)
        {
            m_OnTrue.FireOutput(pActivator, this);
        }
        else
        {
            m_OnFalse.FireOutput(pActivator, this);
        }
    }
}

// server.dll:0x885ea0 (234 B in 5 chunks)
void CLogicBranch::InputSetValue(inputdata_t& inputdata)
{
    FUN_8860d0(inputdata.value.m_bValue, static_cast<CBaseEntity*>(inputdata.pActivator), LOGIC_BRANCH_NO_FIRE);
}
