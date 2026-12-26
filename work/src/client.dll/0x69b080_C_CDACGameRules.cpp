// src: RTTI (.?AVC_CDACGameRules@@ in client.dll:0x69b350, 0x893e00)
// Reconstructed C_CDACGameRules methods: OnServerInfoKeyValues, IsDamageFlag.

#include "../../include/source2/client_cdac_gamerules.h"

void C_CDACGameRules::OnServerInfoKeyValues(CDacServerInfoKVMsg* const* ppMsg) {
    CDacServerInfoKVMsg* pMsg = *ppMsg;
    CDacGameRulesKV* pKV = pMsg->m_pCachedKV;
    if (!pKV) {
        CDacGameRulesUtlBuf buf(0, 0, 0);
        const CDacProtoStringView* pStr = pMsg->m_pData;
        buf.Put(pStr->data(), static_cast<int32_t>(pStr->m_nSize));
        pKV = new CDacGameRulesKV("Base_CmdKeyValues");
        pMsg->m_pCachedKV = pKV;
        pKV->ReadAsBinary(&buf);
        pKV = pMsg->m_pCachedKV;
    }
    m_bIsDashboard = pKV->GetInt("dac_dashboard", 1) != 0;
    m_bIsTutorial = pKV->GetInt("tutorial", 0) != 0;
}

bool C_CDACGameRules::IsDamageFlag(uint32_t nBits) {
    return (nBits & (GetBaseDamageFlags() | 0x01804829u)) != 0;
}
