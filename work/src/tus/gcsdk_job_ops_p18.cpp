// src: RTTI (.?AVCJob@GCSDK@@ [vt client:0xcb3748, server:0xc705c8]);
//      imp:tier0.dll!V_snprintf; str "UnknownMsg%d", "NetMsg: %s", "NetMsg: Unknown %d".
// Reconstructed Source 2 GCSDK CJob virtual slot methods (Phase 18 Milestone 2):
//   - GetYieldDesc (client.dll:0xa8a0b0, server.dll:0xb41f40; 121 B x2)
//   - GetWaitMsgDesc (client.dll:0xa8a020, server.dll:0xb41eb0; 131 B x2)
//   - GetYieldData (client.dll:0xa8a130, server.dll:0xb41fc0; 30 B x2, exact-refs)
//   - OnNetPacket (client.dll:0xa89fd0, server.dll:0xb41e60; 73 B x2)

#include "source2/gcsdk_job_ops_p18.h"

namespace GCSDK {

const char* CJobVirtualOps::GetYieldDesc() {
    if (m_nRefCount != 2)
        return CoJob_GetYieldDesc(this);
    {
        const char* pszName;
        if (g_JobMsgNameTable.Lookup(m_ePauseReason, &pszName, 0xff)) {
            g_JobYieldDescBuf.Format("NetMsg: %s", pszName);
            return g_JobYieldDescBuf.m_szData;
        }
    }
    g_JobYieldDescBuf.Format("NetMsg: Unknown %d", m_ePauseReason);
    return g_JobYieldDescBuf.m_szData;
}

const char* CJobVirtualOps::GetWaitMsgDesc(int* pOutType, char* pBuf, int nLen) {
    if (m_nRefCount != 2)
        return nullptr;
    const char* pszName;
    if (!g_JobMsgNameTable.Lookup(m_ePauseReason, &pszName, 0xff)) {
        V_snprintf(pBuf, nLen, "UnknownMsg%d", m_ePauseReason);
        pszName = pBuf;
    }
    *pOutType = 1;
    return pszName;
}

uint64_t CJobVirtualOps::GetYieldData() {
    if (m_nRefCount != 6)
        return 0;
    return GetYieldTargetID();
}

bool CJobVirtualOps::OnNetPacket(CJobNetPacketCheck* pPkt) {
    if (!pPkt->CheckType(3))
        return false;
    JobMgr_HandleNetPacket(m_pJobMgr, pPkt);
    return true;
}

} // namespace GCSDK
