// src: RTTI (.?AVC_ServerRagdollAttached@@) (client.dll:0x892d00)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

struct CGlobalVarsRagdoll {
    float realtime;      // +0x00
    int32_t framecount;  // +0x04
    float absoluteframe; // +0x08
    float frametime;     // +0x0c
};

extern CGlobalVarsRagdoll* g_pGlobalsRagdoll; // src: client.dll:0x105fa28

class C_ServerRagdollAttached {
public:
    bool BaseUpdate(); // client.dll:0x5f1e90

    uint8_t m_Header[0x8d0]; // +0x000..+0x8d0 // RULE-EXCEPTION: filler-member, opaque entity header
    float m_flTarget;        // +0x8d0
    uint32_t m_nPad8d4;      // +0x8d4
    uint32_t m_nPad8d8;      // +0x8d8
    float m_flCurrent;       // +0x8dc

    bool StepCurrentTowardTarget();
};
static_assert(offsetof(C_ServerRagdollAttached, m_flTarget) == 0x8d0, "m_flTarget offset");
static_assert(offsetof(C_ServerRagdollAttached, m_flCurrent) == 0x8dc, "m_flCurrent offset");

bool C_ServerRagdollAttached::StepCurrentTowardTarget() {
    bool bChanged = BaseUpdate();
    float flTarget = m_flTarget;
    float flCurrent = m_flCurrent;
    float flDelta = flTarget - flCurrent;
    float flMaxStep = g_pGlobalsRagdoll->frametime * 5.0f;
    if (flDelta > flMaxStep) {
        flCurrent += flMaxStep;
    } else if (flDelta < -flMaxStep) {
        flCurrent -= flMaxStep;
    } else {
        flCurrent = flTarget;
    }
    m_flCurrent = flCurrent;
    if (flCurrent != flTarget) {
        bChanged = true;
    }
    return bChanged;
}
