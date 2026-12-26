// src: RTTI (.?AVCDACViewRender@@) in client.dll (build 552)
// client.dll:0x6cee30 (513 B) CDACViewRender::~CDACViewRender

#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlvector.h"

namespace {

template <class T, size_t MAX_SIZE>
struct CUtlMemoryFixedGrowableBitfield {
    T* m_pMemory;                     // +0x00
    int m_nAllocationCount;           // +0x08
    union {
        int m_nGrowSize;
        struct {
            uint32_t m_nGrowSizeBits : 30;
            uint32_t m_bExternalBuffer : 1;
            uint32_t m_bConstBuffer : 1;
        };
    };                                // +0x0c
    T m_FixedMemory[MAX_SIZE];        // +0x10

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & 0xC0000000) != 0;
    }

    void FreeMemory() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    void Purge() {
        T* pFixed = m_FixedMemory;
        if (m_nAllocationCount >= 0 && m_pMemory != pFixed) {
            if (m_pMemory && !IsExternallyAllocated()) {
                g_pMemAlloc->Free(m_pMemory);
            }
            m_pMemory = pFixed;
            m_nAllocationCount = static_cast<int>(MAX_SIZE);
            m_bConstBuffer = 1;
            m_bExternalBuffer = 0;
        }
    }

    ~CUtlMemoryFixedGrowableBitfield() {
        Purge();
        FreeMemory();
    }
};

template <class T, size_t MAX_SIZE>
struct CUtlVectorFixedGrowableBitfield {
    int m_Size;
    CUtlMemoryFixedGrowableBitfield<T, MAX_SIZE> m_Memory;

    ~CUtlVectorFixedGrowableBitfield() {
        m_Size = 0;
    }
};

} // namespace

class CViewRenderBase {
public:
    virtual ~CViewRenderBase();
    uint8_t m_BaseState[0x1bd0]; // +0x0008..+0x1bd7 // RULE-EXCEPTION: filler-member, opaque CViewRender base fields
};
static_assert(sizeof(CViewRenderBase) == 0x1bd8, "CViewRenderBase size");

class CDACViewRender : public CViewRenderBase {
public:
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMat1;             // +0x1bd8
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMat2;             // +0x1be0
    uint8_t m_State1be8[0x18];                                        // +0x1be8..+0x1bff // RULE-EXCEPTION: filler-member, opaque CDACViewRender fields
    CUtlVector<void*> m_vecRenderList;                                // +0x1c00..+0x1c17
    CUtlVectorFixedGrowableBitfield<void*, 32> m_vecFixedRenderList;  // +0x1c18..

    virtual ~CDACViewRender();
};
static_assert(offsetof(CDACViewRender, m_hMat1) == 0x1bd8, "m_hMat1");
static_assert(offsetof(CDACViewRender, m_hMat2) == 0x1be0, "m_hMat2");
static_assert(offsetof(CDACViewRender, m_vecRenderList) == 0x1c00, "m_vecRenderList");
static_assert(offsetof(CDACViewRender, m_vecFixedRenderList) == 0x1c18, "m_vecFixedRenderList");

CDACViewRender::~CDACViewRender() {}
