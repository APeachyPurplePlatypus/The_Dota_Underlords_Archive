// src: RTTI CLogicGameEventListener (vtable slot 7 override); schema m_bEnabled (+0x488), m_bStartEnabled (+0x489);
//      str "Warning! Can't specify mins/maxs for point entities! (%s)\n"
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// Same point-entity key check as CMultiLightProxy::Spawn (0x3d0140); m_bEnabled is a CNetworkVar
// (work/src/server.dll/include/networkvar.h).
#include "include/CLogicGameEventListener_nv.h"

// server.dll:0x8775e0 (229 B)
void CLogicGameEventListener::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        FUN_00b38390(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        FUN_00b38390(pKV, 0x158de25fu);
    }
    CBaseEntity::Spawn(pKV);
    m_bEnabled = m_bStartEnabled;
}
