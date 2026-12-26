// src: RTTI (.?AVCPropVRHand@@ in server.dll:0x918a90, 308 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x91f980 (base dtor), 0x918bd0 (subobject +0x980)
// Canonical Source 2 CPropVRHand scalar deleting dtor (size 0xb38).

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
struct CServerUtlMemory {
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

    ~CServerUtlMemory() { Purge(); }
};

template <typename T>
struct CServerUtlVector {
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CServerUtlMemory<T> m_Memory;  // +0x08

    ~CServerUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CServerUtlVector<int32_t>) == 0x18, "CServerUtlVector size");

struct CVRHandSub980 {
    uint8_t m_aData[0x180]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at server.dll:0x918bd0
    ~CVRHandSub980(); // src: server.dll:0x918bd0
};

class CPropVRHandBase {
public:
    virtual ~CPropVRHandBase(); // src: server.dll:0x91f980
    uint8_t m_aBase[0x8f8]; // +0x08..+0x900 // RULE-EXCEPTION: filler-member, opaque base entity prefix before +0x900
};
static_assert(sizeof(CPropVRHandBase) == 0x900, "CPropVRHandBase size");

class CPropVRHand : public CPropVRHandBase {
public:
    CServerUtlVector<int32_t> m_vec900;  // +0x900
    uint8_t m_aMid918[0x68];             // +0x918..+0x980 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CVRHandSub980 m_Sub980;              // +0x980
    CServerUtlVector<int32_t> m_vecB00;  // +0xb00
    uint8_t m_aTailB18[0x20];            // +0xb18..+0xb38 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CPropVRHand();
    ~CPropVRHand() override = default;
};
static_assert(offsetof(CPropVRHand, m_vec900) == 0x900, "m_vec900");
static_assert(offsetof(CPropVRHand, m_Sub980) == 0x980, "m_Sub980");
static_assert(offsetof(CPropVRHand, m_vecB00) == 0xb00, "m_vecB00");
static_assert(sizeof(CPropVRHand) == 0xb38, "CPropVRHand size");

// Emit implicit scalar deleting dtor (server.dll:0x918a90, 308 B)
CPropVRHand::CPropVRHand() {}
