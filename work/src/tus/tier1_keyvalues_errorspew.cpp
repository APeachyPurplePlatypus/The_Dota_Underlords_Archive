// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      host.dll:0x2a0050..0x2a0198 (CKeyValuesErrorSpew::ReportError, 328B x3, 3 chunks);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 Translation Unit: CKeyValuesErrorSpew::ReportError.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_keyvalues_errorspew.h"

void CKeyValuesErrorSpew::ReportError(const char* pszError) { // src: host.dll:0x2a0050 (328B x3, 3 chunks)
    m_pSink->SpewError(CKVErrorFmtStr("KeyValues Error: %s in file %s\n", pszError, m_pszFileName).Access());

    for (int i = 0; i < m_nMaxDepth; ++i) {
        if (i < 64 && m_aKeySymbols[i].m_Value != 0xFFFFFFu) {
            if (i < m_nCurDepth) {
                m_pSink->SpewError(CKVErrorFmtStr("%s, ", KeyValuesSystem()->GetStringForSymbol(m_aKeySymbols[i])).Access());
            } else {
                m_pSink->SpewError(CKVErrorFmtStr("(*%s*), ", KeyValuesSystem()->GetStringForSymbol(m_aKeySymbols[i])).Access());
            }
        }
    }

    m_pSink->SpewError("\n");
    m_bHasError = true;
}
