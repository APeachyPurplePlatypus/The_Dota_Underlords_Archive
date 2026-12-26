// src: guess - release heap buffers, two CUtlVectors, and script scope handle (server.dll:0xbd3d10, 334 B, 2-DLL twin)
#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Slot00() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Slot02() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void* Slot04() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

void FreeHeapPtr(void* pMem); // src: server.dll:0x993490

template <class T>
class CUtlMemorySimple {
public:
    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~CUtlMemorySimple() { Purge(); }
    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <class T>
class CUtlVectorSimple {
public:
    int m_Size;                  // +0x00
    uint32_t m_nPad;             // +0x04
    CUtlMemorySimple<T> m_Memory; // +0x08

    ~CUtlVectorSimple() { Purge(); }
    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

class IScriptVMScopeReleaser {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0a() = 0;
    virtual void Slot0b() = 0;
    virtual void Slot0c() = 0;
    virtual void Slot0d() = 0;
    virtual void ReleaseScope(void* hScope) = 0; // +0x70
};

extern IScriptVMScopeReleaser* g_pScriptVM; // src: server.dll:0x125e668

struct CScriptScopeHandle {
    void* m_hScope;

    ~CScriptScopeHandle() {
        if (m_hScope) {
            g_pScriptVM->ReleaseScope(m_hScope);
            m_hScope = nullptr;
        }
    }
};

class CScriptDataHolder {
public:
    uint8_t m_Reserved00[0x148];
    CScriptScopeHandle m_hScope;   // +0x148
    uint8_t m_Reserved150[0x28];
    void* m_pBufA;                 // +0x178
    void* m_pBufB;                 // +0x180
    uint8_t m_Reserved188[0x38];
    CUtlVectorSimple<uint32_t> m_VecB; // +0x1c0 (size 0x18)
    CUtlVectorSimple<uint32_t> m_VecA; // +0x1d8 (size 0x18)

    ~CScriptDataHolder();
};

CScriptDataHolder::~CScriptDataHolder() {
    if (m_pBufA) {
        FreeHeapPtr(m_pBufA);
    }
    m_pBufA = nullptr;
    if (m_pBufB) {
        FreeHeapPtr(m_pBufB);
    }
    m_pBufB = nullptr;
}
