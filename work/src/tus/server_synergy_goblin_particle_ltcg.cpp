// src: RTTI CDAC_Modifier_Synergy_Goblin; particle names "particles/gameplay/synergy/scrappy/..."
// The goblin synergy's caller of CGameParticleManager::SetParticleControlEnt (0x725f60).
#include "server_particle_control_ent_callers4_ltcg.cpp"
#include "source2/server_dac_modifier_synergy_goblin.h"
#include "../server.dll/include/dac_modifier_caster_handle.h"
#include "../server.dll/include/dac_modifier_handles.h"

// server.dll:0x3352b0 (945 B). guess: name. The strong effect shows that the team is outnumbered.
void CDAC_Modifier_Synergy_Goblin::UpdateParticle()
{
    if (m_nParticleIndex.m_Data != -1u) {
        GameParticleManager()->DestroyParticle(m_nParticleIndex, false);
        m_nParticleIndex = ParticleIndex_t();
    }
    if (m_bDisadvantage) {
        m_nParticleIndex = GameParticleManager()->CreateParticle("particles/gameplay/synergy/scrappy/scrappy_buff_lvl2.vpcf", GetEffectAttachType(), GetParentUnit(this), nullptr, GetCasterUnit(this));
        GameParticleManager()->SetParticleControlEnt(m_nParticleIndex, 1, GetCasterUnit(this), 1, nullptr, vec3_invalid);
    } else {
        m_nParticleIndex = GameParticleManager()->CreateParticle("particles/gameplay/synergy/scrappy/scrappy_buff_lvl1.vpcf", GetEffectAttachType(), GetParentUnit(this), nullptr, GetCasterUnit(this));
        GameParticleManager()->SetParticleControlEnt(m_nParticleIndex, 1, GetCasterUnit(this), 1, nullptr, vec3_invalid);
    }
}
