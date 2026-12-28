// Vectors whose elements own a vector of their own
// src: server.dll:0xb1cf60, client.dll:0xa4b320 (destructor)
//      server.dll:0xb28d90, client.dll:0xa569c0 (InsertMultipleBefore, 6 chunks, 350 B x2)
#include "source2/tier1/utlvector.h"

// guess: element of the vector at the start of the 0xe8-byte object that server.dll:0xb2ec24 deletes; its size (0x38) and
// the vector in front show in the code, the names and types do not
struct VectorWithTail_t {
    VectorWithTail_t() : m_nValue18(0), m_nValue20(0), m_nValue28(0), m_nValue30(0) {}

    CUtlVector<int> m_vecValues; // +0x00
    uint64_t m_nValue18;
    uint64_t m_nValue20;
    uint64_t m_nValue28;
    uint64_t m_nValue30;
};
static_assert(sizeof(VectorWithTail_t) == 0x38, "VectorWithTail_t size");

template CUtlVector<VectorWithTail_t>::~CUtlVector();
template int CUtlVector<VectorWithTail_t>::InsertMultipleBefore(int, int);
