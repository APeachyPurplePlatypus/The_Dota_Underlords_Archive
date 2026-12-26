// src: RTTI (.?AVCReliableBroadcastRecipientFilter@@, .?AVCRecipientFilter@@, .?AVIRecipientFilter@@);
//      server.dll:0x936db0 (281 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class IRecipientFilter {
public:
    virtual ~IRecipientFilter() {}
};

class CRecipientFilter : public IRecipientFilter {
public:
    CRecipientFilter(); // src: server.dll:0x3c7050
    ~CRecipientFilter() override {}

    uint32_t m_nFlags08; // +0x08
    uint32_t m_nFlags0C; // +0x0c
    CUtlVectorKV3<int32_t, CUtlMemoryFixedGrowableKV3<int32_t, 33>> m_Recipients; // +0x10..+0xb0
    uint32_t m_nTailB0; // +0xb0
    uint32_t m_nTailB4; // +0xb4
};
static_assert(sizeof(CRecipientFilter) == 0xb8, "CRecipientFilter size");

class CReliableBroadcastRecipientFilter : public CRecipientFilter {
public:
    CReliableBroadcastRecipientFilter() : CRecipientFilter() {
        m_nFlags08 = 1;
    }
    ~CReliableBroadcastRecipientFilter() override {}
};

class CFilterTarget936DB0 {
public:
    void DispatchImpl(
        CRecipientFilter* pFilter, void* pArg1, void* pArg2, void* pArg3, void* pArg4, int32_t nArg5); // src: server.dll:0x4067a0
};

extern CFilterTarget936DB0* g_pFilterTarget936DB0; // src: server.dll:0x125e650

void DispatchReliable936DB0(
    void* pUnused, void* pArg1, void* pArg2, void* pArg3, void* pArg4, int32_t nArg5) {
    (void)pUnused;
    CFilterTarget936DB0* pTarget = g_pFilterTarget936DB0;
    CReliableBroadcastRecipientFilter filter;
    pTarget->DispatchImpl(&filter, pArg1, pArg2, pArg3, pArg4, nArg5);
}
