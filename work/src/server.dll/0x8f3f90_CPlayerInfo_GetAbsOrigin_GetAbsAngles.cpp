// src: RTTI CPlayerInfo (IPlayerInfo vtable 0xe5e370 slots 15, 16)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics-
#define SOURCE2_NO_GLOBAL_NEW
#include "include/CPlayerInfo.h"

// server.dll:0x8f3f90 (67 B)
Vector CPlayerInfo::GetAbsOrigin() {
    return m_pParent->m_pGameSceneNode->GetAbsOrigin();
}

// server.dll:0x8f3fe0 (67 B)
QAngle CPlayerInfo::GetAbsAngles() {
    return m_pParent->m_pGameSceneNode->GetAbsAngles();
}
