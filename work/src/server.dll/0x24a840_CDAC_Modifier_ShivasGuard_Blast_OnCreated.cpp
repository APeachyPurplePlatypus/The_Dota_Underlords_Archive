// src: RTTI CDAC_Modifier_ShivasGuard_Blast, server.dll vtable 0xd9e418 slot 68.
// src: str blast_* keys, shivas_guard_active.vpcf.
#include "include/dac_shivas_guard_blast.h"

void CDAC_Modifier_ShivasGuard_Blast::OnCreated(KeyValues* pKV)
{
    m_nBlastSpeed = pKV->GetInt("blast_speed", 0);
    m_nBlastRadius = pKV->GetInt("blast_radius", 0);
    m_nBlastDamage = pKV->GetInt("blast_damage", 0);
    m_nDebuffMoveSpeed = pKV->GetInt("blast_debuff_move_speed", 0);
    m_nDebuffAttackSpeed = pKV->GetInt("blast_debuff_attack_speed", 0);
    m_flDebuffDuration = pKV->GetFloat("blast_debuff_duration", 0.0f);

    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    m_flCurrentRadius = 0.0f;
    m_flLastThinkTime = GetCurrentTime();

    int nParticle = g_pDACParticleManager->CreateParticle(
        "particles/items2_fx/shivas_guard_active.vpcf", 1, GetModifierCaster(this));
    g_pDACParticleManager->SetParticleControl(nParticle, 1,
        Vector(float(m_nBlastRadius), m_flDebuffDuration, float(m_nBlastSpeed)));
    g_pDACParticleManager->ReleaseParticleIndex(nParticle);
}
