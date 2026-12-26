// src: RTTI (.?AVCEconTool_SocketHammer@@ in client.dll:0x8de8a0)
// Reconstructed CEconTool_SocketHammer::BInitFromKV.

#include "../../include/source2/client_econ_tool_socket_hammer.h"

bool CEconTool_SocketHammer::BInitFromKV(CSocketHammerKV* pKV, CSocketHammerErrorVec* pErrors) {
    if (!BInitFromKVBase(pKV, pErrors)) {
        return false;
    }
    static CSocketHammerKVSymbol s_symUsage("usage");
    CSocketHammerKV* pUsage = pKV->FindKey(s_symUsage.m_nId);
    if (pUsage) {
        m_bSafe = (pUsage->GetInt("safe", 0) != 0);
    } else {
        m_bSafe = false;
    }
    return !pErrors || pErrors->m_nCount == 0;
}
