// src: RTTI (.?AVCLogicBranchList@@ in server.dll:0x88af10, 356 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CLogicBranchList scalar deleting dtor (size 0x558).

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
    uint8_t m_aBase[0x4b8]; // +0x08..+0x4c0 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};
static_assert(sizeof(CBaseEntity) == 0x4c0, "CBaseEntity size");

class CLogicBranchList : public CBaseEntity {
public:
    CServerUtlVector<int32_t> m_vec4c0; // +0x4c0
    uint8_t m_aMid4d8[0x20];            // +0x4d8..+0x4f8 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var4f8;          // +0x4f8
    uint8_t m_aMid508[0x18];            // +0x508..+0x520 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var520;          // +0x520
    uint8_t m_aMid530[0x18];            // +0x530..+0x548 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var548;          // +0x548

    CLogicBranchList();
    ~CLogicBranchList() override = default;
};
static_assert(offsetof(CLogicBranchList, m_vec4c0) == 0x4c0, "m_vec4c0");
static_assert(offsetof(CLogicBranchList, m_Var4f8) == 0x4f8, "m_Var4f8");
static_assert(offsetof(CLogicBranchList, m_Var520) == 0x520, "m_Var520");
static_assert(offsetof(CLogicBranchList, m_Var548) == 0x548, "m_Var548");
static_assert(sizeof(CLogicBranchList) == 0x558, "CLogicBranchList size");

// Emit implicit scalar deleting dtor (server.dll:0x88af10, 356 B)
CLogicBranchList::CLogicBranchList() {}
