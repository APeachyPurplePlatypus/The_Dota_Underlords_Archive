// src: public/tier1/utlsymbol.h / saverestore (CUtlSymbolDataOps::Save, 78 B x2);
//      server.dll:0x75b960, client.dll:0x736430.
#include "source2/tier1/utl_symbol_save_ops.h"

void CUtlSymbolSaveDataOps::Save(const UtlSymbolSaveFieldInfo_t& fieldInfo, IUtlSymbolSave* pSave) {
    CUtlSymbol sym = *fieldInfo.m_pField;
    const char* pszStr = static_cast<const CUtlSymbolTableReadable*>(m_pTable)->String(sym);
    pSave->WriteString(fieldInfo.m_pTypeDesc->m_pszFieldName, pszStr);
}
