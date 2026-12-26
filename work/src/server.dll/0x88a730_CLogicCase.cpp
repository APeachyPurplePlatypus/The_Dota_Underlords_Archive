// src: RTTI (.?AVCLogicCase@@ in server.dll:0x88a730, 217 B)
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CLogicCase scalar deleting dtor (size 0x780).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct CEntityIOVariant {
    uint8_t m_aHead[0x18]; // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque variant header
    void* m_pHeapBuf;      // +0x18
    uint16_t m_nFieldType; // +0x20
    uint16_t m_nFlags;     // +0x22
    uint32_t m_nTail;      // +0x24

    ~CEntityIOVariant() {
        if (m_nFlags & 1u) {
            g_pMemAlloc->Free(m_pHeapBuf);
            m_nFlags &= static_cast<uint16_t>(~1u);
        }
        m_pHeapBuf = nullptr;
        m_nFieldType = 0;
    }
};
static_assert(sizeof(CEntityIOVariant) == 0x28, "CEntityIOVariant size");

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x4d0]; // +0x08..+0x4d8 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};
static_assert(sizeof(CBaseEntity) == 0x4d8, "CBaseEntity size");

class CLogicCase : public CBaseEntity {
public:
    CEntityIOVariant m_Cases[16];  // +0x4d8..+0x758
    CEntityIOVariant m_OnDefault;  // +0x758..+0x780

    CLogicCase();
    ~CLogicCase() override = default;
};
static_assert(offsetof(CLogicCase, m_Cases) == 0x4d8, "m_Cases");
static_assert(offsetof(CLogicCase, m_OnDefault) == 0x758, "m_OnDefault");
static_assert(sizeof(CLogicCase) == 0x780, "CLogicCase size");

// Emit implicit scalar deleting dtor (server.dll:0x88a730, 217 B)
CLogicCase::CLogicCase() {}
