// src: RTTI (.?AVC_PointHintUIHighlightModel@@ in client.dll:0x082ec0, 282 B)
//      RTTI base (.?AVIPointHintUIHighlightModelAutoList@@, vtable client.dll:0xd04300)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x081f60 (C_BaseAnimatingOverlay::~C_BaseAnimatingOverlay)
// Canonical Source 2 C_PointHintUIHighlightModel scalar deleting dtor (size 0x910).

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
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CClientUtlMemory<T> m_Memory;  // +0x08

    int Find(const T& src) const {
        for (int i = 0; i < m_Size; ++i) {
            if (m_Memory.m_pMemory[i] == src) {
                return i;
            }
        }
        return -1;
    }

    void FastRemove(int elem) {
        if (m_Size > 0) {
            int last = m_Size - 1;
            if (elem != last) {
                m_Memory.m_pMemory[elem] = m_Memory.m_pMemory[last];
            }
            --m_Size;
        }
    }

    bool FindAndFastRemove(const T& src) {
        int elem = Find(src);
        if (elem != -1) {
            FastRemove(elem);
            return true;
        }
        return false;
    }

    ~CClientUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVector<int32_t>) == 0x18, "CClientUtlVector size");

class C_BaseAnimatingOverlayBase {
public:
    virtual ~C_BaseAnimatingOverlayBase(); // src: client.dll:0x081f60
    uint8_t m_aBase[0x890]; // +0x08..+0x898 // RULE-EXCEPTION: filler-member, opaque base entity prefix
};
static_assert(sizeof(C_BaseAnimatingOverlayBase) == 0x898, "C_BaseAnimatingOverlayBase size");

class IPointHintUIHighlightModelAutoList {
public:
    virtual ~IPointHintUIHighlightModelAutoList() {
        m_AutoList.FindAndFastRemove(this);
    }
    static CClientUtlVector<IPointHintUIHighlightModelAutoList*> m_AutoList; // src: client.dll:0x11440e0
};

class C_PointHintUIHighlightModel : public C_BaseAnimatingOverlayBase, public IPointHintUIHighlightModelAutoList {
public:
    uint8_t m_aMid8a0[0x10];            // +0x8a0..+0x8b0 // RULE-EXCEPTION: filler-member, opaque scalar prefix
    CClientUtlVector<int32_t> m_vec8b0; // +0x8b0
    uint8_t m_aTail8c8[0x48];           // +0x8c8..+0x910 // RULE-EXCEPTION: filler-member, opaque scalar tail

    C_PointHintUIHighlightModel();
    ~C_PointHintUIHighlightModel() override = default;
};
static_assert(offsetof(C_PointHintUIHighlightModel, m_vec8b0) == 0x8b0, "m_vec8b0");
static_assert(sizeof(C_PointHintUIHighlightModel) == 0x910, "C_PointHintUIHighlightModel size");

// Emit implicit scalar deleting dtor (client.dll:0x082ec0, 282 B)
C_PointHintUIHighlightModel::C_PointHintUIHighlightModel() {}
