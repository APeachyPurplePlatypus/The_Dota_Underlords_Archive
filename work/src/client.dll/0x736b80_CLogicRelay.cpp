// src: RTTI (.?AVCLogicRelay@@ in client.dll:0x736b80, 189 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x7c4ba0 (C_BaseEntity::~C_BaseEntity)
// Canonical Source 2 CLogicRelay scalar deleting dtor (size 0x530).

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

class C_BaseEntity {
public:
    virtual ~C_BaseEntity(); // src: client.dll:0x7c4ba0
    uint8_t m_aBase[0x4e8]; // +0x08..+0x4f0 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity prefix
};
static_assert(sizeof(C_BaseEntity) == 0x4f0, "C_BaseEntity size");

class CLogicRelay : public C_BaseEntity {
public:
    CEntityIOVariant m_Var4f0; // +0x4f0
    uint8_t m_aMid500[0x18];   // +0x500..+0x518 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var518; // +0x518
    uint8_t m_aTail528[0x08];  // +0x528..+0x530 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CLogicRelay();
    ~CLogicRelay() override = default;
};
static_assert(offsetof(CLogicRelay, m_Var4f0) == 0x4f0, "m_Var4f0");
static_assert(offsetof(CLogicRelay, m_Var518) == 0x518, "m_Var518");
static_assert(sizeof(CLogicRelay) == 0x530, "CLogicRelay size");

// Emit implicit scalar deleting dtor (client.dll:0x736b80, 189 B)
CLogicRelay::CLogicRelay() {}
