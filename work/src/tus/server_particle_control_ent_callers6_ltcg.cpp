// src: RTTI CDAC_Modifier_LoneDruid_SpiritBear_Entangle_Effect, CDAC_Modifier_Shadow_Demon_Purge_Slow; key, particle and attachment names
// Sixth group of functions that call CGameParticleManager::SetParticleControlEnt (0x725f60) and CDAC_Modifier::AddParticle (0x2a3a20).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/server_dac_ability_cast.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/gamemovement.h"

float VectorNormalize(Vector& vec); // src: server.dll:0xb8f280

inline const QAngle& UnitAngles(const CDAC_NPC* pUnit)
{
    CGameSceneNode* pNode = pUnit->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_angAbsRotation;
}

class CDAC_Modifier_LoneDruid_SpiritBear_Entangle_Effect : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x11a120 (1736 B, slot 68). The owner of the bear is the unit whose modifiers may replace the particles.
void CDAC_Modifier_LoneDruid_SpiritBear_Entangle_Effect::OnCreated(KeyValues* pKV)
{
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_lone_druid/lone_druid_bear_entangle.vpcf", 2, GetModifierParent(this), nullptr, GameEntityFromHandle(GetModifierCaster(this)->m_hOwnerEntity));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetModifierParent(this), 5, "attach_attack1", UnitOrigin(GetModifierParent(this)));
    AddParticle(nFXIndex.m_Data);
    ParticleIndex_t nBodyFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_lone_druid/lone_druid_bear_entangle_body.vpcf", 2, GetModifierParent(this), nullptr, GameEntityFromHandle(GetModifierCaster(this)->m_hOwnerEntity));
    GameParticleManager()->SetParticleControlEnt(nBodyFXIndex, 0, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    AddParticle(nBodyFXIndex.m_Data);
}

// Members as in server_dac_modifier_shadow_demon_purge.h
class CDAC_Modifier_Shadow_Demon_Purge_Slow : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    float m_flMinSlow;  // +0x840
    float m_flMaxSlow;  // +0x844
    int32_t m_nDamage;  // +0x848
};

// server.dll:0x158180 (1741 B, slot 68). The effect points from the caster to the parent, or where the caster looks when both stand at one place.
void CDAC_Modifier_Shadow_Demon_Purge_Slow::OnCreated(KeyValues* pKV)
{
    m_flMinSlow = pKV->GetFloat("min_slow");
    m_flMaxSlow = pKV->GetFloat("max_slow");
    m_nDamage = pKV->GetInt("damage");
    m_flThinkInterval = 0.05f;
    m_flThinkTimeAccumulator = 0.0f;
    Vector vecDirection;
    VectorSubtract(UnitOrigin(GetModifierParent(this)), UnitOrigin(GetModifierCaster(this)), vecDirection);
    vecDirection.z = 0.0f;
    if (VectorNormalize(vecDirection) < 0.01f)
        AngleVectors(UnitAngles(GetModifierCaster(this)), &vecDirection, nullptr, nullptr);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_shadow_demon/shadow_demon_demonic_purge.vpcf", 2, GetModifierParent(this), nullptr, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetModifierParent(this), 5, "attach_attack1", vec3_invalid);
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 3, vecDirection);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 4, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nFXIndex.m_Data);
    CDAC_NPC* pParent = GetModifierParent(this);
    ParticleIndex_t nBreakFXIndex = GameParticleManager()->CreateParticle("particles/generic_gameplay/generic_break.vpcf", 7, pParent, nullptr, GetModifierCaster(this));
    AddParticle(nBreakFXIndex.m_Data, false, false, -1, false, true);
}
