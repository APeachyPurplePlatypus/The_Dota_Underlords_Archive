// src: RTTI (.?AVCMathRemap@@ in server.dll:0x889a90, 348 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CMathRemap scalar deleting dtor (size 0x520).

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
    uint8_t m_aBase[0x468]; // +0x08..+0x470 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};
static_assert(sizeof(CBaseEntity) == 0x470, "CBaseEntity size");

class CMathRemap : public CBaseEntity {
public:
    CEntityIOVariant m_Var470; // +0x470
    uint8_t m_aMid480[0x18];   // +0x480..+0x498 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var498; // +0x498
    uint8_t m_aMid4a8[0x18];   // +0x4a8..+0x4c0 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var4c0; // +0x4c0
    uint8_t m_aMid4d0[0x18];   // +0x4d0..+0x4e8 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var4e8; // +0x4e8
    uint8_t m_aMid4f8[0x18];   // +0x4f8..+0x510 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var510; // +0x510

    CMathRemap();
    ~CMathRemap() override = default;
};
static_assert(offsetof(CMathRemap, m_Var470) == 0x470, "m_Var470");
static_assert(offsetof(CMathRemap, m_Var510) == 0x510, "m_Var510");
static_assert(sizeof(CMathRemap) == 0x520, "CMathRemap size");

// Emit implicit scalar deleting dtor (server.dll:0x889a90, 348 B)
CMathRemap::CMathRemap() {}
