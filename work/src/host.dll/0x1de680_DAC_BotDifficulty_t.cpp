// src: RTTI (.?AUDAC_BotDifficulty_t@@ in host.dll:0x1de680, 244 B)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 DAC_BotDifficulty_t scalar deleting dtor (size 0x50).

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
struct CHostUtlMemory {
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

    ~CHostUtlMemory() { Purge(); }
};

template <typename T>
struct CHostUtlVector {
    int32_t m_Size;               // +0x00
    uint32_t m_nAlign04;          // +0x04
    CHostUtlMemory<T> m_Memory;   // +0x08

    ~CHostUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CHostUtlVector<int32_t>) == 0x18, "CHostUtlVector size");

class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
};

struct DAC_BotDifficulty_t : public IDACGameDefinition {
    uint8_t m_aFields08[0x10];          // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque scalar fields before vectors (+0x18)
    CHostUtlVector<int32_t> m_vec18;    // +0x18
    CHostUtlVector<int32_t> m_vec30;    // +0x30
    uint64_t m_nTail48;                 // +0x48

    DAC_BotDifficulty_t();
    ~DAC_BotDifficulty_t() override = default;
};
static_assert(offsetof(DAC_BotDifficulty_t, m_vec18) == 0x18, "m_vec18");
static_assert(offsetof(DAC_BotDifficulty_t, m_vec30) == 0x30, "m_vec30");
static_assert(sizeof(DAC_BotDifficulty_t) == 0x50, "DAC_BotDifficulty_t size");

// Emit implicit scalar deleting dtor (host.dll:0x1de680, 244 B)
DAC_BotDifficulty_t::DAC_BotDifficulty_t() {}
