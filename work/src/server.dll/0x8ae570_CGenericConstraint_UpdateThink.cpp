// CGenericConstraint::UpdateThink: reads the force on each axis, notifies and breaks the constraint. CheckBreakAfterTime (0x8ae470)
// has no matching source yet (PARKED.md), so it is only declared.
// src: schema and data description of CGenericConstraint (server.dll:0x8ac940 names UpdateThink and the members).
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_generic_constraint.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"

// server.dll:0x8ae570 (523 B); 1 of 9 references proven, the others masked
void CGenericConstraint::UpdateThink() {
    float flForceX = m_pConstraint->GetAxisForce(0);
    float flForceY = m_pConstraint->GetAxisForce(1);
    float flForceZ = m_pConstraint->GetAxisForce(2);

    m_bAxisNotifiedX = CheckNotifyForce(m_flNotifyForceLastTimeX, m_flNotifyForceMinTimeX, flForceX, m_flNotifyForceX, m_NotifyForceReachedX, m_bAxisNotifiedX);
    m_bAxisNotifiedY = CheckNotifyForce(m_flNotifyForceLastTimeY, m_flNotifyForceMinTimeY, flForceY, m_flNotifyForceY, m_NotifyForceReachedY, m_bAxisNotifiedY);
    m_bAxisNotifiedZ = CheckNotifyForce(m_flNotifyForceLastTimeZ, m_flNotifyForceMinTimeZ, flForceZ, m_flNotifyForceZ, m_NotifyForceReachedZ, m_bAxisNotifiedZ);

    CheckBreakAfterTime(m_flBreakAfterTimeX, flForceX, m_flBreakAfterTimeThresholdX, m_flBreakAfterTimeStartTimeX);
    CheckBreakAfterTime(m_flBreakAfterTimeY, flForceY, m_flBreakAfterTimeThresholdY, m_flBreakAfterTimeStartTimeY);
    CheckBreakAfterTime(m_flBreakAfterTimeZ, flForceZ, m_flBreakAfterTimeThresholdZ, m_flBreakAfterTimeStartTimeZ);

    Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());
}
