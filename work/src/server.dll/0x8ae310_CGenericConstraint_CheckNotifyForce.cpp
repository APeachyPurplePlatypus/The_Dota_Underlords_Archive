// CGenericConstraint::CheckNotifyForce: fires an output while the force on one axis is above its limit.
// src: schema and data description of CGenericConstraint (server.dll:0x8ac940 names UpdateThink and the members).
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_generic_constraint.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"

const float NOTIFY_FORCE_ONCE = -1.0f; // guess: name. A minimum time of -1 notifies once until the force falls below the limit

// server.dll:0x8ae310 (344 B); 2 of 5 references proven, the others masked
bool CGenericConstraint::CheckNotifyForce(float& flLastTime, float flMinTime, float flForce, float flNotifyForce, CEntityOutput& output, bool bAxisNotified) {
    if (flNotifyForce > 0.0f && flForce > flNotifyForce) {
        if (flMinTime > 0.0f || (flMinTime == NOTIFY_FORCE_ONCE && !bAxisNotified)) {
            if (CurTime() - flLastTime > flMinTime) {
                flLastTime = CurTime();
                output.FireOutput(this, this);
                return true;
            }
        }
        return bAxisNotified;
    }
    return false;
}
