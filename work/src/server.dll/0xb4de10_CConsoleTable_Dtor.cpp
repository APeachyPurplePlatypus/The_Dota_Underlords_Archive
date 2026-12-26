// src: guess - GCSDK::CConsoleTable::~CConsoleTable destructor
//      (server.dll:0xb4de10, 338 B, 5-chunk; calls CUtlVectorEmitGroupEntry::Purge 0xb50660 and row dtor 0xb4dd30).
// Canonical recipe: gcsdk --profile valve --toolset 14.29.30148 -- /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"

struct CConsoleTableColumn {
    CUtlString m_sName;      // +0x00
    CUtlString m_sDesc;      // +0x08
    CUtlString m_sChannel;   // +0x10
    CUtlString m_sCategory;  // +0x18
    uint64_t m_nFlags;       // +0x20
    uint64_t m_nMinLevel;    // +0x28
    uint64_t m_nMaxLevel;    // +0x30
};
static_assert(sizeof(CConsoleTableColumn) == 0x38, "CConsoleTableColumn size");

struct CConsoleTableRow {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    ~CConsoleTableRow(); // src: server.dll:0xb4dd30
};
static_assert(sizeof(CConsoleTableRow) == 0x18, "CConsoleTableRow size");

struct CConsoleTableColVec {
    int32_t m_Size;
    CConsoleTableColumn* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge(); // src: server.dll:0xb50660
    ~CConsoleTableColVec() {
        Purge();
        if ((m_nGrowSize & CUtlMemory<CConsoleTableColumn>::EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(CConsoleTableColVec) == 0x18, "CConsoleTableColVec size");

class CConsoleTable {
public:
    ~CConsoleTable();

    CConsoleTableColVec m_vecColumns;      // +0x00
    CUtlVector<CConsoleTableRow*> m_vecRows; // +0x18
    CConsoleTableRow m_TotalRow;           // +0x30
    CUtlString m_sTitle;                   // +0x48
};
static_assert(offsetof(CConsoleTable, m_vecRows) == 0x18, "m_vecRows");
static_assert(offsetof(CConsoleTable, m_TotalRow) == 0x30, "m_TotalRow");
static_assert(offsetof(CConsoleTable, m_sTitle) == 0x48, "m_sTitle");

CConsoleTable::~CConsoleTable() {
    m_vecRows.PurgeAndDeleteElements();
    m_vecColumns.Purge();
}
