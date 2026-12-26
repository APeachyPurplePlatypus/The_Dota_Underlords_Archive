// src: RTTI (.?AVCInfoDynamicShadowHint@@, .?AVCLogicRelay@@ in client.dll)
//      schema (work/schemas/client.dll.json via frozen client_entities.h & client_props.h)
//      disasm client.dll:0x2516f0, 0x736cd0 (2 unchained fns, 236 B)
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_combat_wearable_banner_ops.h"

// client.dll:0x2516f0 (128 B)
bool CInfoDynamicShadowHintClientOps::IsPointInShadowRange(const Vector& vecPoint) {
    const Vector& vAbs = m_pGameSceneNode->GetAbsOrigin();
    float flDx = vecPoint.x - vAbs.x;
    float flDy = vecPoint.y - vAbs.y;
    float flDz = vecPoint.z - vAbs.z;
    float flDistSq = flDy * flDy + flDx * flDx + flDz * flDz;
    return flDistSq < m_flRange * m_flRange;
}

// client.dll:0x736cd0 (108 B)
void CLogicRelayClientOps::FireOnSpawnRelay() {
    {
        CEntityIOVariant emptyVal;
        EntityIO_FireOutput(&m_OnSpawn, this, this, &emptyVal, 0.0f);
    }
    if (m_bTriggerOnce) {
        LogicRelay_RemoveEntity(this);
    }
}
