// src: RTTI (.?AVCBaseViewModel@@ in server.dll:0x7f0d80, 216 B)
//      RTTI base (.?AVCBaseAnimatingOverlay@@, vtable server.dll:0xee0558, dtor server.dll:0x430b80)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 CBaseViewModel scalar deleting dtor (size 0x810).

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

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x430b80
};

class CBaseAnimatingOverlay : public CBaseEntity {
public:
    uint8_t m_aBase[0x798]; // +0x08..+0x7a0 // RULE-EXCEPTION: filler-member, opaque CBaseAnimatingOverlay prefix
    ~CBaseAnimatingOverlay() override {}
};
static_assert(sizeof(CBaseAnimatingOverlay) == 0x7a0, "CBaseAnimatingOverlay size");

class IAttachmentOverride {
public:
    virtual void Placeholder() = 0;
};

class CBaseViewModel : public CBaseAnimatingOverlay, public IAttachmentOverride {
public:
    uint8_t m_aViewModelMid[0x50];     // +0x7a8..+0x7f8 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CServerUtlVector<int32_t> m_vec7f8; // +0x7f8

    CBaseViewModel();
    void Placeholder() override {}
    ~CBaseViewModel() override {}
};
static_assert(offsetof(CBaseViewModel, m_vec7f8) == 0x7f8, "m_vec7f8");
static_assert(sizeof(CBaseViewModel) == 0x810, "CBaseViewModel size");

// Emit scalar deleting dtor (server.dll:0x7f0d80, 216 B)
CBaseViewModel::CBaseViewModel() {}
