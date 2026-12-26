// src: str "Cannot save KV3 text to a non-text buffer!";
//      verified against server.dll:0xb26cd0, 0xb4e0f0, 0xb50990, 0xb69ad0, 0xbd9a80 &
//                       client.dll:0xa547c0.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include "source2/engine_entity_kv_p25.h"

// 1. CEntitySystemTreeOps::AllocSymbolLocal (server:0xb26cd0 / client:0xa547c0, 86 B x2)
CUtlSymbolLarge* CEntitySystemTreeOps::AllocSymbolLocal(CUtlSymbolLarge* pOut, const char* pszStr) {
    if (pszStr && pszStr[0] == '\0') {
        pOut->m_pString = nullptr;
        return pOut;
    }
    int32_t nLen = pszStr ? static_cast<int32_t>(strlen(pszStr)) : 0;
    AddEntitySymbolString(&m_SymbolTable, pOut, pszStr, nLen);
    return pOut;
}

// 4. SaveKV3TextChecked (server:0xb69ad0, 53 B)
bool SaveKV3TextChecked(const void* pKV3, GCSDK::CUtlStringUnit* pErrOut, CUtlBuffer* pBuf) {
    if ((pBuf->m_nFlags & CUtlBuffer::TEXT_BUFFER) == 0) {
        if (pErrOut) {
            *pErrOut = "Cannot save KV3 text to a non-text buffer!";
        }
        return false;
    }
    return SaveKV3TextImpl(pKV3, pErrOut, pBuf, 0);
}

// 5. CKVSymbolHandle::GetString (server:0xbd9a80, 57 B)
const char* CKVSymbolHandle::GetString() const {
    if (m_nSymbol != 0xFFFFu) {
        uint16_t nSym = m_nSymbol;
        return LookupKVSymbolString(&g_KVSymbolTable, &nSym);
    }
    return "";
}
