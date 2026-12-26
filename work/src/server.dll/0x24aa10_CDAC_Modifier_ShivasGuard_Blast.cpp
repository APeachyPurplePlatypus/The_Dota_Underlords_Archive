// src: RTTI CDAC_Modifier_ShivasGuard_Blast, server.dll vtable 0xd9e418 slot 69.
#include "include/dac_shivas_guard_blast.h"

void CDAC_Modifier_ShivasGuard_Blast::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_nBlastSpeed = pKV->GetInt("blast_speed", 0);
    m_nBlastRadius = pKV->GetInt("blast_radius", 0);
    m_nBlastDamage = pKV->GetInt("blast_damage", 0);
    m_nDebuffMoveSpeed = pKV->GetInt("blast_debuff_move_speed", 0);
    m_nDebuffAttackSpeed = pKV->GetInt("blast_debuff_attack_speed", 0);
    m_flDebuffDuration = pKV->GetFloat("blast_debuff_duration", 0.0f);
}
