// Motion callbacks of the two modifiers that throw their unit straight up.
// src: RTTI and strings; server.dll:0x104e40, 0x2fc8b0; members from the OnCreated bodies 0x104c60, 0x2fc6f0

#include "../server.dll/include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"
#include "source2/server_sprite_oriented.h"

// src: server.dll:0x2bc320 (256 B): puts the unit on a parabola that peaks at flApexHeight halfway through flDuration;
//      true when it is back on the ground. guess: name and parameter names
bool UpdateVerticalThrow(CDAC_NPC* pUnit, float flStartHeight, float flElapsed, float flDuration, float flApexHeight);

const uint32_t k_nFlailActivity = 0x5e4; // the activity that 0x104c60 and 0x2fc6f0 start; guess: name

class CDAC_Modifier_SandKing_Impale : public CDAC_Modifier {
public:
    bool UpdateMotion(float flDeltaTime) override; // src: server.dll:0x104e40
    void ApplyImpaleDamage();                      // src: server.dll:0x105190; guess: name

    float m_flStartHeight; // +0x840 guess: name
    float m_flAirTime;     // +0x844 guess: name
    uint32_t m_nUnk848;    // +0x848
    int32_t m_nDamage;     // +0x84c "damage"
    QAngle m_angCurrent;   // +0x850 guess: name
    float m_flStartPitch;  // +0x85c guess: name
};
static_assert(offsetof(CDAC_Modifier_SandKing_Impale, m_angCurrent) == 0x850, "CDAC_Modifier_SandKing_Impale::m_angCurrent offset");
static_assert(offsetof(CDAC_Modifier_SandKing_Impale, m_flStartPitch) == 0x85c, "CDAC_Modifier_SandKing_Impale::m_flStartPitch offset");

bool CDAC_Modifier_SandKing_Impale::UpdateMotion(float flDeltaTime) {
    float flHeight = 64.0f;
    if (!GetModifierParent(this)->IsAlive())
        flHeight = 128.0f;
    m_flAirTime += flDeltaTime;
    float flDuration = GetDuration();
    SpriteOrientedDetail::SceneNodeSetAbsAngles(GetModifierParent(this)->m_pGameSceneNode, &m_angCurrent);
    if (m_flAirTime > GetDuration() * 0.5f)
        ApplyImpaleDamage();
    if (UpdateVerticalThrow(GetModifierParent(this), m_flStartHeight, m_flAirTime, 1.0f, flHeight)) {
        m_angCurrent.x = m_flStartPitch;
        SpriteOrientedDetail::SceneNodeSetAbsAngles(GetModifierParent(this)->m_pGameSceneNode, &m_angCurrent);
        RecordStopGesture(GetModifierParent(this), k_nFlailActivity);
    }
    return true;
}

class CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_Bounce : public CDAC_Modifier {
public:
    bool UpdateMotion(float flDeltaTime) override; // src: server.dll:0x2fc8b0

    float m_flStartHeight; // +0x840 guess: name
    float m_flAirTime;     // +0x844 guess: name
    QAngle m_angCurrent;   // +0x848 guess: name
    float m_flStartPitch;  // +0x854 guess: name
};
static_assert(offsetof(CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_Bounce, m_angCurrent) == 0x848, "CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_Bounce::m_angCurrent offset");
static_assert(offsetof(CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_Bounce, m_flStartPitch) == 0x854, "CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_Bounce::m_flStartPitch offset");

bool CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_Bounce::UpdateMotion(float flDeltaTime) {
    float flHeight = 64.0f;
    if (!GetModifierParent(this)->IsAlive())
        flHeight = 128.0f;
    m_flAirTime += flDeltaTime;
    float flDuration = GetDuration();
    SpriteOrientedDetail::SceneNodeSetAbsAngles(GetModifierParent(this)->m_pGameSceneNode, &m_angCurrent);
    if (UpdateVerticalThrow(GetModifierParent(this), m_flStartHeight, m_flAirTime, 1.0f, flHeight)) {
        m_angCurrent.x = m_flStartPitch;
        SpriteOrientedDetail::SceneNodeSetAbsAngles(GetModifierParent(this)->m_pGameSceneNode, &m_angCurrent);
        RecordStopGesture(GetModifierParent(this), k_nFlailActivity);
    }
    return true;
}
