// src: RTTI (.?AVCPhysicsProp@@, .?AVINavObstacle@@ via work/include/source2/server_entities.h);
//      disasm (server.dll:0x927640..0x927708, 200 B, 3 CHAININFO chunks; INavObstacle slot 8);
//      public Source SDK game/server/props.cpp CPhysicsProp::IsNavObstructionEnabled.

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

static inline float GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

class CPhysicsPropNavObstacle : public CPhysicsProp {
public:
    bool IsNavObstructionEnabled() override;
};

bool CPhysicsPropNavObstacle::IsNavObstructionEnabled() {
    if (m_bAwake) {
        return false;
    }
    if (m_breakableType != 0) {
        return false;
    }
    if (GetCurTime() <= m_flNavIgnoreUntilTime) {
        return false;
    }
    CCollisionProperty* pColl = GetCollisionProp();
    if (!pColl) {
        return false;
    }
    uint8_t nMask = static_cast<uint8_t>(pColl->m_collisionAttribute.m_nCollisionFunctionMask);
    if ((nMask & 3) == 0 || pColl->m_nSolidType == 0 || (nMask & 1) == 0) {
        return false;
    }
    if (static_cast<INavObstacle*>(this)->GetObstacleHeight() < 18.0f) {
        return false;
    }
    if (m_iHealth < 300 && m_takedamage == 2) {
        return false;
    }
    return true;
}
