// Modifiers whose creation is recorded as a gesture or a sound of the combat round.
// src: RTTI and strings; server.dll:0xf5730, 0x30dbd0, 0x16a3c0

#include "../server.dll/include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_sound.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/tier1/keyvalues.h"

class CDAC_Modifier_Tidehunter_Ravage : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0xf5730

    // guess: names, from the motion callback server.dll:0xf59c0
    float m_flUnk840;     // +0x840
    float m_flAirTime;    // +0x844, advanced by the frame time and compared with GetDuration()
    bool m_bUnk848;       // +0x848
    float m_flStartPitch; // +0x84c
    QAngle m_angStart;    // +0x850, the pitch is animated from m_flAirTime
    int32_t m_nDamage;    // +0x85c "damage"
};
static_assert(offsetof(CDAC_Modifier_Tidehunter_Ravage, m_flUnk840) == 0x840, "CDAC_Modifier_Tidehunter_Ravage::m_flUnk840 offset");
static_assert(offsetof(CDAC_Modifier_Tidehunter_Ravage, m_nDamage) == 0x85c, "CDAC_Modifier_Tidehunter_Ravage::m_nDamage offset");

void CDAC_Modifier_Tidehunter_Ravage::OnCreated(KeyValues* pKV) {
    const uint32_t k_nFlailActivity = 0x5e4; // src: the same value as the pushed unit's gesture in 0x24f170; guess: name

    m_flAirTime = 0.0f;
    m_bUnk848 = false;
    m_nDamage = pKV->GetInt("damage");
    m_flUnk840 = 0.0f;
    m_flAirTime = 0.0f;
    m_angStart = GetModifierParent(this)->m_pGameSceneNode->GetAbsAngles();
    m_flStartPitch = m_angStart.x;
    RecordStartGesture(GetModifierParent(this), k_nFlailActivity, 0.2f, 0.2f, 8, 0.0f);
}

class CDAC_Modifier_Enchantress_Untouchable_Slow : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x30dbd0

    int32_t m_nSlowAttackSpeed; // +0x840 "slow_attack_speed"
};
static_assert(offsetof(CDAC_Modifier_Enchantress_Untouchable_Slow, m_nSlowAttackSpeed) == 0x840, "CDAC_Modifier_Enchantress_Untouchable_Slow::m_nSlowAttackSpeed offset");

void CDAC_Modifier_Enchantress_Untouchable_Slow::OnCreated(KeyValues* pKV) {
    const int k_nAttachOverhead = 7; // guess: name

    ParticleIndex_t nParticle = g_pDACParticleManager->CreateParticle(
        "particles/units/heroes/hero_enchantress/enchantress_untouchable.vpcf", k_nAttachOverhead, GetModifierParent(this));
    g_pDACParticleManager->ReleaseParticleIndex(nParticle);
    RecordSoundEvent(GetModifierParent(this), "Hero_Enchantress.Untouchable");
    m_nSlowAttackSpeed = pKV->GetInt("slow_attack_speed");
}

class CDAC_Modifier_Granny_Lizard_Bazooka : public CDAC_Modifier {
public:
    void OnDestroy() override; // src: server.dll:0x16a3c0
};

void CDAC_Modifier_Granny_Lizard_Bazooka::OnDestroy() {
    // guess: names, the caster's two animations of the ability
    const uint32_t k_nCastActivity = 0x5ef;
    const uint32_t k_nChannelActivity = 0x6be;

    if (GetModifierCaster(this)) {
        RecordStopGesture(GetModifierCaster(this), k_nCastActivity);
        RecordStopGesture(GetModifierCaster(this), k_nChannelActivity);
    }
}
