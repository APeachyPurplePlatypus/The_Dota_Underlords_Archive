#pragma once
// src: RTTI (.?AVCStringTableSaveRestoreOps@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8499b0 (124 B).
// Standalone Source 2 server CStringTableSaveRestoreOps header.

#include <stddef.h>
#include <stdint.h>

class INetworkStringTableSave {
public:
    virtual void St0(); virtual void St1(); virtual void St2(); virtual void St3();
    virtual void St4(); virtual void St5(); virtual void St6(); virtual void St7();
    virtual const char* GetString(int32_t nIndex, void* pUserData); // slot 8 (+0x40)
};

struct CSaveFieldDescST {
    void* m_pReserved00;  // +0x00
    const char* m_pszName;// +0x08
};

struct SaveRestoreFieldInfo_ST {
    int32_t* m_pField;           // +0x00
    void* m_pOwner;              // +0x08
    CSaveFieldDescST* m_pTypeDesc;// +0x10
};

class ISaveStringTable {
public:
    virtual void Sv00(); virtual void Sv01(); virtual void Sv02(); virtual void Sv03();
    virtual void Sv04(); virtual void Sv05(); virtual void Sv06(); virtual void Sv07();
    virtual void Sv08(); virtual void Sv09(); virtual void Sv10(); virtual void Sv11();
    virtual void Sv12();
    virtual void WriteInt(const int32_t* pValue, int32_t nCount); // slot 13 (+0x68)
    virtual void Sv14(); virtual void Sv15(); virtual void Sv16(); virtual void Sv17();
    virtual void Sv18(); virtual void Sv19(); virtual void Sv20(); virtual void Sv21();
    virtual void Sv22(); virtual void Sv23(); virtual void Sv24(); virtual void Sv25();
    virtual void Sv26(); virtual void Sv27(); virtual void Sv28(); virtual void Sv29();
    virtual void WriteString(const char* pszName, const char* pszValue); // slot 30 (+0xf0)
};

// ---- CStringTableSaveRestoreOps (server.dll:0x8499b0) ----
class CStringTableSaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_ST& fieldInfo, ISaveStringTable* pSave); // server.dll:0x8499b0 (124 B)

    INetworkStringTableSave* m_pStringTable; // +0x08
};
static_assert(offsetof(CStringTableSaveRestoreOps, m_pStringTable) == 0x08, "CStringTableSaveRestoreOps::m_pStringTable");
