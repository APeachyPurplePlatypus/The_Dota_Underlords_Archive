// src: RTTI (.?AVCTriggerLerpObject@@ in server.dll:0x44a340, 303 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x3a36f0 (CBaseTrigger::~CBaseTrigger)
// Canonical Source 2 CTriggerLerpObject scalar deleting dtor (size 0x880).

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

class CBaseTrigger {
public:
    virtual ~CBaseTrigger(); // src: server.dll:0x3a36f0
    uint8_t m_aBase[0x800]; // +0x08..+0x808 // RULE-EXCEPTION: filler-member, opaque CBaseTrigger prefix
};
static_assert(sizeof(CBaseTrigger) == 0x808, "CBaseTrigger size");

class CTriggerLerpObject : public CBaseTrigger {
public:
    CServerUtlVector<int32_t> m_vec808; // +0x808
    uint8_t m_aMid820[0x28];            // +0x820..+0x848 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var848;          // +0x848
    uint8_t m_aMid858[0x18];            // +0x858..+0x870 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var870;          // +0x870

    CTriggerLerpObject();
    ~CTriggerLerpObject() override = default;
};
static_assert(offsetof(CTriggerLerpObject, m_vec808) == 0x808, "m_vec808");
static_assert(offsetof(CTriggerLerpObject, m_Var848) == 0x848, "m_Var848");
static_assert(offsetof(CTriggerLerpObject, m_Var870) == 0x870, "m_Var870");
static_assert(sizeof(CTriggerLerpObject) == 0x880, "CTriggerLerpObject size");

// Emit implicit scalar deleting dtor (server.dll:0x44a340, 303 B)
CTriggerLerpObject::CTriggerLerpObject() {}
