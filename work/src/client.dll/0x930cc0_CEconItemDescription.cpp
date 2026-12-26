// src: RTTI (.?AVCEconItemDescription@@ in client.dll:0x930cc0, 175 B)
//      RTTI base (.?AVIEconItemDescription@@, vtable client.dll:0xeba380)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x922d40 (subobject +0x28), 0x924e00 (subobject +0x08)
// Canonical Source 2 CEconItemDescription scalar deleting dtor (size 0x60).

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
    int32_t m_Size;               // +0x00
    uint32_t m_nAlign04;          // +0x04
    CClientUtlMemory<T> m_Memory; // +0x08

    ~CClientUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVector<int32_t>) == 0x18, "CClientUtlVector size");

struct CEconDescSub08 {
    uint8_t m_aData[0x20]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at client.dll:0x924e00
    ~CEconDescSub08(); // src: client.dll:0x924e00
};

struct CEconDescSub28 {
    uint8_t m_aData[0x18]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at client.dll:0x922d40
    ~CEconDescSub28(); // src: client.dll:0x922d40
};

class IEconItemDescription {
public:
    virtual ~IEconItemDescription() {}
    CEconDescSub08 m_Sub08;             // +0x08
};
static_assert(sizeof(IEconItemDescription) == 0x28, "IEconItemDescription size");

class CEconItemDescription : public IEconItemDescription {
public:
    CEconDescSub28 m_Sub28;             // +0x28
    CClientUtlVector<int32_t> m_vec40;  // +0x40
    uint64_t m_nTail58;                 // +0x58

    CEconItemDescription();
    ~CEconItemDescription() override = default;
};
static_assert(offsetof(CEconItemDescription, m_Sub28) == 0x28, "m_Sub28");
static_assert(offsetof(CEconItemDescription, m_vec40) == 0x40, "m_vec40");
static_assert(sizeof(CEconItemDescription) == 0x60, "CEconItemDescription size");

// Emit implicit scalar deleting dtor (client.dll:0x930cc0, 175 B)
CEconItemDescription::CEconItemDescription() {}
