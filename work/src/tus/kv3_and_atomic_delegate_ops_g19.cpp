// src: disasm server.dll:0x433bd0/client.dll:0x301860 (2 rows)
#include "include/kv3_and_atomic_delegate_ops_g19.h"

void CFloatParseDelegate::Invoke(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, const char* pszFloatStr) const {
    (void)pArg4;
    (void)pArg5;
    void (*pfnCallback)(void*, void*, void*, void*, const float*) = m_pfnCallback;
    void* pTarget = m_pTarget;
    float flValue;
    if (ParseFloatValue(pszFloatStr, &flValue)) {
        pfnCallback(pTarget, pArg1, pArg2, pArg3, &flValue);
    }
}
