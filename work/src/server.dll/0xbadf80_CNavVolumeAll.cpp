// src: RTTI (.?AVCNavVolumeAll@@ in server.dll:0xbadf80, 223 B)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 CNavVolumeAll scalar deleting dtor (size 0xa0).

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

struct NavFuncImpl {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void DeleteThis(bool bDealloc) = 0; // +0x20
};

struct NavFunctionSlot {
    uint8_t m_aStorage[0x38]; // +0x00..+0x38 // RULE-EXCEPTION: filler-member, MSVC std::function inline storage
    NavFuncImpl* m_pImpl;     // +0x38

    ~NavFunctionSlot() {
        if (m_pImpl) {
            m_pImpl->DeleteThis(m_pImpl != reinterpret_cast<NavFuncImpl*>(this));
            m_pImpl = nullptr;
        }
    }
};
static_assert(sizeof(NavFunctionSlot) == 0x40, "NavFunctionSlot size");

class CNavVolume {
public:
    virtual ~CNavVolume() {}
    uint8_t m_aHead08[0x28]; // +0x08..+0x30 // RULE-EXCEPTION: filler-member, opaque scalar prefix
    NavFunctionSlot m_fn30;  // +0x30
    uint8_t m_aMid70[0x18];  // +0x70..+0x88 // RULE-EXCEPTION: filler-member, opaque scalar fields
};
static_assert(offsetof(CNavVolume, m_fn30) == 0x30, "m_fn30");
static_assert(sizeof(CNavVolume) == 0x88, "CNavVolume size");

class CNavVolumeAll : public CNavVolume {
public:
    CServerUtlVector<int32_t> m_vec88; // +0x88

    CNavVolumeAll();
    ~CNavVolumeAll() override = default;
};
static_assert(offsetof(CNavVolumeAll, m_vec88) == 0x88, "m_vec88");
static_assert(sizeof(CNavVolumeAll) == 0xa0, "CNavVolumeAll size");

// Emit implicit scalar deleting dtor (server.dll:0xbadf80, 223 B)
CNavVolumeAll::CNavVolumeAll() {}
