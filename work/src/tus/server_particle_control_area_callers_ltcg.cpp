// src: RTTI CDAC_Modifier_Meepo_Poof_Teleport, CDAC_Ability_Magnus_3star, CDAC_Modifier_Hobgen_Supercharge_Explode; particle and sound names, str "Hero_Meepo.Poof.End0%d"
// Callers of SetParticleControl (0x723500) that act on every unit found by FindUnitsInCellRange. The shipped code keeps registers over the calls of
// the caster getters 0x0f2940 and 0x0cc320, so their bodies stand here too (from the included source).
#include "server_area_effect_callers_ltcg.cpp"
#include "source2/server_dac_modifier_simple_vanish.h"
#include "source2/server_dac_ability_cast.h"
#include "tier1/fmtstr.h"
#include "source2/dac_ability_lists.h"

extern bool g_bTrackParticleUpdates; // src: server.dll:0x114dde0

// The base has the vanish and the landing; the damage members as in server_dac_modifier_meepo_poof.h
class CDAC_Modifier_Meepo_Poof_Teleport : public CDAC_Modifier_Assassin_SimpleVanish {
public:
    void OnDestroy() override;

    int32_t m_nDamage; // +0x850 str "damage"
    int32_t m_nRadius; // +0x854 str "radius"
};
static_assert(offsetof(CDAC_Modifier_Meepo_Poof_Teleport, m_nRadius) == 0x854, "m_nRadius");

// server.dll:0x2ffb90 (1162 B, vtable slot 71)
void CDAC_Modifier_Meepo_Poof_Teleport::OnDestroy()
{
    CDAC_Modifier_Assassin_SimpleVanish::OnDestroy();

    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetModifierCaster(this)->m_iTeamNum, UnitOrigin(GetModifierCaster(this)), m_nRadius, 2, 0x37, 0, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        FUN_2b65f0(Server_ModifierGetCasterHelper(this), pUnit, GetModifierAbility(this), (float)m_nDamage, 2, 0, 0);
        DACGameRules()->EmitSoundOnUnit(pUnit, true, "Hero_Meepo.Poof.Damage", nullptr, false);
    }

    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_meepo/meepo_poof_end.vpcf", 2, GetModifierCaster(this));
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 0, UnitOrigin(GetModifierCaster(this)));
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 1, Vector(-1.0f, -1.0f, -1.0f));
    GameParticleManager()->SetParticleFoWProperties(nFXIndex.m_Data, 0, -1, 50.0f);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);

    DACGameRules()->EmitSoundOnUnit(GetModifierCaster(this), true, CFmtStrN<256>("Hero_Meepo.Poof.End0%d", 0), nullptr, false);
}

// Members as in dac_ability_lists.h

// server.dll:0x17c3b0 (1370 B, vtable slot 245): Reverse Polarity stuns and damages every enemy around
void CDAC_Ability_Magnus_3star::OnSpellStart()
{
    if (m_nFXIndex.m_Data != 0xffffffff) {
        GameParticleManager()->DestroyParticle(m_nFXIndex, false);
        m_nFXIndex = ParticleIndex_t();
    }

    int nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    int nDamage = GetLevelSpecialValue(m_vecDamage, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(GetAbilityCaster(this)), nRadius, 2, 0x37, 0, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        KeyValues kv("modifier_stunned");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
        pUnit->AddNewModifier(CasterOfAbility(this), this, "modifier_stunned", &kv, false);
        FUN_2b65f0(CasterOfAbility(this), pUnit, this, (float)nDamage, 2, 0, 0);

        ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_magnataur/magnataur_reverse_polarity_pull.vpcf", 1, pUnit);
        GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 1, UnitOrigin(pUnit));
        GameParticleManager()->ReleaseParticleIndex(nFXIndex);
        DACGameRules()->EmitSoundOnUnit(pUnit, true, "Hero_Magnataur.ReversePolarity.Stun", nullptr, false);
    }
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Magnataur.ReversePolarity.Cast", nullptr, false);
}

static inline void SetParticleControlUntrackedArea(int32_t nParticle, int32_t nControlPoint, const Vector& vecValue)
{
    g_bTrackParticleUpdates = false;
    GameParticleManager()->SetParticleControl(nParticle, nControlPoint, vecValue);
    g_bTrackParticleUpdates = true;
}

// guess: member names
class CDAC_Modifier_Hobgen_Supercharge_Explode : public CDAC_Modifier {
public:
    CModifierFunctionResult OnDeath(const CModifierParams& params);

    int32_t m_nHealthPctAsDamage; // +0x840
    float m_flBurnDuration;       // +0x844
    int32_t m_nRadius;            // +0x848
};
static_assert(offsetof(CDAC_Modifier_Hobgen_Supercharge_Explode, m_nRadius) == 0x848, "m_nRadius");

// server.dll:0x38edb0 (1775 B): the unit explodes when it dies, by a part of its health, and sets the enemies around on fire
CModifierFunctionResult CDAC_Modifier_Hobgen_Supercharge_Explode::OnDeath(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (ToDACNPC(EntityFromHandle(params.hunit)) != GetModifierParent(this))
        return 0.0f;

    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetModifierParent(this)->m_iTeamNum, UnitOrigin(GetModifierParent(this)), m_nRadius, 2, 0x37, 0x4000000, FIND_ANY_ORDER);
    float flDamage = m_nHealthPctAsDamage * GetModifierParent(this)->GetMaxHealth() * 0.01f;
    KeyValues kv("modifier_on_fire");
    kv.SetFloat("duration", m_flBurnDuration);
    for (CDAC_NPC* pUnit : vecUnits) {
        FUN_2b65f0(Server_ModifierGetCasterHelper(this), pUnit, GetModifierAbility(this), flDamage, 2, 0, 0);
        pUnit->AddNewModifier(Server_ModifierGetCasterHelper(this), GetModifierAbility(this), "modifier_on_fire", &kv, false);
    }

    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/underlords/hobgen/hobgen_kaboom.vpcf", 2, GetModifierCaster(this));
    SetParticleControlUntrackedArea(nFXIndex.m_Data, 0, UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    return 0.0f;
}
