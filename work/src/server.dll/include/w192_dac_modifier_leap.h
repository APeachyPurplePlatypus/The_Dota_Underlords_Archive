#pragma once
// src: RTTI CDAC_Modifier_Assassin_Leap : CDAC_Modifier, base of CDAC_Modifier_Assassin_WolfLeap,
//      CDAC_Modifier_Assassin_Faceless_Void, CDAC_Modifier_Wisp_Tether_Pull, CDAC_Modifier_SandKing_Impale_Leap and
//      CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_TargetBounce (RTTI base-class lists; the first three share
//      OnCreated server.dll:0x0d0750, the last two call it first); str "face_motion", "x", "y", "leap_duration".
// Motion modifier that carries its parent unit from where it stands to an (x, y) board position.
// Names without string evidence carry a "guess:" with the method that shows the role; derived classes start at +0x880 (SpiritBreaker
// "stun_duration" +0x880).

#include "w192_dac_kv_modifier.h"

class CDAC_Modifier_Assassin_Leap : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220), server.dll:0x0d0750

    float m_flArcHeightScale;    // +0x840 guess: OnCreated puts the apex at m_flArcHeightScale * duration^2 above the lower
                                 //        end point (300 when unset); no other Leap method reads it
    float m_flMotionTime;        // +0x844 time the motion takes (compared with m_flHorizontalElapsed by 0x0d0c80)
    float m_flHorizontalElapsed; // +0x848 guess: horizontal step 0x0d0c80 (called from 0x0d0c40) adds dt to it
    float m_flVerticalElapsed;   // +0x84c guess: vertical step 0x0d0fe0 adds dt to it and lifts by m_flVerticalSpeed * t
    bool m_bLeapState850;        // +0x850 per-leap flag cleared on create; read by none of the methods checked:
                                 //        0x0d0750, 0x0d0c40 (+0x0d0c80, 0x0d0fe0 chains), 0x0d0a30, 0x0d0450, 0x0d0730 (+handler
                                 //        0x0d12f0), CDAC_Modifier_Wisp_Tether_Pull 0x152c20, CDAC_Modifier_Assassin_Faceless_Void 0x13a9a0
    Vector m_vecStart;           // +0x854 parent position on create (z cleared)
    Vector m_vecVelocity;        // +0x860 horizontal velocity (0x0d0c80 integrates it)
    Vector m_vecTarget;          // +0x86c ("x", "y")
    bool m_bLeapState878;        // +0x878 per-leap flag cleared on create; not read by the methods listed at +0x850
    bool m_bFaceMotion;          // +0x879 ("face_motion"; 0x0d0c40 passes it to the horizontal step)
    bool m_bLeapState87a;        // +0x87a per-leap flag cleared on create; not read by the methods listed at +0x850
    float m_flVerticalSpeed;     // +0x87c initial vertical speed (0x0d0fe0 multiplies it by m_flVerticalElapsed)
};
static_assert(offsetof(CDAC_Modifier_Assassin_Leap, m_flMotionTime) == 0x844, "m_flMotionTime");
static_assert(offsetof(CDAC_Modifier_Assassin_Leap, m_bLeapState850) == 0x850, "m_bLeapState850");
static_assert(offsetof(CDAC_Modifier_Assassin_Leap, m_vecStart) == 0x854, "m_vecStart");
static_assert(offsetof(CDAC_Modifier_Assassin_Leap, m_vecVelocity) == 0x860, "m_vecVelocity");
static_assert(offsetof(CDAC_Modifier_Assassin_Leap, m_vecTarget) == 0x86c, "m_vecTarget");
static_assert(offsetof(CDAC_Modifier_Assassin_Leap, m_bFaceMotion) == 0x879, "m_bFaceMotion");
static_assert(offsetof(CDAC_Modifier_Assassin_Leap, m_flVerticalSpeed) == 0x87c, "m_flVerticalSpeed");
static_assert(sizeof(CDAC_Modifier_Assassin_Leap) == 0x880, "CDAC_Modifier_Assassin_Leap size");

// src: Source SDK public/mathlib/mathlib.h fpmin / fpmax
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }
