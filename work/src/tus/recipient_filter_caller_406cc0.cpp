// src: RTTI (.?AVCReliableBroadcastRecipientFilter@@, .?AVCRecipientFilter@@, .?AVIRecipientFilter@@);
//      server.dll:0x406cc0 (210 B).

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

class CFilterCaller406CC0 {
public:
    void DispatchFilter(CRecipientFilter* pFilter, void* pTarget); // src: server.dll:0x406410
    void ApplyDefaultFilter();

    uint64_t m_aFields[19]; // +0x00..+0x98
    void* m_pTarget;        // +0x98
};
static_assert(offsetof(CFilterCaller406CC0, m_pTarget) == 0x98, "m_pTarget offset");

void CFilterCaller406CC0::ApplyDefaultFilter() {
    CReliableBroadcastRecipientFilter filter;
    DispatchFilter(&filter, m_pTarget);
}
