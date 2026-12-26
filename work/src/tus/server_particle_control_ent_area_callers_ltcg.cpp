// src: RTTI CDAC_Modifier_* named below; particle names, str "attach_hitloc"
// Thinkers that damage every unit found by FindUnitsInCellRange and show an effect on it by SetParticleControlEnt (0x725f60).
// The shipped code keeps r10 over the calls of the caster getter 0x0f2940, so its body stands here too.
#include "server_modifier_death_area_ltcg.cpp"
#include "server_particle_control_ent_body_ltcg.cpp"

// guess: member names; the keys are read in OnCreated
class CDAC_Modifier_Disruptor_StaticStormThinker : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    int32_t m_nPulseIndex;  // +0x840
    int32_t m_nRadius;      // +0x844
    int32_t m_nTotalDamage; // +0x848
    int32_t m_nPulses;      // +0x84c
    float m_flDuration;     // +0x850 not read here
    Vector m_vOrigin;       // +0x854
};
static_assert(offsetof(CDAC_Modifier_Disruptor_StaticStormThinker, m_vOrigin) == 0x854, "m_vOrigin");

// server.dll:0x125460 (873 B, slot 67). The damage grows with each pulse and adds up to the total.
void CDAC_Modifier_Disruptor_StaticStormThinker::OnIntervalThink()
{
    ++m_nPulseIndex;
    float flDamage = ((float)(m_nPulseIndex * m_nTotalDamage) / (float)m_nPulses) * (2.0f / ((float)m_nPulses + 1.0f));
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetModifierCaster(this)->m_iTeamNum, m_vOrigin, m_nRadius, 2, 0x37, 0x4000000, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_disruptor/disruptor_static_storm_bolt_hero.vpcf", 2, pUnit, nullptr, Server_ModifierGetCasterHelper(this));
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, pUnit, 7, nullptr, vec3_invalid);
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, pUnit, 5, "attach_hitloc", vec3_invalid);
        GameParticleManager()->ReleaseParticleIndex(nFXIndex);
        FUN_2b65f0(Server_ModifierGetCasterHelper(this), pUnit, GetModifierAbility(this), flDamage, DAMAGE_TYPE_MAGICAL, 0, 0);
    }
}
