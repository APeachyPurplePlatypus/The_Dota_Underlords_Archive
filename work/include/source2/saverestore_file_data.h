#pragma once
// src: RTTI (.?AVCSaveRestoreFileData@@);
//      disasm server.dll:0x727460 (86 B, sizeof 0x38), client.dll:0x6ec010 (86 B).
// Source 2 CSaveRestoreFileData shared header.

#include <stddef.h>
#include <stdint.h>

#include "tier1/utldict.h"
#include "tier1/utlvector.h"

class CUtlBuffer;

// src: assert text of its NewNode (client.dll:0x72ec40): CUtlRBTree<CUtlMap<const char*, CUtlVector<unsigned char, ...>*, int, ...>::Node_t, ...>;
//      a null name is not found and is inserted as null = CUtlDict (client.dll:0x6ec070)
struct CSaveRestoreFileMap : public CUtlDict<CUtlVector<unsigned char>*, int> {
    void RemoveAll();       // client.dll:0x71e110 / server.dll:0x76c150, deletes the vectors
    ~CSaveRestoreFileMap(); // client.dll:0x2d3860
};
static_assert(sizeof(CSaveRestoreFileMap) == 0x30, "CSaveRestoreFileMap size");

// src: RTTI .?AVISaveRestoreFileData@@ (base of .?AVCSaveRestoreFileData@@, vtable server.dll:0xef3e50 / client.dll:0xe52318, 6 slots).
// guess: the names of the functions, from their bodies.
class __declspec(novtable) ISaveRestoreFileData {
public:
    virtual void WriteFile(const char* pszName, const unsigned char* pData, int nSize) = 0; // slot 0, server.dll:0x7274c0 / client.dll:0x6ec070
    virtual bool ReadFile(const char* pszName, CUtlBuffer& buffer) = 0;                     // slot 1, server.dll:0x7277f0 / client.dll:0x6ec3a0
    virtual bool ReadFile(const char* pszName, CUtlVector<unsigned char>& data) = 0;        // slot 2, server.dll:0x7276b0 / client.dll:0x6ec260
    virtual void RemoveAllFiles() = 0;                                                      // slot 3, server.dll:0x7278d0 / client.dll:0x6ec480
    virtual int GetCount() = 0; // slot 4, server.dll:0x951d0 guess: name
};

class CSaveRestoreFileData : public ISaveRestoreFileData {
public:
    void WriteFile(const char* pszName, const unsigned char* pData, int nSize) override;
    bool ReadFile(const char* pszName, CUtlVector<unsigned char>& data) override;
    bool ReadFile(const char* pszName, CUtlBuffer& buffer) override;
    void RemoveAllFiles() override;
    int GetCount() override;

    CSaveRestoreFileMap m_Files; // +0x08..+0x38

    CSaveRestoreFileData();
    virtual ~CSaveRestoreFileData() { // slot 5, server.dll:0x727460
        m_Files.RemoveAll();
    }
};
static_assert(sizeof(CSaveRestoreFileData) == 0x38, "CSaveRestoreFileData size");
