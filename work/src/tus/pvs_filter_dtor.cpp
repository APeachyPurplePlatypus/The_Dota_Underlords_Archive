// src: RTTI (.?AVCPVSFilter@@, .?AVCRecipientFilter@@ in server.dll / client.dll);
//      server.dll:0x3c6f70 / client.dll:0x2f67d0 (209 B x2 = 418 B).
//      CPVSFilter scalar deleting destructor.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class IRecipientFilter {
public:
    virtual ~IRecipientFilter() = 0;
};
inline IRecipientFilter::~IRecipientFilter() {}

class CRecipientFilter : public IRecipientFilter {
public:
    ~CRecipientFilter() override {}

    uint32_t m_nFlags08; // +0x08
    uint32_t m_nFlags0C; // +0x0c
    CUtlVectorKV3<int32_t, CUtlMemoryFixedGrowableKV3<int32_t, 33>> m_Recipients; // +0x10..+0xb0
    uint32_t m_nTailB0; // +0xb0
    uint32_t m_nTailB4; // +0xb4
};
static_assert(offsetof(CRecipientFilter, m_Recipients) == 0x10, "CRecipientFilter::m_Recipients");
static_assert(offsetof(CRecipientFilter, m_Recipients.m_Memory.m_pMemory) == 0x18, "m_Recipients.m_pMemory");
static_assert(offsetof(CRecipientFilter, m_Recipients.m_Memory.m_nAllocationCount) == 0x20, "m_Recipients.m_nAllocationCount");
static_assert(offsetof(CRecipientFilter, m_Recipients.m_Memory.m_nGrowSize) == 0x24, "m_Recipients.m_nGrowSize");
static_assert(offsetof(CRecipientFilter, m_Recipients.m_Memory.m_pFixedMemory) == 0x28, "m_Recipients.m_pFixedMemory");
static_assert(sizeof(CRecipientFilter) == 0xb8, "CRecipientFilter size");

class CPVSFilter : public CRecipientFilter {
public:
    CPVSFilter() {}
    ~CPVSFilter() override {}
};
static_assert(sizeof(CPVSFilter) == 0xb8, "CPVSFilter size");

// Force emission of CPVSFilter's vtable and scalar deleting destructor.
CPVSFilter* CreatePVSFilterForVtable() {
    return new CPVSFilter();
}
