#pragma once
// src: RTTI (.?AVCDAC_Modifier_Assassin_WolfLeap@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      reads dac_modifier.h read-only.
// Standalone Source 2 server CDAC_Modifier_Assassin_WolfLeap header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "dac_modifier.h"

// ---- CDAC_Modifier_Assassin_WolfLeap (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Assassin_WolfLeap : public CDAC_Modifier {
public:
    void StepHorizontalMotion(float flDt, bool bClamp); // src: server.dll:0x0d0c80
    void ApplyHorizontalMotion(float flDt);             // src: server.dll:0x0d0fe0
    bool UpdateMotion(float flDt) override;             // server.dll:0x0d0c40 (63 B), CDAC_Modifier slot 21 (shared with CDAC_Modifier_Assassin_Leap)

    float m_flStartPos[3];      // +0x840
    float m_flTargetPos[3];     // +0x84c
    float m_flVelocity[3];      // +0x858
    float m_flHorizontalSpeed;  // +0x864
    float m_flLeapDistance;     // +0x868
    float m_flElapsedTime;      // +0x86c
    float m_flTotalDuration;    // +0x870
    float m_flPeakHeight;       // +0x874
    bool m_bLeapActive;         // +0x878
    bool m_bClampToBoard;       // +0x879
};
static_assert(offsetof(CDAC_Modifier_Assassin_WolfLeap, m_bClampToBoard) == 0x879, "m_bClampToBoard");
