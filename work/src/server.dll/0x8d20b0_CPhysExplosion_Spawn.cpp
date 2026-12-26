// src: RTTI CPhysExplosion; str "Warning! Can't specify mins/maxs for point entities! (%s)\n"
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w142_phys_explosion.h"

// server.dll:0x8d20b0
void CPhysExplosion::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_MultiLightProxyRemoveKey(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_MultiLightProxyRemoveKey(pKV, 0x158de25fu);
    }
    CBaseEntity::Spawn(pKV);
    if (m_flPushScale == 0.0f)
        m_flPushScale = 1.0f;
    FuncWallToggleDetail::EntitySetMoveType(this, 0, 0);
}
