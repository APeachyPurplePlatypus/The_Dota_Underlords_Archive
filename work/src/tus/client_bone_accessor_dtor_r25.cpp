// src: RTTI (.?AVCSpaceAgnosticBoneAccessor@@, .?AVIPoseAccessor@@) in client.dll (build 552)
// client.dll:0x774880 (650 B) CSpaceAgnosticBoneAccessor::~CSpaceAgnosticBoneAccessor

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

namespace {

struct BoneDualBuffer_t {
    void* m_pPrimary;      // +0x00
    void* m_pSecondary;    // +0x08
    uint16_t m_nCount;     // +0x10
    bool m_bOwned;         // +0x12

    void Clear() {
        if (m_bOwned) {
            g_pMemAlloc->Free(m_pPrimary);
            g_pMemAlloc->Free(m_pSecondary);
        }
        m_pPrimary = nullptr;
        m_pSecondary = nullptr;
        m_nCount = 0;
        m_bOwned = false;
    }

    ~BoneDualBuffer_t() {
        Clear();
    }
};
static_assert(sizeof(BoneDualBuffer_t) == 0x18, "BoneDualBuffer_t size");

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

class IPoseAccessor {
public:
    virtual ~IPoseAccessor() {}
};

class CSpaceAgnosticBoneAccessor {
public:
    IPoseAccessor m_PoseAccessor;                                   // +0x00..+0x07
    BoneDualBuffer_t m_Buf08;                                       // +0x08..+0x1f
    BoneDualBuffer_t m_Buf20;                                       // +0x20..+0x37
    uint8_t m_State38[0x48];                                        // +0x38..+0x7f // RULE-EXCEPTION: filler-member, opaque bone accessor fields
    CUtlVectorFixedGrowableBitfield<uint32_t, 32> m_vec80;          // +0x80..+0x117
    CUtlVectorFixedGrowableBitfield<uint32_t, 32> m_vec118;         // +0x118..+0x1af
    BoneDualBuffer_t m_Buf1b0;                                      // +0x1b0..+0x1c7
    BoneDualBuffer_t m_Buf1c8;                                      // +0x1c8..+0x1df
    uint8_t m_State1e0[0x10];                                       // +0x1e0..+0x1ef // RULE-EXCEPTION: filler-member, opaque bone accessor fields

    ~CSpaceAgnosticBoneAccessor();
};
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_Buf08) == 0x08, "m_Buf08");
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_Buf20) == 0x20, "m_Buf20");
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_vec80) == 0x80, "m_vec80");
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_vec118) == 0x118, "m_vec118");
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_Buf1b0) == 0x1b0, "m_Buf1b0");
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_Buf1c8) == 0x1c8, "m_Buf1c8");
static_assert(sizeof(CSpaceAgnosticBoneAccessor) == 0x1f0, "CSpaceAgnosticBoneAccessor size");

CSpaceAgnosticBoneAccessor::~CSpaceAgnosticBoneAccessor() {}
