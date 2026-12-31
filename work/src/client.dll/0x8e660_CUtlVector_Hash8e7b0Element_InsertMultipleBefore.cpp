// src: client.dll:0x8e660 out-of-line CUtlVector<Hash8e7b0Element_t>::InsertMultipleBefore(int, int) instantiation
//      (32-byte elements: shl 5 shifts, memmove shift-right, zero-fill construct loop). Element type from the
//      sibling CUtlHash ctor file work/src/client.dll/0x8e7b0_CUtlHash_ctor.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier1/utlvector.h"

struct Hash8e7b0Element_t {
    Hash8e7b0Element_t() : m_pReserved08(nullptr), m_pReserved10(nullptr) {}
    uint64_t m_nReserved00;
    void* m_pReserved08;
    void* m_pReserved10;
    uint64_t m_nReserved18;
};

// client.dll:0x8e660
template int CUtlVector<Hash8e7b0Element_t>::InsertMultipleBefore(int, int);
