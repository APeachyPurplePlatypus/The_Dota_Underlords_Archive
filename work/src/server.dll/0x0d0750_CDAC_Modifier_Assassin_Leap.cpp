// src: RTTI CDAC_Modifier_Assassin_Leap (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*); the same
//      function sits in the CDAC_Modifier_Assassin_WolfLeap and CDAC_Modifier_Wisp_Tether_Pull vtables);
//      str "face_motion", "Hero_Tiny.Toss.Target", "x", "y", "leap_duration".
// Ballistic leap of the parent unit to (x, y): the arc peaks 100 units above the higher end point, or
// height * duration^2 above the lower one when that is higher, under a gravity of 4000 units/s^2; the motion
// time is the later root of the fall equation.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include <math.h>

#include "include/w192_dac_modifier_leap.h"

// ---- CDAC_Modifier_Assassin_Leap (server.dll:0x0d0750, 730 B) ----
void CDAC_Modifier_Assassin_Leap::OnCreated(KeyValues* pKV)
{
    m_bLeapState850 = false;
    m_bLeapState87a = false;
    m_bLeapState878 = false;
    m_bFaceMotion = pKV->GetInt("face_motion", 1) != 0;

    const Vector& vecOrigin = GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin();
    m_vecStart.x = vecOrigin.x;
    m_vecStart.y = vecOrigin.y;
    m_vecStart.z = 0.0f;
    DACGameRules()->FUN_1b4380(GetModifierParent(this), true, "Hero_Tiny.Toss.Target", nullptr, false);

    m_flHorizontalElapsed = 0.0f;
    m_flVerticalElapsed = 0.0f;
    float x = pKV->GetFloat("x", 0.0f);
    float y = pKV->GetFloat("y", 0.0f);
    m_vecTarget.x = x;
    m_vecTarget.y = y;
    m_vecTarget.z = 0.0f;

    float flDuration = pKV->GetFloat("leap_duration", 0.0f);
    if (m_flArcHeightScale == 0.0f)
        m_flArcHeightScale = 300.0f;

    float flMinApex = fpmax(m_vecStart.z, m_vecTarget.z) + 100.0f;
    float flApex = fpmax(m_flArcHeightScale * flDuration * flDuration + fpmin(m_vecStart.z, m_vecTarget.z), flMinApex);
    float flRise = (flApex - m_vecStart.z) * 8000.0f;
    float flDrop = (m_vecTarget.z - m_vecStart.z) * 8000.0f;
    float flVerticalSpeed = sqrtf(flRise);
    float flDiscriminant = flRise - flDrop;
    m_flVerticalSpeed = flVerticalSpeed;
    float flRootArg = 0.0f;
    if (flDiscriminant >= 0.0f)
        flRootArg = flDiscriminant;
    float flRoot = sqrtf(flRootArg);
    m_flMotionTime = fpmax((flVerticalSpeed - flRoot) * 0.00025f, (flVerticalSpeed + flRoot) * 0.00025f);

    VectorCopy((m_vecTarget - m_vecStart) / m_flMotionTime, m_vecVelocity);
    m_vecVelocity.z = 0.0f;
}
