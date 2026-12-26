#pragma once
// src: RTTI (.?AVCUtlSymbolDataOps@@ in server.dll & client.dll);
//      disasm server.dll:0x75b960 (78 B), client.dll:0x736430 (78 B).
// Reconstructed Source 2 header: tier1/utl_symbol_save_ops.h
// (reads frozen utl_symbol_data_ops.h read-only).

#include "../utl_symbol_data_ops.h"

struct UtlSymbolTypeDesc_t {
    void* m_pReserved;
    const char* m_pszFieldName;
};

struct UtlSymbolSaveFieldInfo_t {
    const CUtlSymbol* m_pField;
    void* m_pOwner;
    const UtlSymbolTypeDesc_t* m_pTypeDesc;
};

struct IUtlSymbolSave {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void WriteString(const char* pName, const char* pStr); // slot 30 (+0xf0)
};

class CUtlSymbolTableReadable : public CUtlSymbolTable {
public:
    const char* String(const CUtlSymbol& id) const;
};

class CUtlSymbolSaveDataOps : public CUtlSymbolDataOps {
public:
    virtual void Save(const UtlSymbolSaveFieldInfo_t& fieldInfo, IUtlSymbolSave* pSave); // src: server.dll:0x75b960, client.dll:0x736430 (78 B x2)
};
