#pragma once
// The table of data map fields printed by "cl_predictioncopy_print" (client.dll:0x326580) and by CPredictionCopyBuilder
// (client.dll:0x31af01). src: client.dll:0x31a6a0 fills it, 0x323ea0 destroys its rows.
#include "source2/predictioncopy.h"
#include "source2/tier1/utlsymbol.h"
#include "source2/tier1/utlvector.h"

// guess: names. The text table that "cl_predictioncopy_print" builds: a row of cells for each symbol.
class CPredictionFieldTable {
public:
    CPredictionFieldTable() : m_Rows(0, 32), m_Names(0, 32, true), m_nColumns(0) {}
    void AddDataMap(datamap_t* pMap); // src: client.dll:0x31a6a0

private:
    struct Cell_t {
        uint64_t m_nKey;      // +0x00 guess: name
        uint64_t m_nUnk08;    // +0x08 guess: not read by a reconstructed function
        CUtlString m_strText; // +0x10 (destroyed at client.dll:0x323f10)
    };
    static_assert(sizeof(Cell_t) == 0x18, "Cell_t size"); // client.dll:0x323ef1

    CUtlVector<CUtlVector<Cell_t> > m_Rows; // +0x00
    CUtlSymbolTable m_Names;                // +0x18
    int m_nColumns;                         // +0x98 guess: name
};

// guess: name
inline void PrintDataMapFields(datamap_t* pMap) {
    CPredictionFieldTable table;
    table.AddDataMap(pMap);
}
