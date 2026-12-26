#pragma once
#include "dac_modifier.h"
#include "mathlib/vector.h"

// Modifier classes whose lifecycle functions (vtable slots 59 to 71) are small. src: RTTI and vtable of each class (server.dll).
// Only members that a function proves are declared; a class can be larger than its last member here.

class CDAC_Modifier_Juggernaut_BladeFury : public CDAC_Modifier {
public:
    void OnDestroy() override; // slot 71, server.dll:0x107010

    // src: keys read by OnCreated (server.dll:0x106840)
    float m_flDamageTick; // +0x840 "damage_tick"
    int32_t m_nDamage;    // +0x844 "damage"
    int32_t m_nRadius;    // +0x848 "radius"
};
static_assert(sizeof(CDAC_Modifier_Juggernaut_BladeFury) == 0x850, "CDAC_Modifier_Juggernaut_BladeFury size");

class CDAC_Modifier_Tusk_WalrusPunch_AirTime : public CDAC_Modifier {
public:
    void OnMotionFinished() override; // slot 23, server.dll:0x0f5930
    void OnDestroy() override;        // slot 71, server.dll:0x118540

    // guess: names. OnCreated (0x117950) clears the start height and the elapsed time, UpdateMotion (0x1181b0) advances the time
    // and turns the unit.
    float m_flMotionStartTime; // +0x840
    float m_flStartHeight;     // +0x844
    float m_flElapsedTime;     // +0x848
    float m_flOriginalPitch;   // +0x84c
    QAngle m_angRotation;      // +0x850
};
static_assert(offsetof(CDAC_Modifier_Tusk_WalrusPunch_AirTime, m_angRotation) == 0x850, "rotation");

class CDAC_Modifier_Disruptor_StaticStormThinker : public CDAC_Modifier {
public:
    void OnDestroy() override; // slot 71, server.dll:0x1253c0

    // src: keys read by OnCreated (server.dll:0x1252d0)
    int32_t m_nPulseCount;   // +0x840 guess: name; counted by OnIntervalThink (0x125460)
    int32_t m_nRadius;       // +0x844 "radius"
    int32_t m_nDamageTotal;  // +0x848 "damage_total"
    int32_t m_nPulses;       // +0x84c "pulses"
    float m_flPulseDuration; // +0x850 "pulse_duration"
    Vector m_vecPosition;    // +0x854 "position"
};
static_assert(sizeof(CDAC_Modifier_Disruptor_StaticStormThinker) == 0x860, "CDAC_Modifier_Disruptor_StaticStormThinker size");

class CDAC_Modifier_RadianceOld : public CDAC_Modifier {
public:
    int IsAuraActive() override; // slot 59, server.dll:0x23f760

    // src: keys read by OnCreated (server.dll:0x23f7f0) and OnRefresh (0x23fa50)
    int32_t m_nAttackDamage; // +0x840 "attack_damage"
    int32_t m_nRadius;       // +0x844 "radius"
    int32_t m_nAuraDamage;   // +0x848 "aura_damage"
};
static_assert(sizeof(CDAC_Modifier_RadianceOld) == 0x850, "CDAC_Modifier_RadianceOld size");

class CDAC_Modifier_Bristleback_QuillSpray : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV) override; // slot 69, server.dll:0x15a5c0

    int32_t m_nParticle; // +0x840 guess: name; 0x15a5c0 passes it to SetParticleControl
};

class CDAC_Modifier_Spectre_SpectralDagger_Buff : public CDAC_Modifier {
public:
    void CheckState(CModifierStateFlags* pStates) override; // server.dll:0x30bb40
    void OnIntervalThink() override;                        // slot 67, server.dll:0x30bca0

    int32_t m_nBonusMovePct;     // +0x840 str "bonus_move_pct", server.dll:0x30bab0
    int32_t m_nBonusAttackSpeed; // +0x844 str "bonus_aspd"
    CDAC_NPC* m_pTarget;         // +0x848 str "target"
    bool m_bChasingTarget;       // +0x850 guess: name; the parent can attack the target
};
static_assert(sizeof(CDAC_Modifier_Spectre_SpectralDagger_Buff) == 0x858, "CDAC_Modifier_Spectre_SpectralDagger_Buff size");

class CDAC_Modifier_Hobgen_HotRod : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x391770

    int32_t m_nSpeed; // +0x840 guess: name; "speed_per_level" times the rank of the parent
};
static_assert(sizeof(CDAC_Modifier_Hobgen_HotRod) == 0x848, "CDAC_Modifier_Hobgen_HotRod size");

class CDAC_Modifier_PuzzleForceBigTimeContract : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // slot 67, server.dll:0x2f2ac0

    int32_t m_nOgreStacks; // +0x840 guess: name; the stack count that the parent's "modifier_ogre" is kept at
};
