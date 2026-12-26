// src: RTTI CDAC_Modifier_Weaver_Shukuchi, vtable slot 21; member names from the keys that OnCreated (0x145d50) reads;
//      strings "modifier_weaver_mana_break", "mana_per_hit", "damage_per_burn", "duration"
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_caster_handle.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_modifier_eul.h"
#include "source2/mathlib_vecmat.h"
#include "include/dac_unit_origin.h"

// src: public Source SDK mathlib/mathlib.h; server.dll:0xb8a230
void Catmull_Rom_Spline(const Vector& p1, const Vector& p2, const Vector& p3, const Vector& p4, float t, Vector& output);

class CDAC_Modifier_Weaver_Shukuchi : public CDAC_Modifier {
public:
    bool UpdateMotion(float flDeltaTime) override;
    void DamageUnitsOnPath(); // src: server.dll:0x147750 (hits every enemy within the radius once); guess: name

    int32_t m_nSpeed;                         // +0x840 "speed"
    int32_t m_nDamage;                        // +0x844 "damage"
    int32_t m_nRadius;                        // +0x848 "radius"
    CUtlVector<Vector> m_vecPathPoints;       // +0x850 guess: name; control points of the two spline segments
    CUtlVector<float> m_vecUnk868;            // +0x868 not read here; guess: element type
    CUtlVector<float> m_vecUnk880;            // +0x880 not read here; guess: element type
    float m_flFirstSegmentShare;              // +0x898 guess: name; share of the time spent on the first segment
    float m_flTravelTime;                     // +0x89c guess: name
    float m_flElapsedTime;                    // +0x8a0 guess: name
    bool m_bFollowTarget;                     // +0x8a4 guess: name; the third point follows the target
    CHandle<CBaseEntity> m_hTarget;           // +0x8a8 "target"
    CUtlVector<CDAC_NPC*> m_vecUnitsHit;      // +0x8b0 guess: name; see 0x147750
    int32_t m_nManaPerHit;                    // +0x8c8 "mana_per_hit"
    float m_flDamagePerBurn;                  // +0x8cc "damage_per_burn"
    float m_flManaBreakDuration;              // +0x8d0 "mana_break_duration"
};
static_assert(offsetof(CDAC_Modifier_Weaver_Shukuchi, m_vecPathPoints) == 0x850, "m_vecPathPoints");
static_assert(offsetof(CDAC_Modifier_Weaver_Shukuchi, m_flFirstSegmentShare) == 0x898, "m_flFirstSegmentShare");
static_assert(offsetof(CDAC_Modifier_Weaver_Shukuchi, m_vecUnitsHit) == 0x8b0, "m_vecUnitsHit");
static_assert(offsetof(CDAC_Modifier_Weaver_Shukuchi, m_flManaBreakDuration) == 0x8d0, "m_flManaBreakDuration");

const float k_flLookAhead = 0.02f; // guess: name; the unit faces the point it reaches this share later

// server.dll:0x1471f0 (1,376 B): moves the unit along the path, turns it and damages what it passes
bool CDAC_Modifier_Weaver_Shukuchi::UpdateMotion(float flDeltaTime)
{
    m_flElapsedTime += flDeltaTime;
    if (m_flElapsedTime > m_flTravelTime) {
        if (m_flManaBreakDuration > 0.0f) {
            KeyValues kv("modifier_weaver_mana_break");
            kv.AddInt("mana_per_hit", m_nManaPerHit);
            kv.AddFloat("damage_per_burn", m_flDamagePerBurn);
            kv.AddFloat("duration", m_flManaBreakDuration);
            GetCasterUnit(this)->AddNewModifier(GetCasterUnit(this), GetModifierAbility(this), "modifier_weaver_mana_break", &kv, false);
        }
        FUN_2a2d00(this, false);
        return true;
    }

    float flShare = m_flElapsedTime / m_flTravelTime;
    int nSegment;
    if (flShare < m_flFirstSegmentShare) {
        nSegment = 0;
        if (m_bFollowTarget) {
            Vector vecTarget = UnitOrigin(UnitOfHandle(m_hTarget));
            m_vecPathPoints[2] = vecTarget;
        }
        flShare /= m_flFirstSegmentShare;
    } else {
        nSegment = 1;
        flShare = (flShare - m_flFirstSegmentShare) / (1.0f - m_flFirstSegmentShare);
    }

    Vector vecPosition;
    Catmull_Rom_Spline(m_vecPathPoints[nSegment], m_vecPathPoints[nSegment + 1], m_vecPathPoints[nSegment + 2], m_vecPathPoints[nSegment + 3], flShare, vecPosition);
    Server_EulSetAbsOrigin(GetParentUnit(this)->m_pGameSceneNode, &vecPosition);
    DamageUnitsOnPath();

    flShare += k_flLookAhead;
    if (flShare < 1.0f) {
        Vector vecAhead;
        Catmull_Rom_Spline(m_vecPathPoints[nSegment], m_vecPathPoints[nSegment + 1], m_vecPathPoints[nSegment + 2], m_vecPathPoints[nSegment + 3], flShare, vecAhead);
        Vector vecDirection(vecAhead.x - vecPosition.x, vecAhead.y - vecPosition.y, vecAhead.z - vecPosition.z);
        QAngle angFacing;
        VectorAngles(vecDirection, angFacing);
        angFacing.x = 0.0f;
        Server_EulSetAbsAngles(GetCasterUnit(this)->m_pGameSceneNode, &angFacing);
    }
    return true;
}
