// src: RTTI CDAC_Modifier_Eul_Debuff (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "support_aspd_slow", "support_duration"; schema CBaseEntity::m_pGameSceneNode, CGameSceneNode::m_vecAbsOrigin.
// The cyclone debuff remembers where its parent unit stood when it was created.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "include/w192_dac_kv_modifier.h"
#include "source2/server_modifier_eul.h"

// server.dll:0x25ea70 (219 B)
void CDAC_Modifier_Eul_Debuff::OnCreated(KeyValues* pKV)
{
    m_nSupportAspdSlow = pKV->GetInt("support_aspd_slow", 0);
    m_flSupportDuration = pKV->GetFloat("support_duration", 0.0f);
    m_flElapsed = 0.0f;
    m_flScale = 0.0f;
    VectorCopy(GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin(), m_vStartOrigin);
}
