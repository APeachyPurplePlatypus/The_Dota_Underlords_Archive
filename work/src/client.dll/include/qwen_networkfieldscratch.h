#pragma once
// src: RTTI CNetworkFieldScratchData : INetworkFieldScratchData; layout per
//      work/src/client.dll/include/CNetworkFieldScratchData.h (m_MemoryStacks +0x08, m_nBufferSize +0x20,
//      m_nStackCount +0x24); this copy adds the destructor declaration needed to define client.dll:0xa4baf0.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../../include/source2/tier1/memstack.h"
#include "../../../include/source2/tier1/utlvector.h"

class INetworkFieldScratchData {
public:
    virtual ~INetworkFieldScratchData() {}
};

class CNetworkFieldScratchData : public INetworkFieldScratchData {
public:
    ~CNetworkFieldScratchData() override;
    void Init(int nBufferSize, int nStackCount);

    CUtlVector<CMemoryStack*> m_MemoryStacks; // +0x08
    int m_nBufferSize;                        // +0x20
    int m_nStackCount;                        // +0x24
};
static_assert(offsetof(CNetworkFieldScratchData, m_MemoryStacks) == 0x08, "m_MemoryStacks");
static_assert(offsetof(CNetworkFieldScratchData, m_nBufferSize) == 0x20, "m_nBufferSize");
