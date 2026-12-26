#pragma once
// src: disasm (client.dll:0x2d2930, 0x6b1e70)
// Client CUtlVector AppendDefaultRecord and indirect AddToTail helpers
// (reads frozen tier1/utlvector.h 100% read-only; 0 filler arrays, 0 pad virtuals, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

struct ClientVecRecord12_t {
    int32_t m_nKind;
    int32_t m_nFlags;
    int32_t m_nParentIndex;

    ClientVecRecord12_t() : m_nKind(0), m_nParentIndex(-1) {}
};
static_assert(sizeof(ClientVecRecord12_t) == 0x0c, "ClientVecRecord12_t size");

class CClientRecord12Vector : public CUtlVector<ClientVecRecord12_t> {
public:
    ClientVecRecord12_t* AppendDefaultRecord(); // src: client.dll:0x2d2930 (ch=5, 242 B)
};

class CClientIndirectPtrVecOwner {
public:
    virtual ~CClientIndirectPtrVecOwner();
    void AppendFromIndirectRef(void* pUnused, void* const* ppItem); // src: client.dll:0x6b1e70 (ch=5, 226 B)

    CUtlVector<void*>* m_pTargetVector;
};
static_assert(offsetof(CClientIndirectPtrVecOwner, m_pTargetVector) == 0x08,
              "CClientIndirectPtrVecOwner::m_pTargetVector offset");
