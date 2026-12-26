// game/shared/econ/econ_item_tools.cpp
// src: RTTI (.?AVCEconTool_BackpackExpander@@, .?AVIEconTool@@);
//      str "usage", "backpack_slots";
//      disasm server.dll:0x99c830 / client.dll:0x8de0c0 (217 B x2, cross-DLL twins).
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast
// /Iwork/include /Iwork/include/source2) so MSVC schedules `mov dword ptr [rdi+0x48], 0` after the TLS
// static-init offset load `mov edx, 0x18` (server.dll:0x99c864..0x99c870 / client.dll:0x8de0f4..0x8de100).
#include "source2/econ_item_tools.h"
#include "source2/tier1/keyvalues.h"

// src: RTTI (.?AVCEconTool_BackpackExpander@@), str "usage", "backpack_slots";
//      server.dll:0x99c830 / client.dll:0x8de0c0 (217 B x2).
bool CEconTool_BackpackExpander::BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) {
    if (!IEconTool::BInitFromKV(pKVDef, pVecErrors))
        return false;

    m_iBackpackSlots = 0;
    static CKeyValuesSymbol s_symUsage("usage");
    KeyValues* pUsageKV = pKVDef->FindKey(s_symUsage);
    if (pUsageKV) {
        m_iBackpackSlots = pUsageKV->GetInt("backpack_slots", 0);
    }

    SCHEMA_INIT_SUCCESS();
}
