// src: RTTI CMathColorBlend (class tag of server.dll:0x881070); str "Warning! Can't specify mins/maxs for point entities! (%s)\n";
//      Source SDK logicentities.cpp CMathColorBlend::Spawn (order the input range; an empty range becomes 0..1)
// The mins/maxs key check is the same block as the recorded CMessage::Spawn (0x82eaa0_CMessage.cpp).
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w167_math_color_blend.h"

// server.dll:0x881070
void CMathColorBlend::Spawn(CEntityKeyValues* pKV) {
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

    // Make sure max and min are ordered properly or clamp won't work.
    if (m_flInMin == m_flInMax) {
        m_flInMin = 0.0f;
        m_flInMax = 1.0f;
    } else if (m_flInMin > m_flInMax) {
        float flTemp = m_flInMin;
        m_flInMin = m_flInMax;
        m_flInMax = flTemp;
    }
}
