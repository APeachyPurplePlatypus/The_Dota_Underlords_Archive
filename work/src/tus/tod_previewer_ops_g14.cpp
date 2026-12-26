// src: disasm server.dll:0x3be310 / client.dll:0x27d920 (31 B x2),
//             server.dll:0x3be350 / client.dll:0x27d960 (54 B x2),
//             server.dll:0x3be390 / client.dll:0x27d9a0 (54 B x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/tod_previewer_ops_g14.h"

void CEnvTimeOfDayPreviewerOps::ResetPreviewer() { // src: server.dll:0x3be310, client.dll:0x27d920 (31 B x2)
    ResetTimeOfDayStaticBlock(&m_Static);
    OnPreviewerResetComplete();
}

void* CEnvTimeOfDayPreviewerOps::LookupDynamicKey(void* pArg) { // src: server.dll:0x3be350, client.dll:0x27d960 (54 B x2)
    void* pOut = nullptr;
    QueryTimeOfDayDynamicEntry(&pOut, nullptr, &m_DynKeys, &m_DynVals, pArg);
    return pOut;
}

void* CEnvTimeOfDayPreviewerOps::LookupDynamicValue(void* pArg) { // src: server.dll:0x3be390, client.dll:0x27d9a0 (54 B x2)
    void* pOut = nullptr;
    QueryTimeOfDayDynamicEntry(nullptr, &pOut, &m_DynKeys, &m_DynVals, pArg);
    return pOut;
}
