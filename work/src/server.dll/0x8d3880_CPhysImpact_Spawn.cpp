// src: RTTI CPhysImpact (server.dll); str "Warning! Can't specify mins/maxs for point entities! (%s)\n"
//      imp (tier0.dll!Warning); same prologue as CEnvTilt::Spawn (0x833df0)
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w143_phys_impact.h"

// server.dll:0x8d3880
void CPhysImpact::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        PhysImpactDetail::EntityKVRemoveKey(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        PhysImpactDetail::EntityKVRemoveKey(pKV, 0x158de25fu);
    }
    PhysImpactDetail::BaseEntitySpawn(this, pKV);
    PhysImpactDetail::EntitySetMoveType(this, 0, 0);
    if (m_distance == 0.0f) {
        m_distance = 256.0f;
    }
}
