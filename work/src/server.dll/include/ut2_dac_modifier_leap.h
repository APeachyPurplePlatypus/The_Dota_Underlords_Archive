#pragma once
// src: RTTI CDAC_Modifier_Assassin_Leap : CDAC_Modifier (mac552 typeinfo base lists: the direct base of
//      CDAC_Modifier_Hobgen_Shockwave, CDAC_Modifier_Jull_Punchtron_Knockback,
//      CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_TargetBounce, CDAC_Modifier_SandKing_Impale_Leap, ...).
// The leap motion modifier on the shared CDAC_Modifier of work/include/source2/dac_modifier.h. Member list, names and
// evidence are those of include/w192_dac_modifier_leap.h (worker w192; that header sits on the older private
// modifier declarations and cannot be included together with dac_modifier.h); this header adds the virtual the
// class introduces. Do not include both headers in one source.
#include "dac_modifier_events.h"

class CDAC_Modifier_Assassin_Leap : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x0d0750
    // slot 93 (+0x2e8), the one virtual the class adds to the 93 of CDAC_Modifier (vtables of the class and its
    // eight descendants have 94 slots). Base body server.dll:0x0d0450; overridden by the knock-back descendants,
    // which stun the parent there.
    virtual void OnLeapFinished();           // guess: name

    float m_flArcHeightScale;    // +0x840 guess (w192)
    float m_flMotionTime;        // +0x844
    float m_flHorizontalElapsed; // +0x848 guess (w192)
    float m_flVerticalElapsed;   // +0x84c guess (w192)
    bool m_bLeapState850;        // +0x850 per-leap flag cleared on create (w192)
    Vector m_vecStart;           // +0x854
    Vector m_vecVelocity;        // +0x860
    Vector m_vecTarget;          // +0x86c str "x", "y"
    bool m_bLeapState878;        // +0x878 per-leap flag cleared on create (w192)
    bool m_bFaceMotion;          // +0x879 str "face_motion"
    bool m_bLeapState87a;        // +0x87a per-leap flag cleared on create (w192)
    float m_flVerticalSpeed;     // +0x87c
};
static_assert(offsetof(CDAC_Modifier_Assassin_Leap, m_vecStart) == 0x854, "m_vecStart");
static_assert(offsetof(CDAC_Modifier_Assassin_Leap, m_flVerticalSpeed) == 0x87c, "m_flVerticalSpeed");
static_assert(sizeof(CDAC_Modifier_Assassin_Leap) == 0x880, "CDAC_Modifier_Assassin_Leap size");
