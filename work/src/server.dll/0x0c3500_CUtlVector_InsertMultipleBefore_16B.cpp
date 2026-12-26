// src: public Source SDK tier1/utlvector.h CUtlVector<T, A>::InsertMultipleBefore(int elem, int num),
//      out-of-line instantiation for a 16-byte element whose default ctor zeroes +0x00 (8 B) and +0x08 (4 B)
//      (server.dll:0x0c3500, called by server.dll:0x0c4470).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1_containers.h"

// src: guess - 16-byte element type for CUtlVector instantiation server.dll:0x0c3500 (called by 0x0c4470)
struct CKV3NamedEntry16 {
    uint64_t m_nKeyOrPtr; // +0x00 (zeroed by ctor)
    int32_t m_nCount;     // +0x08 (zeroed by ctor)
    int32_t m_nUninit;    // +0x0c (not written by ctor)

    CKV3NamedEntry16() : m_nKeyOrPtr(0), m_nCount(0) {}
};
static_assert(sizeof(CKV3NamedEntry16) == 0x10, "CKV3NamedEntry16 size");

template int CUtlVector<CKV3NamedEntry16, CUtlMemory<CKV3NamedEntry16, int> >::InsertMultipleBefore(int, int);
