// src: RTTI CMathRemap; str "Warning! Can't specify mins/maxs for point entities! (%s)\n"
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w142_math_remap.h"

// server.dll:0x880a30
void CMathRemap::Spawn(CEntityKeyValues* pKV) {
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
    if (m_flInMin == m_flInMax) {
        m_flInMin = 0.0f;
        m_flInMax = 1.0f;
    } else if (m_flInMin > m_flInMax) {
        float flTemp = m_flInMin;
        m_flInMin = m_flInMax;
        m_flInMax = flTemp;
    }
    m_bEnabled = true;
}
