// src: RTTI .?AVCDACCameraParamsBlenderKillerAndVictim@@ (vtable slot 4). guess: name.
// The unit has left its place or has turned away from the camera.
#include "source2/client_dac_camera_killer_victim.h"
#include "source2/tier1/convar.h"
#include "include/w193_entity_lookup.h"
#include <math.h>

extern ConVar dac_gameplay_camera_npc_sq_distance_disable; // src: client.dll:0x1156e10

// guess: name. The distance on the ground.
static inline float DistToSqr2D(const Vector& a, const Vector& b) {
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    return dx * dx + dy * dy;
}

// client.dll:0x63f4b0
bool CDACCameraParamsBlenderKillerAndVictim::IsUnitAway() {
    C_BaseEntity* pUnit = EntityFromHandle(m_hUnit);
    if (!pUnit || !m_bStarted)
        return false;

    const Vector vecOrigin = pUnit->m_pGameSceneNode->GetAbsOrigin();
    bool bAway = DistToSqr2D(vecOrigin, m_vecOrigin) > dac_gameplay_camera_npc_sq_distance_disable.GetFloat();
    if (!bAway && m_bCheckFacing)
        bAway = fabsf(EntityFromHandle(m_hUnit)->m_pGameSceneNode->GetAbsAngles().y + 90.0f) >= 2.0f;
    return bAway;
}
