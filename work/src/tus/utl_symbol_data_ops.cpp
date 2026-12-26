// src: RTTI (CUtlSymbolDataOps::Restore 2-DLL open pair = 224 B, exact-refs:
//            server.dll:0x75b9b0 & client.dll:0x736480).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

#include "source2/utl_symbol_data_ops.h"

void CUtlSymbolDataOps::Restore(const UtlSymbolFieldInfo_t& fieldInfo, IUtlSymbolRestore* pRestore) {
    CUtlSymbol* pSym = fieldInfo.m_pField;
    char szBuf[1024];
    int nLen = pRestore->ReadShort();
    pRestore->ReadString(szBuf, sizeof(szBuf), nLen);
    *pSym = m_pTable->AddString(szBuf);
}
