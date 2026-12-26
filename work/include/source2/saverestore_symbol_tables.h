#pragma once
// src: disasm server.dll:0x726f70 / client.dll:0x6ebc80 (~CSaveModelSymbolTables, 3ch 216 B x2),
//             server.dll:0x727da0 / client.dll:0x6ec950 (CSaveContextDetail::Clear, 5ch 228 B x2);
//      layout grounded in server.dll:0x726c50 (CSaveRestoreData ctor, CGameSaveRestoreInfo +0x390..+0x528),
//             server.dll:0x727e90 (~CSaveContext, 0xf8-byte heap detail at +0x350);
//      reads frozen source2/entity2saverestore.h, source2/tier1/kv3.h, source2/tier1/utlsymbol.h read-only.
// Source 2 SaveRestore model symbol tables & CSaveContext detail state.

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/entity2saverestore.h"
#include "source2/tier1/kv3.h"
#include "source2/tier1/utlsymbol.h"

// src: server.dll:0x726f70..0x727048 (0x18-byte vector element at CSaveRestoreData + 0x3b8)
struct CSaveModelEntry {
    int64_t m_nModelId;        // +0x00 src: server.dll:0x726fa8
    CUtlStringSave m_sName;    // +0x08 src: server.dll:0x726fc4
    int64_t m_nFlags;          // +0x10 src: server.dll:0x726fd8
};
static_assert(sizeof(CSaveModelEntry) == 0x18, "CSaveModelEntry size");

// Embedded tail of CGameSaveRestoreInfo (+0x390..+0x528, CSaveRestoreData +0x3b8..+0x550).
struct CSaveModelSymbolTables {
    CUtlVectorKV3<CSaveModelEntry> m_vecModels; // +0x000 src: server.dll:0x726f9e
    CUtlSymbolTable m_SymTable0;           // +0x018 src: server.dll:0x726f95 (0xbe8da0)
    CUtlSymbolTable m_SymTable1;           // +0x098 src: server.dll:0x726f89 (0xbe8da0)
    CUtlSymbolTable m_SymTable2;           // +0x118 src: server.dll:0x726f7d (0xbe8da0)

    ~CSaveModelSymbolTables(); // server.dll:0x726f70, client.dll:0x6ebc80 (3ch, 216 B x2)
};
static_assert(offsetof(CSaveModelSymbolTables, m_SymTable0) == 0x018, "CSaveModelSymbolTables::m_SymTable0");
static_assert(offsetof(CSaveModelSymbolTables, m_SymTable1) == 0x098, "CSaveModelSymbolTables::m_SymTable1");
static_assert(offsetof(CSaveModelSymbolTables, m_SymTable2) == 0x118, "CSaveModelSymbolTables::m_SymTable2");
static_assert(sizeof(CSaveModelSymbolTables) == 0x198, "CSaveModelSymbolTables size");

// Extends frozen CUtlStringSave with out-of-line Clear() (server.dll:0xbdce80).
class CUtlStringSaveClearable : public CUtlStringSave {
public:
    void Clear(); // src: server.dll:0xbdce80
};
static_assert(sizeof(CUtlStringSaveClearable) == 0x08, "CUtlStringSaveClearable size");

// src: server.dll:0x727de6..0x727e2f (0x50-byte record inside CSaveContextDetail::m_vecRecords)
struct CSaveContextRecord {
    int64_t m_nEntityId;        // +0x00
    int64_t m_nBlockOffset;     // +0x08
    int64_t m_nBlockSize;       // +0x10
    int64_t m_nVersion;         // +0x18
    int64_t m_nFlags;           // +0x20
    int64_t m_nUserData;        // +0x28
    CUtlStringSave m_sClassName;   // +0x30 src: server.dll:0x727e16
    CUtlStringSave m_sFieldName;   // +0x38 src: server.dll:0x727e05
    CUtlStringSave m_sDescription; // +0x40 src: server.dll:0x727df4
    int64_t m_nTimestamp;       // +0x48
};
static_assert(sizeof(CSaveContextRecord) == 0x50, "CSaveContextRecord size");

// 0xf8-byte heap detail owned by CSaveContext::m_pDetail (+0x350).
// src: server.dll:0x727da0 (Clear) & server.dll:0x727eb6..0x727fb0 (~CSaveContext cleanup)
struct CSaveContextDetail {
    CUtlStringSaveClearable m_sFileName;          // +0x00 src: server.dll:0x727db3, 0x727f9b
    CUtlStringSave m_sMapName;                    // +0x08 src: server.dll:0x727f8c
    void* m_pSaveTable;                           // +0x10
    CUtlStringSave m_sLandmarkName;               // +0x18 src: server.dll:0x727f7d
    CUtlStringSave m_sComment;                    // +0x20 src: server.dll:0x727f6e
    int32_t m_nEntryCount;                        // +0x28 src: server.dll:0x727dbf
    int32_t m_nEntryAlign;                        // +0x2c
    CUtlStringSaveClearable m_sBlockName;         // +0x30 src: server.dll:0x727dbb, 0x727f5f
    CUtlStringSaveClearable m_sSectionName;       // +0x38 src: server.dll:0x727dc8, 0x727f50
    CUtlVectorKV3<CSaveContextRecord> m_vecRecords; // +0x40..+0x58 src: server.dll:0x727dd1, 0x727f47
    CUtlSymbolTable m_SymTable;              // +0x58..+0xd8 src: server.dll:0x727f3e (0xbe8da0)
    CUtlVectorKV3<int32_t> m_vecPendingIndices;   // +0xd8..+0xf0 src: server.dll:0x727ec9..0x727f3e
    int32_t m_nCurrentIndex;                      // +0xf0 src: server.dll:0x727e71
    int32_t m_nCurrentAlign;                      // +0xf4

    void Clear(); // server.dll:0x727da0, client.dll:0x6ec950 (5ch, 228 B x2)
};
static_assert(offsetof(CSaveContextDetail, m_vecRecords) == 0x40, "CSaveContextDetail::m_vecRecords");
static_assert(offsetof(CSaveContextDetail, m_SymTable) == 0x58, "CSaveContextDetail::m_SymTable");
static_assert(offsetof(CSaveContextDetail, m_vecPendingIndices) == 0xd8, "CSaveContextDetail::m_vecPendingIndices");
static_assert(offsetof(CSaveContextDetail, m_nCurrentIndex) == 0xf0, "CSaveContextDetail::m_nCurrentIndex");
static_assert(sizeof(CSaveContextDetail) == 0xf8, "CSaveContextDetail size");
