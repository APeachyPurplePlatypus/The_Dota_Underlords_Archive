// src: RTTI (.?AVDAC_WaveData_t@@ in host.dll:0x1dfde0, 208 B)
//      RTTI base (.?AVIDACGameDefinition@@, vtable host.dll:0x33d250)
//      imp tier0.dll!g_pMemAlloc
//      host.dll:0x2a20e0 (CUtlString::Purge)
// Canonical Source 2 DAC_WaveData_t scalar deleting dtor (size 0x80).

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

struct CHostUtlString {
    const char* m_pString; // +0x00
    void Purge();          // src: host.dll:0x2a20e0
    ~CHostUtlString() {
        if (m_pString) {
            Purge();
        }
    }
};
static_assert(sizeof(CHostUtlString) == 0x08, "CHostUtlString size");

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
    int32_t m_Size;              // +0x00
    uint32_t m_nAlign04;         // +0x04
    CHostUtlMemory<T> m_Memory;  // +0x08

    ~CHostUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

struct CHostFixedCountVec {
    int32_t m_Size;           // +0x00
    uint32_t m_nAlign04;      // +0x04
    uint8_t m_aMem[0x10];     // +0x08..+0x18 // RULE-EXCEPTION: filler-member, inline fixed memory with no-op purge
    ~CHostFixedCountVec() { m_Size = 0; }
};
static_assert(sizeof(CHostFixedCountVec) == 0x18, "CHostFixedCountVec size");

class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
};

class DAC_WaveData_t : public IDACGameDefinition {
public:
    uint8_t m_aHead08[0x10];       // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque scalar prefix
    CHostUtlString m_str18;        // +0x18
    CHostUtlString m_str20;        // +0x20
    CHostUtlString m_str28;        // +0x28
    uint8_t m_aMid30[0x08];        // +0x30..+0x38 // RULE-EXCEPTION: filler-member, opaque scalar field
    CHostUtlVector<int32_t> m_vec38; // +0x38
    CHostFixedCountVec m_vec50;    // +0x50
    CHostFixedCountVec m_vec68;    // +0x68

    DAC_WaveData_t();
    ~DAC_WaveData_t() override = default;
};
static_assert(offsetof(DAC_WaveData_t, m_str18) == 0x18, "m_str18");
static_assert(offsetof(DAC_WaveData_t, m_str28) == 0x28, "m_str28");
static_assert(offsetof(DAC_WaveData_t, m_vec38) == 0x38, "m_vec38");
static_assert(offsetof(DAC_WaveData_t, m_vec50) == 0x50, "m_vec50");
static_assert(offsetof(DAC_WaveData_t, m_vec68) == 0x68, "m_vec68");
static_assert(sizeof(DAC_WaveData_t) == 0x80, "DAC_WaveData_t size");

// Emit implicit scalar deleting dtor (host.dll:0x1dfde0, 208 B)
DAC_WaveData_t::DAC_WaveData_t() {}
