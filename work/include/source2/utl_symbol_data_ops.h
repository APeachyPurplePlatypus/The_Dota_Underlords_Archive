#pragma once
// src: RTTI (.?AVCUtlSymbolDataOps@@ in server.dll & client.dll);
//      sym ?AddString@CUtlSymbolTable@@QEAA?AUCUtlSymbol@@PEBD@Z;
//      disasm server.dll:0x75b9b0 & client.dll:0x736480 (112 B x2 = 224 B, exact-refs).
// Canonical Source 2 CUtlSymbolDataOps header (reads frozen tier1/utlsymbol.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "tier1/utlsymbol.h"

struct IUtlSymbolRestore {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual int ReadShort(); // slot 12 (+0x60)
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void ReadString(char* pBuf, int nBufSize, int nLen); // slot 37 (+0x128)
};

struct UtlSymbolFieldInfo_t {
    CUtlSymbol* m_pField; // +0x00
};

class CUtlSymbolDataOps {
public:
    CUtlSymbolTable* m_pTable; // +0x08

    virtual void Restore(const UtlSymbolFieldInfo_t& fieldInfo, IUtlSymbolRestore* pRestore); // src: server.dll:0x75b9b0, client.dll:0x736480
};
static_assert(offsetof(CUtlSymbolDataOps, m_pTable) == 0x08, "CUtlSymbolDataOps::m_pTable offset");
