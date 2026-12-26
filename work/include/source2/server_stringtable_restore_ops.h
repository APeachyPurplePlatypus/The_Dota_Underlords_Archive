#pragma once
// src: RTTI (.?AVCStringTableSaveRestoreOps@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x849a30 (CStringTableSaveRestoreOps::Restore, 177 B, exact-refs).
// Standalone Source 2 server CStringTableSaveRestoreOps::Restore header
// (reads frozen source2/server_stringtable_saverestore_ops.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/server_stringtable_saverestore_ops.h"

class INetworkStringTableRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual int32_t AddString(bool bIsServer, const char* pszVal, int32_t nLen, const void* pUserData); // slot 7 (+0x38)
};

class IRestoreStringTable {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual int32_t ReadInt(); // slot 17 (+0x88)
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36();
    virtual void ReadString(char* pBuf, int32_t nMaxLen, int32_t nReadLen); // slot 37 (+0x128)
};

class CStringTableRestoreOps : public CStringTableSaveRestoreOps {
public:
    virtual void Restore(const SaveRestoreFieldInfo_ST& fieldInfo, IRestoreStringTable* pRestore); // src: server.dll:0x849a30 (177 B)
};
