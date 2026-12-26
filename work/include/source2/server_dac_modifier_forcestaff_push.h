#pragma once
// src: RTTI (.?AVCDAC_Modifier_ForceStaff_Push@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("leap_duration", "support_stun", "offensive_damage");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_ForceStaff_Push header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

namespace DACForceStaffDetail {

class CDACModifierLeapBase : public CDAC_Modifier {
public:
    void OnLeapBaseCreated(KeyValues* pKV); // src: server.dll:0x0d0750

    uint64_t m_nMotionCtrl0;    // +0x840
    uint64_t m_nMotionCtrl1;    // +0x848
    bool m_bMotionComplete;     // +0x850
    Vector m_vecStartPos;       // +0x854
    Vector m_vecTargetPos;      // +0x860
    Vector m_vecLeapDir;        // +0x86c
    bool m_bHasMotion;          // +0x878
    bool m_bFaceMotion;         // +0x879
    bool m_bHasHorizontal;      // +0x87a
    float m_flLeapDistance;     // +0x87c
    float m_flLeapSpeed;        // +0x880
    float m_flLeapAccel;        // +0x884
    float m_flLeapHeight;       // +0x888
    float m_flLeapDuration;     // +0x88c
    float m_flElapsedTime;      // +0x890
    float m_flHorizontalDist;   // +0x894
    float m_flVerticalVel;      // +0x898
    float m_flGravityScale;     // +0x89c
    uint64_t m_nMotionTail;     // +0x8a0
};
static_assert(offsetof(CDACModifierLeapBase, m_bMotionComplete) == 0x850, "m_bMotionComplete");
static_assert(offsetof(CDACModifierLeapBase, m_vecStartPos) == 0x854, "m_vecStartPos");
static_assert(offsetof(CDACModifierLeapBase, m_bFaceMotion) == 0x879, "m_bFaceMotion");
static_assert(sizeof(CDACModifierLeapBase) == 0x8a8, "CDACModifierLeapBase size");

} // namespace DACForceStaffDetail

// ---- CDAC_Modifier_ForceStaff_Push (base CDACModifierLeapBase 0x8a8) ----
class CDAC_Modifier_ForceStaff_Push : public DACForceStaffDetail::CDACModifierLeapBase {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x260000 (109 B)

    float m_flSupportStun;          // +0x8a8
    int32_t m_nOffensiveDamage;     // +0x8ac
};
static_assert(offsetof(CDAC_Modifier_ForceStaff_Push, m_flSupportStun) == 0x8a8, "m_flSupportStun");
static_assert(offsetof(CDAC_Modifier_ForceStaff_Push, m_nOffensiveDamage) == 0x8ac, "m_nOffensiveDamage");
static_assert(sizeof(CDAC_Modifier_ForceStaff_Push) == 0x8b0, "size");
