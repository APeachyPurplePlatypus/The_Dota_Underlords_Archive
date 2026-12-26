// src: RTTI and strings of each class, named at its functions
// Fifth group of modifiers that call SetParticleControlEnt (0x725f60) and AddParticle (0x2a3a20); one also ends modifiers with 0x2a2d00.
#define GAME_DLL
#include "source2/server_timers.h"
#include "server_remove_modifier_by_name_ltcg.cpp"
#include "server_particle_control_ent_body_ltcg.cpp"
#include "../server.dll/include/dac_modifier_handles.h"
#include "../server.dll/include/dac_particle_untracked.h"
#include "../server.dll/include/dac_particle_control_value.h"

// src: RTTI CDAC_Modifier_Enchantress_NaturesAttendants; key, particle and attachment names
// guess: member names, taken from the keys
class CDAC_Modifier_Enchantress_NaturesAttendants : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    float m_flHealInterval;     // +0x840
    float m_flHeal;             // +0x844
    int32_t m_nRadius;          // +0x848
    int32_t m_nWispCount;       // +0x84c
    ParticleIndex_t m_nFXIndex; // +0x850
};

// server.dll:0xd56c0 (1022 B, slot 68). Each wisp has a control point of its own, from 3 on.
void CDAC_Modifier_Enchantress_NaturesAttendants::OnCreated(KeyValues* pKV)
{
    const int k_nFirstWispControlPoint = 3;
    m_flHeal = pKV->GetFloat("heal");
    m_flHealInterval = pKV->GetFloat("heal_interval");
    m_nRadius = pKV->GetInt("radius");
    m_nWispCount = pKV->GetInt("wisp_count");
    m_flThinkInterval = m_flHealInterval;
    m_flThinkTimeAccumulator = 0.0f;
    const char* pszParticleName = "particles/units/heroes/hero_enchantress/enchantress_natures_attendants_lvl1.vpcf";
    CDAC_Ability* pAbility = GetModifierAbility(this);
    if (pAbility && pAbility->m_iLevel > 0) {
        switch (pAbility->m_iLevel) {
        case 2:
            pszParticleName = "particles/units/heroes/hero_enchantress/enchantress_natures_attendants_lvl2.vpcf";
            break;
        case 3:
            pszParticleName = "particles/units/heroes/hero_enchantress/enchantress_natures_attendants_lvl3.vpcf";
            break;
        case 4:
            pszParticleName = "particles/units/heroes/hero_enchantress/enchantress_natures_attendants_lvl4.vpcf";
            break;
        }
    }
    m_nFXIndex = GameParticleManager()->CreateParticle(pszParticleName, 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 0, GetModifierParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 1, GetModifierParent(this), 5, "attach_attack3", vec3_invalid);
    GameParticleManager()->SetParticleControl(m_nFXIndex.m_Data, 2, Vector((float)m_nWispCount, 0.0f, 0.0f));
    for (int i = 0; i < m_nWispCount; ++i)
        GameParticleManager()->SetParticleControlEnt(m_nFXIndex, i + k_nFirstWispControlPoint, GetParent(), 5, "attach_hitloc", UnitOrigin(GetParent()));
}

// src: RTTI CDAC_Modifier_KnightBonusDamageOnGodsStrength (vtable 0xcb6c60); str "bonus_damage_from_ace"
class CDAC_Modifier_KnightBonusDamageOnGodsStrength : public CDAC_Modifier {
public:
    void ApplyBonusDamage(); // guess: name; called by OnCreated (0x14e5a0) and 0x14e710

    int32_t m_nBonusDamage; // +0x840 str "bonus_damage"
};

// server.dll:0x14e880 (1153 B)
void CDAC_Modifier_KnightBonusDamageOnGodsStrength::ApplyBonusDamage()
{
    CDAC_NPC* pParent = GetModifierParent(this);
    RemoveModifierByName(pParent->m_pModifierManager, "modifier_knight");
    RemoveModifierByName(pParent->m_pModifierManager, "modifier_knight_buff");
    KeyValues kv("modifier_sven_gods_strength");
    kv.SetInt("bonus_damage_from_ace", m_nBonusDamage);
    if (CDAC_Modifier* pGodsStrength = pParent->m_pModifierManager->FindModifierByName("modifier_sven_gods_strength", nullptr)) {
        pParent->AddNewModifier(pParent, GetModifierAbility(pGodsStrength), "modifier_sven_gods_strength", &kv, false);
    } else {
        pParent->AddNewModifier(pParent, nullptr, "modifier_sven_gods_strength", &kv, false);
        ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_sven/sven_spell_gods_strength.vpcf", 1, pParent);
        GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, pParent, 1, nullptr, vec3_invalid);
        GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    }
}

// src: RTTI CDAC_Modifier_Nyx_Assassin_Vendetta; str "modifier_break"; members as in server_dac_modifier_nyx_assassin.h
class CDAC_Modifier_Nyx_Assassin_Vendetta : public CDAC_Modifier {
public:
    int32_t m_nBonusDamage;   // +0x840
    float m_flBreakDuration;  // +0x844
    int32_t m_nHitsToTrigger; // +0x848
    bool m_bTriggered;        // +0x84c
    int32_t m_nHits;          // +0x850

    CModifierFunctionResult OnAttacked(const CModifierParams& params);
};

