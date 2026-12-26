// src: RTTI (.?AVCParticleCombined@@, .?AVCActivityModifier@@);
//      str `"order"`, `"ALL"`, `"gesture"`;
//      server.dll:0x9d8380 (37 B) / 0x99a3e0 (145 B),
//      client.dll:0x8daca0 (37 B) / 0x8e6990 (145 B).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/asset_modifiers_g10.h"

void CParticleCombined::Parse() { // src: server.dll:0x9d8380, client.dll:0x8daca0 (37 B x2)
    m_nOrder = m_pKV->GetInt("order", 0);
}

void CActivityModifier::Parse() { // src: server.dll:0x99a3e0, client.dll:0x8e6990 (145 B x2)
    m_nActivityId = -1;
    m_nActivityId = LookupActivityIndex(m_sActivity);
    m_bAll = (V_stricmp_fast(m_sActivity.Get(), "ALL") == 0);
    m_bGesture = (m_pKV->GetInt("gesture", 0) != 0);
}
