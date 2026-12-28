// src: RTTI (.?AVCNavPathCostCore@@ in server.dll, vtable 0xfac770 slot 0);
//      disasm (server.dll:0x9de9d0, 138 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/navlib_volumes.h"
#include "source2/nav_path_cost_core_g14.h"

// server.dll:0x9de9d0 (138 B)
bool CNavPathCostCore::CanTraverse(const CNavArea* pArea, const CNavArea* pFromArea, const NavConnection_t* pConnection) {
    if (IsAreaBlocked(pArea)) {
        return false;
    }
    if (pConnection && pConnection->m_bBlocked) {
        return false;
    }
    if (m_nAvoidAttributes != 0 && pArea->HasAttributes(m_nAvoidAttributes)) {
        return false;
    }
    if (pFromArea && m_bRequireBidirectional && !NavArea_IsConnected(pArea, pFromArea, true, 0, nullptr)) {
        return false;
    }
    return true;
}
