// src: RTTI .?AVCBaseToggle@@ slot 163; Source SDK game/server/subs.cpp CBaseToggle::IsLockedByMaster.
#include "source2/server_trigger.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_util_master.h"

// server.dll:0x969fa0 (264 B)
bool CBaseToggle::IsLockedByMaster() {
    if (m_sMaster.m_pString && !UTIL_IsMasterTriggered(m_sMaster, EntityInstanceFromHandle(g_pEntityList, m_hActivator)))
        return true;
    return false;
}
