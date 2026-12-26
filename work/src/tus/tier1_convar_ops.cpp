// src: public/tier1/convar.h, tier1/convar.cpp
//      host.dll:0x2a29a0..0x2a2ac4 (ConVar::ChangeStringValue, 292B x3);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 Translation Unit: tier1/convar.cpp ChangeStringValue.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_convar_ops.h"

void CConVarOps::ChangeStringValue(const char* pTempVal, float flOldValue) { // src: host.dll:0x2a29a0 (292B x3)
    int nOldLen = m_Value.m_StringLength;
    uintptr_t pRaw = reinterpret_cast<uintptr_t>(_alloca(static_cast<size_t>((nOldLen + 31) & ~15)));
    char* pszOldValue = reinterpret_cast<char*>((pRaw + 16) & ~static_cast<uintptr_t>(15));
    memcpy(pszOldValue, m_Value.m_pszString, static_cast<size_t>(nOldLen));

    int nLen = static_cast<int>(strlen(pTempVal)) + 1;
    if (nLen > m_Value.m_StringLength) {
        if (m_Value.m_pszString) {
            delete[] m_Value.m_pszString;
        }
        m_Value.m_pszString = new char[nLen];
        m_Value.m_StringLength = nLen;
    }
    memcpy(m_Value.m_pszString, pTempVal, nLen);

    for (int i = 0; i < m_fnChangeCallbacks.Count(); ++i) {
        m_fnChangeCallbacks[i](static_cast<IConVarOpsBase*>(this), pszOldValue, flOldValue);
    }

    if (g_pCVarOps) {
        g_pCVarOps->CallGlobalChangeCallbacks(this, pszOldValue, flOldValue);
    }
}
