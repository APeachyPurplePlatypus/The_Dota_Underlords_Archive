// src: RTTI (.?AVC_PropVRHand@@ in client.dll:0x88b3f0, 308 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x88c000 (base dtor), 0x88b530 (subobject +0xe88)
// Canonical Source 2 C_PropVRHand scalar deleting dtor (size 0x1048).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

template <typename T>
struct CClientUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CClientUtlMemory() { Purge(); }
};

template <typename T>
struct CClientUtlVector {
    int32_t m_Size;                  // +0x00
    uint32_t m_nAlign04;             // +0x04
    CClientUtlMemory<T> m_Memory;    // +0x08

    ~CClientUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVector<int32_t>) == 0x18, "CClientUtlVector size");

struct CVRHandSubE88 {
    uint8_t m_aData[0x180]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at client.dll:0x88b530
    ~CVRHandSubE88(); // src: client.dll:0x88b530
};

class C_PropVRHandBase {
public:
    virtual ~C_PropVRHandBase(); // src: client.dll:0x88c000
    uint8_t m_aBase[0xe00]; // +0x08..+0xe08 // RULE-EXCEPTION: filler-member, opaque base entity prefix before +0xe08
};
static_assert(sizeof(C_PropVRHandBase) == 0xe08, "C_PropVRHandBase size");

class C_PropVRHand : public C_PropVRHandBase {
public:
    CClientUtlVector<int32_t> m_vecE08;   // +0xe08
    uint8_t m_aMidE20[0x68];              // +0xe20..+0xe88 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CVRHandSubE88 m_SubE88;               // +0xe88
    CClientUtlVector<int32_t> m_vec1008;  // +0x1008
    uint8_t m_aTail1020[0x28];            // +0x1020..+0x1048 // RULE-EXCEPTION: filler-member, opaque scalar tail

    C_PropVRHand();
    ~C_PropVRHand() override = default;
};
static_assert(offsetof(C_PropVRHand, m_vecE08) == 0xe08, "m_vecE08");
static_assert(offsetof(C_PropVRHand, m_SubE88) == 0xe88, "m_SubE88");
static_assert(offsetof(C_PropVRHand, m_vec1008) == 0x1008, "m_vec1008");
static_assert(sizeof(C_PropVRHand) == 0x1048, "C_PropVRHand size");

// Emit implicit scalar deleting dtor (client.dll:0x88b3f0, 308 B)
C_PropVRHand::C_PropVRHand() {}
