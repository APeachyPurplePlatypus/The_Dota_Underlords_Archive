// src: RTTI (.?AVCPVSManager@@ in server.dll, COL off=0x0);
//      reads work/include/source2/server_pvs_manager.h & server_entities.h read-only.
// Reconstructed Source 2 server CPVSManager methods (5 RVAs / 378 B):
//   InvalidateAllEntityPVS (0x92b6e0, 61 B), AddOriginToPVS (0x92b780, 78 B),
//   GetPVSInfoForCluster (0x92b870, 87 B), CheckBoxInPVS (0x92b910, 68 B),
//   GetPVSForCluster (0x92b9d0, 84 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_pvs_manager.h"

// server.dll:0x92b6e0 (61 B)
void CPVSManager::InvalidateAllEntityPVS() {
    CPVSEntityIterator iter(nullptr, nullptr);
    for (CBaseEntity* pEnt = iter.First(); pEnt != nullptr; pEnt = iter.Next()) {
        pEnt->m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60u;
    }
}

// server.dll:0x92b780 (78 B)
bool CPVSManager::AddOriginToPVS(
    uint32_t nWorldId,
    const Vector* pOrigin,
    int32_t nCluster,
    void* pArg3,
    void* pArg4) {
    IPVS* pPVS = GetPVS(nWorldId);
    if (pPVS) {
        return pPVS->AddOriginToPVS(pOrigin, nCluster, pArg3, pArg4);
    }
    return false;
}

// server.dll:0x92b870 (87 B)
bool CPVSManager::GetPVSInfoForCluster(uint32_t nWorldId, int32_t nCluster, vis_info_t* pOutPVS) {
    IPVS* pPVS = GetPVS(nWorldId);
    if (pPVS) {
        *pOutPVS = pPVS->GetPVSInfoForCluster(nCluster, 0);
        return true;
    }
    return false;
}

// server.dll:0x92b910 (68 B)
bool CPVSManager::CheckBoxInPVS(uint32_t nWorldId, const Vector& mins, const Vector& maxs, const vis_info_t& pvs) {
    IPVS* pPVS = GetPVS(nWorldId);
    if (pPVS) {
        return pPVS->CheckBoxInPVS(mins, maxs, pvs);
    }
    return false;
}

// server.dll:0x92b9d0 (84 B)
void CPVSManager::GetPVSForCluster(uint32_t nWorldId, int32_t nCluster, void* pDest, int32_t nSize) {
    IPVS* pPVS = GetPVS(nWorldId);
    if (pPVS) {
        pPVS->GetPVSForCluster(nCluster, pDest, nSize);
    } else {
        memset(pDest, 0xFF, static_cast<size_t>(nSize));
    }
}
