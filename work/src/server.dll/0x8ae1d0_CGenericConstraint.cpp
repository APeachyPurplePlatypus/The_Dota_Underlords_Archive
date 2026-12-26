// src: RTTI (.?AVCGenericConstraint@@ in server.dll:0x8ae1d0, 305 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CGenericConstraint scalar deleting dtor (size 0x5c0).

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

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x480]; // +0x08..+0x488 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};

class CPhysConstraint : public CBaseEntity {
public:
    CEntityIOVariant m_Var488; // +0x488
    uint8_t m_aTail498[0xc8];  // +0x498..+0x560 // RULE-EXCEPTION: filler-member, opaque CPhysConstraint fields

    ~CPhysConstraint() override {}
};
static_assert(offsetof(CPhysConstraint, m_Var488) == 0x488, "m_Var488");
static_assert(sizeof(CPhysConstraint) == 0x560, "CPhysConstraint size");

class CGenericConstraint : public CPhysConstraint {
public:
    CEntityIOVariant m_Var560; // +0x560
    uint8_t m_aMid570[0x18];   // +0x570..+0x588 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var588; // +0x588
    uint8_t m_aMid598[0x18];   // +0x598..+0x5b0 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var5b0; // +0x5b0

    CGenericConstraint();
    ~CGenericConstraint() override = default;
};
static_assert(offsetof(CGenericConstraint, m_Var560) == 0x560, "m_Var560");
static_assert(offsetof(CGenericConstraint, m_Var588) == 0x588, "m_Var588");
static_assert(offsetof(CGenericConstraint, m_Var5b0) == 0x5b0, "m_Var5b0");
static_assert(sizeof(CGenericConstraint) == 0x5c0, "CGenericConstraint size");

// Emit implicit scalar deleting dtor (server.dll:0x8ae1d0, 305 B)
CGenericConstraint::CGenericConstraint() {}
