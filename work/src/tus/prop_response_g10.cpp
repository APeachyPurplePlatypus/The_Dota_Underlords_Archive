// src: RTTI (.?AVCPropData@@, .?AV?$CGameSystemStaticFactory@VCDefaultResponseSystem@@VIResponseSystem@@@@);
//      server.dll:0x6e4510 (81 B) / 0x71c400 (44 B),
//      client.dll:0x5d8440 (81 B) / 0x60bd80 (44 B).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/prop_response_g10.h"

void CPropData::Shutdown() { // src: server.dll:0x6e4510, client.dll:0x5d8440 (81 B x2)
    if (m_pKV) {
        delete m_pKV;
    }
    m_pKV = nullptr;
}

template <>
void CGameSystemStaticFactory<CDefaultResponseSystem, IResponseSystem>::DestroyGameSystem() { // src: server.dll:0x71c400, client.dll:0x60bd80 (44 B x2)
    IResponseSystem* pDef = g_pResponseSystemHost->GetDefaultResponseSystem();
    IResponseSystem* pSys = m_pStaticSystem;
    g_pResponseSystem = pDef;
    pSys->Destroy();
}
