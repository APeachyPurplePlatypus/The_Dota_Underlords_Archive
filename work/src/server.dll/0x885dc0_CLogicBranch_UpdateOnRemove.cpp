// src: RTTI CLogicBranch (server.dll:0x885dc0, 210 B in 3 chunks); str "_OnLogicBranchRemoved".
// CLogicBranch::UpdateOnRemove: tells the entity system to send _OnLogicBranchRemoved for every listener
// that still exists, then runs the base entity UpdateOnRemove.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w185_logic_branch.h"

void CLogicBranch::UpdateOnRemove()
{
    for (int i = 0; i < m_Listeners.Count(); i++)
    {
        CBaseEntity* pEntity = EntityFromHandle(m_Listeners[i]);
        if (pEntity)
        {
            FUN_b1dda0(g_pGameEntitySystem, this, "_OnLogicBranchRemoved", this, this, 0.0f, 0);
        }
    }

    BaseEntity_UpdateOnRemove(this);
}
