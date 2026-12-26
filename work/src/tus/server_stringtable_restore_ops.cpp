// src: RTTI (.?AVCStringTableSaveRestoreOps@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x849a30 (CStringTableSaveRestoreOps::Restore, 177 B, exact-refs).
// Reconstructed Source 2 Translation Unit: server CStringTableSaveRestoreOps::Restore
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include <malloc.h>

#include "source2/server_stringtable_restore_ops.h"

void CStringTableRestoreOps::Restore(const SaveRestoreFieldInfo_ST& fieldInfo, IRestoreStringTable* pRestore) { // src: server.dll:0x849a30 (177 B)
    int32_t* pField = fieldInfo.m_pField;
    int32_t nLen = pRestore->ReadInt();
    union {
        void* p;
        size_t u;
    } alloc;
    alloc.p = _alloca((nLen + 31) & ~15);
    alloc.u = (alloc.u + 16) & ~15;
    char* pBuf = static_cast<char*>(alloc.p);
    pRestore->ReadString(pBuf, nLen, nLen);
    INetworkStringTableRestore* pTable = static_cast<INetworkStringTableRestore*>(static_cast<void*>(m_pStringTable));
    *pField = pTable->AddString(true, pBuf, -1, nullptr);
}
