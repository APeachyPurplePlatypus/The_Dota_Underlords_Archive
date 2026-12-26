// src: RTTI (.?AVCDAC_UI_Weekly_Challenge@@ in client.dll:0x23e070, 258 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0xaf5df0 (base dtor), 0x248bd0 (element/vector cleanup at +0x48)
// Canonical Source 2 CDAC_UI_Weekly_Challenge scalar deleting dtor (size 0x78).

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

struct CClientUtlVectorDestructElements {
    int32_t m_Size;                  // +0x00
    uint32_t m_nAlign04;             // +0x04
    CClientUtlMemory<int32_t> m_Mem; // +0x08

    void PurgeAndDestructElements(); // src: client.dll:0x248bd0
    ~CClientUtlVectorDestructElements() {
        PurgeAndDestructElements();
        m_Mem.Purge();
    }
};
static_assert(sizeof(CClientUtlVectorDestructElements) == 0x18, "CClientUtlVectorDestructElements size");

class CDAC_UI_Weekly_ChallengeBase {
public:
    virtual ~CDAC_UI_Weekly_ChallengeBase(); // src: client.dll:0xaf5df0
    uint8_t m_aBase[0x40]; // +0x08..+0x48 // RULE-EXCEPTION: filler-member, opaque base panel prefix before +0x48
};
static_assert(sizeof(CDAC_UI_Weekly_ChallengeBase) == 0x48, "CDAC_UI_Weekly_ChallengeBase size");

class CDAC_UI_Weekly_Challenge : public CDAC_UI_Weekly_ChallengeBase {
public:
    CClientUtlVectorDestructElements m_vec48; // +0x48
    CClientUtlVector<int32_t> m_vec60;        // +0x60

    CDAC_UI_Weekly_Challenge();
    ~CDAC_UI_Weekly_Challenge() override = default;
};
static_assert(offsetof(CDAC_UI_Weekly_Challenge, m_vec48) == 0x48, "m_vec48");
static_assert(offsetof(CDAC_UI_Weekly_Challenge, m_vec60) == 0x60, "m_vec60");
static_assert(sizeof(CDAC_UI_Weekly_Challenge) == 0x78, "CDAC_UI_Weekly_Challenge size");

// Emit implicit scalar deleting dtor (client.dll:0x23e070, 258 B)
CDAC_UI_Weekly_Challenge::CDAC_UI_Weekly_Challenge() {}
