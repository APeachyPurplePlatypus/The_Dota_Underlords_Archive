// src: RTTI (.?AVCRagdollLRURetirement@@); server.dll:0x936500 / client.dll twin (312 B x 2 = 624 B).
// Reuses read-only tier1/utllinkedlist.h.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier1/utllinkedlist.h"

struct IGameSystemBase936500 {
    void* m_pVtbl; // +0x00

    ~IGameSystemBase936500() {
        m_pVtbl = &g_IGameSystemVtbl;
    }

    static void* g_IGameSystemVtbl; // src: server.dll:0xc8c950
};

class CRagdollLRURetirement : public IGameSystemBase936500 {
public:
    ~CRagdollLRURetirement();

    uint64_t m_nReserved08;                                // +0x08
    uint64_t m_nReserved10;                                // +0x10
    CUtlLinkedList<uint32_t, unsigned short> m_listFirst;  // +0x18
    CUtlLinkedList<uint32_t, unsigned short> m_listSecond; // +0x40
    uint64_t m_nReserved68;                                // +0x68
    uint64_t m_nReserved70;                                // +0x70
};
static_assert(offsetof(CRagdollLRURetirement, m_listFirst) == 0x18, "m_listFirst offset");
static_assert(offsetof(CRagdollLRURetirement, m_listSecond) == 0x40, "m_listSecond offset");
static_assert(sizeof(CRagdollLRURetirement) == 0x78, "CRagdollLRURetirement size");

CRagdollLRURetirement::~CRagdollLRURetirement() {
}
