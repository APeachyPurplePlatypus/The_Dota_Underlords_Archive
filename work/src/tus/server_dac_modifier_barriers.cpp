// src: RTTI of the modifier classes, vtable slot 69 (OnRefresh) of server.dll, the strings in each function.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/server_dac_modifier_barriers.h"
#include "source2/tier1/keyvalues.h"

// server.dll:0x24dcd0 (48 B)
void CDAC_Modifier_Pipe_BarrierOLD::OnRefresh(KeyValues* pKV)
{
    m_nBarrierRemaining = m_nBarrierAmount = pKV->GetInt("barrier_block", 0);
}

// server.dll:0x27d650 (48 B)
void CDAC_Modifier_OctarineEssence_Shield::OnRefresh(KeyValues* pKV)
{
    m_nBarrierRemaining = m_nBarrierAmount = pKV->GetInt("barrier_amount", 0);
}

// server.dll:0x282f10 (111 B)
void CDAC_Modifier_Pipe_Barrier::OnRefresh(KeyValues* pKV)
{
    m_nBarrierRemaining = pKV->GetInt("barrier_amount", 0);
    m_nOffensiveAoeDamage = pKV->GetInt("offensive_aoe_damage", 0);
    m_nOffensiveAoeRadius = pKV->GetInt("offensive_aoe_radius", 0);
    m_nBarrierAmount = m_nBarrierRemaining;
}
