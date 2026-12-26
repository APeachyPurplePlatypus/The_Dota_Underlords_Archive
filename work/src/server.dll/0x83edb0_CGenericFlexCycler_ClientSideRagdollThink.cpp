// src: RTTI (.?AVCGenericFlexCycler@@ in server.dll:0x83edb0, 170 B);
//      str ("CLIENT_SIDE_RAGDOLL" in mode table server.dll:0xf1ba00);
//      schema (work/schemas/server.dll.json: CGenericFlexCycler::m_nTestIndex +0x2884).
//      guess: method name ClientSideRagdollThink.
#include "include/CGenericFlexCycler.h"

// server.dll:0x83edb0 (170 B)
void CGenericFlexCycler::ClientSideRagdollThink() {
    if ((m_nTestIndex & 1) == 0) {
        BecomeRagdollOnClient(Vector(0.0f, 0.0f, 100.0f), true);
    }
    CGlobalVarsBase* pGlobals = gpGlobals;
    ++m_nTestIndex;
    Entity_SetNextThink(this, (!pGlobals ? 0.0f : pGlobals->GetCurTime()) + 1.5f, ThinkContextToken(0x266253aeu));
}