// server.dll:0x143f60 (1549 B). src: registered by 0x143c60 at +0x5f8. Once enough attacks have landed, the next one deals the bonus damage and breaks the target.
CModifierFunctionResult CDAC_Modifier_Nyx_Assassin_Vendetta::OnAttacked(const CModifierParams& params)
{
    if (!m_bTriggered)
        return 1.0f;
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (pAttacker && pAttacker == GetModifierParent(this)) {
        CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
        if (pTarget && !HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE)) {
            FUN_2b65f0(GetModifierParent(this), pTarget, GetModifierAbility(this), (float)m_nBonusDamage, 1, 8, 0);
            ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_nyx_assassin/nyx_assassin_vendetta.vpcf", 2, GetModifierCaster(this));
            GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierCaster(this), 1, nullptr, vec3_invalid);
            GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, pTarget, 5, "attach_hitloc", UnitOrigin(pTarget));
            GameParticleManager()->ReleaseParticleIndex(nFXIndex);
            KeyValues kv("modifier_break");
            kv.SetFloat("duration", m_flBreakDuration);
            pTarget->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_break", &kv, false);
        }
        m_bTriggered = false;
        m_nHits = 0;
    }
    return 0.0f;
}

// src: RTTI CDAC_Modifier_Synergy_Fallen_FX; str "radius", "is_revive", particle names
class CDAC_Modifier_Synergy_Fallen_FX : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nRadius;  // +0x840
    int32_t m_nRevive;  // +0x844 str "is_revive"
};

// server.dll:0x34a5e0 (1443 B, slot 68)
void CDAC_Modifier_Synergy_Fallen_FX::OnCreated(KeyValues* pKV)
{
    m_nRadius = pKV->GetInt("radius");
    m_nRevive = pKV->GetInt("is_revive");
    ParticleIndex_t nHealFX = GameParticleManager()->CreateParticle("particles/gameplay/synergy/fallen/fallen_heal_buff_cast.vpcf", 0, GetModifierParent(this));
    SetParticleControlUntracked(nHealFX.m_Data, 0, UnitOrigin(GetModifierParent(this)));
    SetParticleControlValue(nHealFX, 1, Vector((float)(m_nRadius + 1), 0.0f, 0.0f));
    GameParticleManager()->SetParticleControlEnt(nHealFX, 2, GetModifierParent(this), 1, nullptr, vec3_invalid);
    AddParticle(nHealFX.m_Data);
    if (m_nRevive > 0) {
        ParticleIndex_t nReviveFX = GameParticleManager()->CreateParticle("particles/gameplay/synergy/fallen/fallen_revive.vpcf", 2, GetModifierParent(this));
        GameParticleManager()->SetParticleControlEnt(nReviveFX, 0, GetModifierParent(this), 0, nullptr, vec3_invalid);
        GameParticleManager()->SetParticleControlEnt(nReviveFX, 1, GetModifierParent(this), 0, nullptr, vec3_invalid);
        SetParticleControlUntracked(nReviveFX.m_Data, 4, UnitOrigin(GetModifierParent(this)));
        GameParticleManager()->SetParticleControlEnt(nReviveFX, 5, GetModifierParent(this), 5, "attach_hitloc", vec3_invalid);
        GameParticleManager()->ReleaseParticleIndex(nReviveFX);
    }
}

// src: RTTI CDAC_Modifier_Medusa_StoneGaze_Facing; keys, particle and modifier names
// src: public Source SDK util_shared.h CountdownTimer::Start and CountdownTimer::Invalidate
inline void StartTimer(CountdownTimer& timer, float flDuration)
{
    timer.m_timestamp = (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + flDuration;
    timer.m_duration = flDuration;
}

inline void InvalidateTimer(CountdownTimer& timer)
{
    timer.m_timestamp = -1.0f;
}

// guess: member names, taken from the keys
class CDAC_Modifier_Medusa_StoneGaze_Facing : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    float m_flFaceDuration;        // +0x840
    float m_flStoneDuration;       // +0x844
    float m_flBonusPhysicalDamage; // +0x848
    float m_flSlowDuration;        // +0x84c str "duration"
    float m_flVisionCone;          // +0x850
    int32_t m_nSlow;               // +0x854
    float m_flFacingTime;          // +0x858 as in 0x113110
    CountdownTimer m_FaceTimer;    // +0x860
    int32_t m_nUnread870;          // +0x870
    ParticleIndex_t m_nFXIndex;    // +0x874
};
static_assert(offsetof(CDAC_Modifier_Medusa_StoneGaze_Facing, m_nFXIndex) == 0x874, "m_nFXIndex");

// server.dll:0x111da0 (1340 B, slot 68)
void CDAC_Modifier_Medusa_StoneGaze_Facing::OnCreated(KeyValues* pKV)
{
    m_flStoneDuration = pKV->GetFloat("stone_duration");
    m_flSlowDuration = pKV->GetFloat("duration");
    m_flFaceDuration = pKV->GetFloat("face_duration");
    m_flVisionCone = pKV->GetFloat("vision_cone");
    m_flBonusPhysicalDamage = (float)pKV->GetInt("bonus_physical_damage");
    m_nSlow = pKV->GetInt("slow");
    m_flFacingTime = 0.0f;
    InvalidateTimer(m_FaceTimer);
    StartTimer(m_FaceTimer, m_flFaceDuration);
    OnIntervalThink();
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    KeyValues kv("modifier_medusa_stone_gaze_slow");
    kv.SetFloat("duration", m_flSlowDuration);
    kv.SetInt("slow", m_nSlow);
    GetModifierParent(this)->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_medusa_stone_gaze_slow", &kv, true);
    if (m_nFXIndex.m_Data == 0xffffffff) {
        m_nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_medusa/medusa_stone_gaze_facing.vpcf", 1, GetModifierParent(this), nullptr, GetModifierCaster(this));
        GameParticleManager()->SetParticleControlEnt(m_nFXIndex, 1, GetModifierCaster(this), 1, nullptr, vec3_invalid);
    }
}
