// src: RTTI (.?AVCPointPlayerMoveConstraint@@ in server.dll:0x8ffe90, 240 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CPointPlayerMoveConstraint scalar deleting dtor (size 0x490).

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

struct CEntityIOVariant {
    void* m_pHeapBuf;       // +0x00
    uint16_t m_nFieldType;  // +0x08
    uint16_t m_nFlags;      // +0x0a (bit 0 = heap allocated)
    uint32_t m_nPad0c;      // +0x0c

    ~CEntityIOVariant() {
        if (m_nFlags & 1u) {
            g_pMemAlloc->Free(m_pHeapBuf);
            m_nFlags &= static_cast<uint16_t>(~1u);
        }
        m_pHeapBuf = nullptr;
        m_nFieldType = 0;
    }
};
static_assert(sizeof(CEntityIOVariant) == 0x10, "CEntityIOVariant size");

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x448]; // +0x08..+0x450 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};
static_assert(sizeof(CBaseEntity) == 0x450, "CBaseEntity size");

class CPointPlayerMoveConstraint : public CBaseEntity {
public:
    CServerUtlVector<int32_t> m_vec450; // +0x450
    uint8_t m_aMid468[0x18];            // +0x468..+0x480 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Variant480;      // +0x480

    CPointPlayerMoveConstraint();
    ~CPointPlayerMoveConstraint() override = default;
};
static_assert(offsetof(CPointPlayerMoveConstraint, m_vec450) == 0x450, "m_vec450");
static_assert(offsetof(CPointPlayerMoveConstraint, m_Variant480) == 0x480, "m_Variant480");
static_assert(sizeof(CPointPlayerMoveConstraint) == 0x490, "CPointPlayerMoveConstraint size");

// Emit implicit scalar deleting dtor (server.dll:0x8ffe90, 240 B)
CPointPlayerMoveConstraint::CPointPlayerMoveConstraint() {}
