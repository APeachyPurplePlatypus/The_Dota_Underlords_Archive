// src: FUN_c86b40 (client.dll @ 0xc86b40, 76 B chain)
// Atexit destructor of a function-local static whose +8 member is a refcounted
// pointer. Release drops the strong count (virtual slot 0 on zero), then the
// weak count (virtual slot 1 on zero). The +0 member is a trivial 8-byte value
// the destructor never touches.
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

class CRefCountService {
public:
    virtual void Destroy() = 0;      // guess: strong-zero hook (vtable slot 0)
    virtual void DeleteThis() = 0;   // guess: weak-zero hook (vtable slot 1)
    long m_nStrongRef;               // +8
    long m_nWeakRef;                 // +0xc
};
static_assert(offsetof(CRefCountService, m_nStrongRef) == 8, "strong ref offset");
static_assert(offsetof(CRefCountService, m_nWeakRef) == 0xc, "weak ref offset");

struct CRefPtr {
    CRefCountService* m_pObj;
    ~CRefPtr() {
        CRefCountService* p = m_pObj;
        if (p) {
            if (_InterlockedExchangeAdd(&p->m_nStrongRef, -1) == 1) {
                p->Destroy();
                if (_InterlockedExchangeAdd(&p->m_nWeakRef, -1) == 1) {
                    p->DeleteThis();
                }
            }
        }
    }
};

struct SStatic {
    uint64_t m_unk0;   // guess: trivial id/token at +0, untouched by the dtor
    CRefPtr m_ptr;     // +8
};
static_assert(offsetof(SStatic, m_ptr) == 8, "static ptr offset");

SStatic& GetStatic() {
    static SStatic s;
    return s;
}
