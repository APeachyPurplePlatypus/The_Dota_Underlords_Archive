#pragma once
// Standalone Source 2 server rr2::CResponseDB & ref-counted criterion declarations (Phase 16 Track B).
// src: RTTI (.?AVIResponseDB@rr2@@, .?AVCResponseDB@rr2@@ in server.dll:0xc7ab00 / 0xc7ab48);
//      sym (??1CUtlSymbolTable@@QEAA@XZ @ 0xbe8da0);
//      verified against server.dll:0xbd3850 (rr2::CResponseDB::Reserve, vtable slot 3 +0x18, 120 B) and
//      server.dll:0xbd38d0 (rr2::CriteriaComplexRef_t::~CriteriaComplexRef_t, 68 B, exact-refs).
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`;
//                   reads tier0_memalloc.h, tier1/utlsymbol.h, tier1/utlvector.h read-only; 0 opaque filler).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlsymbol.h"
#include "source2/tier1/utlvector.h"

namespace rr2 {

// src: server.dll:0xbd38d0 (ref-counted dynamic criterion object with atomic refcount at +0x08)
class IRefCountedCriterion {
public:
    virtual ~IRefCountedCriterion() = 0;
    virtual bool OnFinalRelease() = 0; // slot 1 (+0x08)

    // volatile: atomic _InterlockedDecrement refcount (server.dll:0xbd38e4 lock xadd [rbx+8], eax)
    volatile long m_nRefCount; // +0x08
};
static_assert(offsetof(IRefCountedCriterion, m_nRefCount) == 0x08, "IRefCountedCriterion::m_nRefCount");

// src: server.dll:0xbd38d0 (68 B, exact-refs; entry in ResponseRuleElem complex criterion lists)
struct CriteriaComplexRef_t {
    uint64_t m_nKey;
    IRefCountedCriterion* m_pCriterion;

    ~CriteriaComplexRef_t(); // src: server.dll:0xbd38d0 (68 B, exact-refs)
};
static_assert(sizeof(CriteriaComplexRef_t) == 0x10, "CriteriaComplexRef_t size");

class IResponseAction {
public:
    virtual ~IResponseAction() = 0;
    virtual int64_t CalcSize() const = 0; // slot 1 (+0x08): server.dll:0xbd2be9, guess: name
};

struct RR2UtlString_t {
    char* m_pString;
};
static_assert(sizeof(RR2UtlString_t) == 0x08, "RR2UtlString_t size");

// 20-byte elements: the reallocations of server.dll:0xbd1e10 and 0xbd2820. guess: member names
struct CriteriaSimple_t {
    uint32_t m_Words[5];
};
static_assert(sizeof(CriteriaSimple_t) == 0x14, "CriteriaSimple_t size");

template <class T>
struct RR2LeanArray_t {
    // The allocated count is not stored: it comes from the size of the heap block. guess: method names
    size_t AllocatedBytes() const { return m_pData ? g_pMemAlloc->GetSize(m_pData) : 0; }
    int NumAllocated() const { return static_cast<int>(AllocatedBytes() / sizeof(T)); }
    void Grow(int nAdditional); // server.dll:0xbd1e10 for CriteriaSimple_t
    void Compact() {            // server.dll:0xbd2820 expands it four times
        if (m_nCount > 0) {
            m_pData = static_cast<T*>(g_pMemAlloc->Realloc(m_pData, m_nCount * sizeof(T)));
        } else {
            g_pMemAlloc->Free(m_pData);
            m_pData = nullptr;
        }
    }
    int64_t CalcSize() const { return sizeof(*this) + AllocatedBytes(); } // server.dll:0xbd2bc0

    int m_nCount;
    T* m_pData;
};
static_assert(sizeof(RR2LeanArray_t<CriteriaSimple_t>) == 0x10, "RR2LeanArray_t size");

// src: server.dll:0xbd2590, 0xbd3850 (element stride 0x58 in CResponseDB::m_Rules)
struct ResponseRuleElem {
    int64_t CalcSize() const; // server.dll:0xbd2bc0, guess: name

    RR2LeanArray_t<CriteriaSimple_t> m_SimpleRequired;     // +0x00
    RR2LeanArray_t<CriteriaComplexRef_t> m_ComplexReq;     // +0x10
    RR2LeanArray_t<CriteriaSimple_t> m_SimpleOptional;     // +0x20
    RR2LeanArray_t<CriteriaComplexRef_t> m_ComplexOpt;     // +0x30
    IResponseAction* m_pResponse;                          // +0x40
    RR2UtlString_t m_sName;                                // +0x48
    RR2UtlString_t m_sGroup;                               // +0x50
};
static_assert(offsetof(ResponseRuleElem, m_pResponse) == 0x40, "ResponseRuleElem::m_pResponse");
static_assert(offsetof(ResponseRuleElem, m_sName) == 0x48, "ResponseRuleElem::m_sName");
static_assert(offsetof(ResponseRuleElem, m_sGroup) == 0x50, "ResponseRuleElem::m_sGroup");
static_assert(sizeof(ResponseRuleElem) == 0x58, "ResponseRuleElem size");

// src: server.dll:0xbd3850 (CUtlMemory::EnsureCapacity with EXTERNAL_CONST_BUFFER_MARKER check)
template <class T>
class CUtlMemoryRR2 : public CUtlMemory<T, int> {
public:
    void EnsureCapacityExact(int num) {
        if (this->m_nAllocationCount >= num)
            return;
        int nExt = this->m_nGrowSize & CUtlMemory<T, int>::EXTERNAL_FLAGS;
        if (nExt & ~CUtlMemory<T, int>::EXTERNAL_CONST_BUFFER_MARKER)
            return;
        this->m_pMemory = static_cast<T*>(UtlMemory_Realloc(
            this->m_pMemory, nExt == 0,
            static_cast<int64_t>(num) * sizeof(T),
            static_cast<int64_t>(this->m_nAllocationCount) * sizeof(T)));
        if (this->m_nGrowSize & CUtlMemory<T, int>::EXTERNAL_FLAGS) {
            this->m_nGrowSize &= CUtlMemory<T, int>::GROW_MASK;
        }
        this->m_nAllocationCount = num;
    }
};

template <class T>
class CUtlVectorRR2 : public CUtlVector<T, CUtlMemoryRR2<T>> {
public:
    void EnsureCapacityExact(int num) { this->m_Memory.EnsureCapacityExact(num); }
};
static_assert(sizeof(CUtlVectorRR2<ResponseRuleElem>) == 0x18, "CUtlVectorRR2 size");

// src: RTTI (.?AVIResponseDB@rr2@@, server.dll:0xc7ab00 vtable)
class IResponseDB {
public:
    virtual ~IResponseDB() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void Reserve(int nRules) = 0; // slot 3 (+0x18)

    CUtlSymbolTable m_SymbolTable; // +0x08..+0x88
};
static_assert(offsetof(IResponseDB, m_SymbolTable) == 0x08, "IResponseDB::m_SymbolTable");
static_assert(sizeof(IResponseDB) == 0x88, "IResponseDB size");

// src: RTTI (.?AVCResponseDB@rr2@@, server.dll:0xc7ab48 vtable, sizeof == 0xa0)
class CResponseDB : public IResponseDB {
public:
    void Reserve(int nRules) override; // src: server.dll:0xbd3850 (120 B)

    CUtlVectorRR2<ResponseRuleElem> m_Rules; // +0x88..+0xa0
};
static_assert(offsetof(CResponseDB, m_Rules) == 0x88, "CResponseDB::m_Rules");
static_assert(sizeof(CResponseDB) == 0xa0, "CResponseDB size");

} // namespace rr2
