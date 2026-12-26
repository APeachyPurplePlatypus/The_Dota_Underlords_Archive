// src: RTTI (.?AVCStringTableSaveRestoreOps@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8499b0 (124 B).
// Reconstructed Source 2 server CStringTableSaveRestoreOps method (1 RVA / 124 B):
//   Save (0x8499b0, 124 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include <string.h>
#include "../../include/source2/server_stringtable_saverestore_ops.h"

// server.dll:0x8499b0 (124 B)
void CStringTableSaveRestoreOps::Save(const SaveRestoreFieldInfo_ST& fieldInfo, ISaveStringTable* pSave) {
    int32_t nStringIdx = *fieldInfo.m_pField;
    const char* pszString = m_pStringTable->GetString(nStringIdx, nullptr);
    int32_t nLen = static_cast<int32_t>(strlen(pszString)) + 1;
    pSave->WriteInt(&nLen, 1);
    pSave->WriteString(fieldInfo.m_pTypeDesc->m_pszName, pszString);
}
