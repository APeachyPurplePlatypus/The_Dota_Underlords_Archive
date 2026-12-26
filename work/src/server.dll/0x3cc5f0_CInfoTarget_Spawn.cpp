// src: RTTI CInfoTarget / CInfoParticleTarget; str "Warning! Can't specify mins/maxs for point entities! (%s)\n"
// Point-entity Spawn (mins/maxs keys rejected), then EFL_FORCE_CHECK_TRANSMIT (0x80) and a transmit-state refresh.
// CInfoTarget only does it for spawnflag 1. Same shape as work/src/server.dll/0x874fc0_CLightGlow.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w219_info_target.h"

// src: server.dll:0x1298bdc; name from the Source SDK DispatchUpdateTransmitState depth counter. Declared
// file-static here, as in work/src/server.dll/0x874fc0_CLightGlow.cpp and 0x86eaf0_CInfoIntermission.cpp: shipped it
// is one global shared by every Spawn that refreshes transmit state, and the vtable load is scheduled ahead of the
// increment, which an extern counter does not give without whole-program alias information.
static int32_t g_nInsideDispatchUpdateTransmitState;

// server.dll:0x3cc5f0 (236 B)
void CInfoTarget::Spawn(CEntityKeyValues* pKV) {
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
    if (m_spawnflags & 1) {
        m_iEFlags |= 0x80;
        if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
            ++g_nInsideDispatchUpdateTransmitState;
            UpdateTransmitState();
            --g_nInsideDispatchUpdateTransmitState;
        }
    }
}

// server.dll:0x3cc9d0 (227 B)
void CInfoParticleTarget::Spawn(CEntityKeyValues* pKV) {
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
    m_iEFlags |= 0x80;
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++g_nInsideDispatchUpdateTransmitState;
        UpdateTransmitState();
        --g_nInsideDispatchUpdateTransmitState;
    }
}
