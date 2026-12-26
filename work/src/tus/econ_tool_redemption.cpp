// src: RTTI (.?AVCEconTool_ItemRedemption@@, .?AVIEconTool@@ via econ_dynamic_recipe.h);
//      str ("usage", "redemption", "");
//      disasm server.dll:0x99cd00 / client.dll:0x8de590 (315 B x2, inline jle magic-static guard).
// Reconstructed Source 2 CEconTool_ItemRedemption::BInitFromKV.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/econ_tool_redemption.h"

// server.dll:0x99cd00 / client.dll:0x8de590 (315 B x2)
bool CEconTool_ItemRedemption::BInitFromKV(CEconToolKeyValues* pKV, CEconToolErrorVec* pVecErrors) {
    if (!EconTool_BaseInitFromKV(this, pKV, pVecErrors)) {
        return false;
    }
    m_sRedemption.Clear();
    static CEconToolSymId symUsage("usage");
    CEconToolKeyValues* pUsage = pKV->FindKey(symUsage.m_Id);
    if (pUsage) {
        const char* pszRedemption = pUsage->GetString("redemption", "", nullptr, nullptr);
        m_sRedemption.Set(pszRedemption);
    }
    return (!pVecErrors || pVecErrors->m_Size == 0);
}
