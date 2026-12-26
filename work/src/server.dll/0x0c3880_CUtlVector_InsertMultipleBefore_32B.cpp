// src: public Source SDK tier1/utlvector.h CUtlVector<T, A>::InsertMultipleBefore(int elem, int num),
//      out-of-line instantiation for a 32-byte { int32_t m_nKey; CUtlVector<void*> m_vecValues; } entry
//      (server.dll:0x0c3880, 354 B, 6 chained chunks, called by server.dll:0x0c3780).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1_containers.h"

// src: guess - 32-byte keyed-vector bucket element for CUtlVector instantiation server.dll:0x0c3880
struct CKeyedPtrVectorEntry {
    int32_t m_nKey;                  // +0x00 (initialized to -1)
    CUtlVector<void*> m_vecValues;   // +0x08..+0x20

    CKeyedPtrVectorEntry() : m_nKey(-1) {}
};
static_assert(sizeof(CKeyedPtrVectorEntry) == 0x20, "CKeyedPtrVectorEntry size");

template int CUtlVector<CKeyedPtrVectorEntry, CUtlMemory<CKeyedPtrVectorEntry, int> >::InsertMultipleBefore(int, int);
