// The units a projectile reaches: every active unit whose body touches a sphere.
// src: called for linear projectiles (server.dll:0x2f18d1) and at 0x2e2787; same walk as FindUnitsInRadius (0xcb4f0).
// The insertion of the list type (server.dll:0xc3650) stays a function only next to its other users, which the included source has.
#include "dac_unit_search.cpp"
#include "../server.dll/include/dac_unit_origin.h"
#include "source2/mathlib/vector_inlines.h"

static const float UNIT_BODY_RADIUS = 24.0f; // guess: name

// server.dll:0x2f07b0 (630 B). guess: names
void FindUnitsTouchingSphere(Vector vecCenter, float flRadius, CUtlVector<CDAC_NPC*>& vecUnitsOut)
{
    const CUtlVector<CDAC_NPC*> vecUnits = g_DACActiveNPCs;
    for (CDAC_NPC* pUnit : vecUnits) {
        if ((vecCenter - UnitOrigin(pUnit)).Length() < flRadius + UNIT_BODY_RADIUS)
            vecUnitsOut.AddToTail(pUnit);
    }
}
