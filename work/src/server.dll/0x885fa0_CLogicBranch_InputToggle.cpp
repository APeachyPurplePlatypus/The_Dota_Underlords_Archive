// src: RTTI (.?AVCLogicBranch@@); schema CLogicBranch (m_bInValue +0x440, m_Listeners +0x448, m_OnTrue +0x460,
//      m_OnFalse +0x488); str "_OnLogicBranchChanged"; datadesc server.dll:0x88592f ("InputSetValue",
//      "InputSetValueTest", "InputToggle" -> server.dll:0x885fa0, "InputToggleTest", "InputTest");
//      Source SDK logicentities.cpp (CLogicBranch input handlers + UpdateValue at server.dll:0x8860d0).

#include "include/logic_branch.h"

void CLogicBranch::InputSetValue(inputdata_t& inputdata)
{
    UpdateValue(inputdata.value.m_bValue, static_cast<CBaseEntity*>(inputdata.pActivator), LOGIC_BRANCH_NO_FIRE);
}

void CLogicBranch::InputSetValueTest(inputdata_t& inputdata)
{
    UpdateValue(inputdata.value.m_bValue, static_cast<CBaseEntity*>(inputdata.pActivator), LOGIC_BRANCH_FIRE);
}

// server.dll:0x885fa0 (234 B in 5 chunks)
void CLogicBranch::InputToggle(inputdata_t& inputdata)
{
    UpdateValue(!m_bInValue, static_cast<CBaseEntity*>(inputdata.pActivator), LOGIC_BRANCH_NO_FIRE);
}

void CLogicBranch::InputToggleTest(inputdata_t& inputdata)
{
    UpdateValue(!m_bInValue, static_cast<CBaseEntity*>(inputdata.pActivator), LOGIC_BRANCH_FIRE);
}

void CLogicBranch::InputTest(inputdata_t& inputdata)
{
    UpdateValue(m_bInValue, static_cast<CBaseEntity*>(inputdata.pActivator), LOGIC_BRANCH_FIRE);
}

// server.dll:0x8860d0 (339 B in 7 chunks)
void CLogicBranch::UpdateValue(bool bNewValue, CBaseEntity* pActivator, LogicBranchFire_t eFire)
{
    if (m_bInValue != bNewValue)
    {
        m_bInValue = bNewValue;

        for (int i = 0; i < m_Listeners.Count(); i++)
        {
            CBaseEntity* pListener = EntityFromHandle(m_Listeners[i]);
            if (pListener)
            {
                AddEntityIOEvent(g_pGameEntitySystem, pListener, "_OnLogicBranchChanged", this, this, 0.0f, 0);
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
