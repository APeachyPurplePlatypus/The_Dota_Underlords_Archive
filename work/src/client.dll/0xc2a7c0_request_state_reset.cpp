// src: guess - reset buffer strings, stats block, vector allocations, and lock (client.dll:0xc2a7c0, 407 B)
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IMemAlloc {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: tier0.dll!g_pMemAlloc

struct CSimpleBufferString {
    uint32_t m_nLength;       // +0x00
    uint32_t m_nAllocated;    // +0x04
    char m_szInline[0xc8];    // +0x08

    void Clear() {
        if ((m_nAllocated & 0x3fffffff) > 0) {
            char* pBuf = (m_nAllocated & 0x40000000) ? m_szInline : *reinterpret_cast<char**>(m_szInline);
            pBuf[0] = '\0';
        }
        m_nLength &= 0xc0000000;
    }
};
static_assert(sizeof(CSimpleBufferString) == 0xd0, "CSimpleBufferString");

template <typename T>
struct CSimpleUtlVector {
    int32_t m_Size;            // +0x00
    uint32_t m_Reserved04;     // +0x04
    T* m_pMemory;              // +0x08
    int32_t m_nAllocationCount;// +0x10
    uint32_t m_nGrowSize;      // +0x14

    void Purge() {
        m_Size = 0;
        if ((m_nGrowSize & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(CSimpleUtlVector<uint32_t>) == 0x18, "CSimpleUtlVector");

class CRequestState {
public:
    void Reset();

    CSimpleBufferString m_Url;            // +0x000
    CSimpleBufferString m_Path;           // +0x0d0
    uint8_t m_Headers[0xd8];              // +0x1a0..+0x278 // RULE-EXCEPTION: filler-member, opaque prefix before status fields
    int32_t m_nStatus;                    // +0x278
    int32_t m_nMaxSize;                   // +0x27c
    uint8_t m_bActive;                    // +0x280
    uint8_t m_Reserved281[0x4f];          // +0x281..+0x2d0 // RULE-EXCEPTION: filler-member, opaque gap before payload pointer
    void* m_pPayload;                     // +0x2d0
    uint8_t m_Stats[0x78];                // +0x2d8..+0x350
    uint8_t m_Reserved350[0x60];          // +0x350..+0x3b0 // RULE-EXCEPTION: filler-member, opaque gap before response index
    int32_t m_nResponseIndex;             // +0x3b0
    uint32_t m_Reserved3B4;               // +0x3b4
    CSimpleUtlVector<uint32_t> m_VecB;    // +0x3b8
    CSimpleUtlVector<uint32_t> m_VecC;    // +0x3d0
    CSimpleUtlVector<uint32_t> m_VecA;    // +0x3e8
    int32_t m_nTailCount;                 // +0x400
    uint8_t m_Buffer[0x10064];            // +0x404..+0x10468 // RULE-EXCEPTION: filler-member, opaque 64KB buffer before lock word
    long m_nLock;                         // +0x10468
    uint32_t m_Reserved1046C;             // +0x1046c
    void* m_pCallback;                    // +0x10470
};
static_assert(offsetof(CRequestState, m_Path) == 0x0d0, "m_Path");
static_assert(offsetof(CRequestState, m_nStatus) == 0x278, "m_nStatus");
static_assert(offsetof(CRequestState, m_nMaxSize) == 0x27c, "m_nMaxSize");
static_assert(offsetof(CRequestState, m_bActive) == 0x280, "m_bActive");
static_assert(offsetof(CRequestState, m_pPayload) == 0x2d0, "m_pPayload");
static_assert(offsetof(CRequestState, m_Stats) == 0x2d8, "m_Stats");
static_assert(offsetof(CRequestState, m_nResponseIndex) == 0x3b0, "m_nResponseIndex");
static_assert(offsetof(CRequestState, m_VecB) == 0x3b8, "m_VecB");
static_assert(offsetof(CRequestState, m_VecC) == 0x3d0, "m_VecC");
static_assert(offsetof(CRequestState, m_VecA) == 0x3e8, "m_VecA");
static_assert(offsetof(CRequestState, m_nTailCount) == 0x400, "m_nTailCount");
static_assert(offsetof(CRequestState, m_nLock) == 0x10468, "m_nLock");
static_assert(offsetof(CRequestState, m_pCallback) == 0x10470, "m_pCallback");

void CRequestState::Reset() {
    m_nResponseIndex = -1;
    m_pPayload = nullptr;
    m_bActive = 0;
    m_Url.Clear();
    m_Path.Clear();
    memset(m_Stats, 0, sizeof(m_Stats));
    m_nStatus = 0;
    m_nMaxSize = 0x06400000;
    m_nTailCount = 0;
    m_VecA.Purge();
    m_VecB.Purge();
    m_VecC.Purge();
    _InterlockedExchange(&m_nLock, 0);
    // volatile: shipped 0xc2a939 xchg [rbx+0x10468],eax followed by 0xc2a93f mov eax,[rbx+0x10468]
    (void)*reinterpret_cast<volatile long*>(&m_nLock);
    m_pCallback = nullptr;
}
