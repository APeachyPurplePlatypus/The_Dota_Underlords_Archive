// src: RTTI (.?AUDACStreetfightDef@@ in host.dll:0x1dfeb0, 259 B)
//      imp tier0.dll!g_pMemAlloc
//      host.dll:0x2a20e0 (CUtlString::Purge)
// Canonical Source 2 DACStreetfightDef scalar deleting dtor (size 0x78).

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

    ~CHostUtlString() {
        if (m_pString) {
            Purge();
        }
    }
    void Purge(); // src: host.dll:0x2a20e0
};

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

struct DACStreetfightDef : public IDACGameDefinition {
    uint64_t m_nHeader08;               // +0x08
    CHostUtlString m_strName;           // +0x10
    uint8_t m_aFields18[0x30];          // +0x18..+0x48 // RULE-EXCEPTION: filler-member, opaque scalar fields before vectors (+0x48)
    CHostUtlVector<int32_t> m_vec48;    // +0x48
    CHostUtlVector<int32_t> m_vec60;    // +0x60

    DACStreetfightDef();
    ~DACStreetfightDef() override = default;
};
static_assert(offsetof(DACStreetfightDef, m_strName) == 0x10, "m_strName");
static_assert(offsetof(DACStreetfightDef, m_vec48) == 0x48, "m_vec48");
static_assert(offsetof(DACStreetfightDef, m_vec60) == 0x60, "m_vec60");
static_assert(sizeof(DACStreetfightDef) == 0x78, "DACStreetfightDef size");

// Emit implicit scalar deleting dtor (host.dll:0x1dfeb0, 259 B)
DACStreetfightDef::DACStreetfightDef() {}
