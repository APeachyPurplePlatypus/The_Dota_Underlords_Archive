// src: RTTI CEconTool_SocketHammer, CEconTool_SocketChisel; str "usage", "safe", "sockets".
// CEconTool_SocketHammer::BInitFromKV  server.dll:0x99d010 / client.dll:0x8de8a0 (215 B)
// CEconTool_SocketChisel::BInitFromKV  server.dll:0x99d0f0 / client.dll:0x8de980 (425 B, 5 chunks)
// Recipe: game area, 14.29 (30133) valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/include/source2
//         /Iwork/src/server.dll/include
#include "source2/econ_item_tools.h"
#include "i13_econ_keyvalues.h"

bool CEconTool_SocketHammer::BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) {
    if (!IEconTool::BInitFromKV(pKVDef, pVecErrors))
        return false;

    static CKeyValuesSymbol s_symUsage("usage");
    KeyValues* pUsageKV = pKVDef->FindKey(s_symUsage);
    m_bSafe = pUsageKV ? pUsageKV->GetBool("safe") : false;

    SCHEMA_INIT_SUCCESS();
}

bool CEconTool_SocketChisel::BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) {
    if (!IEconTool::BInitFromKV(pKVDef, pVecErrors))
        return false;

    static CKeyValuesSymbol s_symSockets("sockets");
    FOR_EACH_SUBKEY(pKVDef->FindKey(s_symSockets), pSocketKV) {
        m_vecSockets.AddToTail(pSocketKV->GetInt());
    }

    SCHEMA_INIT_SUCCESS();
}
