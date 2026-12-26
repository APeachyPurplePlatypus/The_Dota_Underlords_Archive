// src: RTTI (.?AVCTriggerBrush@@ in server.dll:0x896ed0, 366 B)
//      RTTI base (.?AVCBaseModelEntity@@, vtable server.dll:0xedfd78)
//      RTTI member (.?AVCCollisionProperty@@, vtable server.dll:0xf084a0)
//      RTTI member (.?AVCGlowProperty@@, vtable server.dll:0xf2a0c0)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CTriggerBrush scalar deleting dtor (size 0x6b0).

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

class ISceneSystem {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void CloseResourceHandle(void* pBinding) = 0; // +0x88
};
extern ISceneSystem* g_pSceneSystem; // src: server.dll:0x1254468 (SceneSystem_002)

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

struct CStrongHandleRaw {
    void* m_pBinding;
    ~CStrongHandleRaw() {
        void* p = m_pBinding;
        m_pBinding = nullptr;
        if (p) {
            g_pSceneSystem->CloseResourceHandle(p);
        }
    }
};

class CCollisionProperty {
public:
    virtual void Placeholder() {}
    uint8_t m_aData[0xa0]; // +0x08..+0xa8 // RULE-EXCEPTION: filler-member, opaque CCollisionProperty fields
    ~CCollisionProperty() {}
};
static_assert(sizeof(CCollisionProperty) == 0xa8, "CCollisionProperty size");

class CGlowProperty {
public:
    virtual void Placeholder() {}
    uint8_t m_aHead08[0x18];       // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque CGlowProperty fields
    CStrongHandleRaw m_hMat20;     // +0x20 (+0x570)
    CStrongHandleRaw m_hMat28;     // +0x28 (+0x578)
    uint8_t m_aMid30[0x11];        // +0x30..+0x41 // RULE-EXCEPTION: filler-member, opaque CGlowProperty fields
    bool m_bFlashing;              // +0x41 (+0x591)
    uint8_t m_aTail42[0xbe];       // +0x42..+0x100 // RULE-EXCEPTION: filler-member, opaque CGlowProperty tail

    ~CGlowProperty() {
        if (m_bFlashing) {
            m_bFlashing = false;
        }
    }
};
static_assert(sizeof(CGlowProperty) == 0x100, "CGlowProperty size");

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x4a0]; // +0x08..+0x4a8 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};
static_assert(sizeof(CBaseEntity) == 0x4a8, "CBaseEntity size");

class CBaseModelEntity : public CBaseEntity {
public:
    CCollisionProperty m_Collision; // +0x4a8
    CGlowProperty m_Glow;           // +0x550

    ~CBaseModelEntity() override {}
};
static_assert(sizeof(CBaseModelEntity) == 0x650, "CBaseModelEntity size");

class CTriggerBrush : public CBaseModelEntity {
public:
    CEntityIOVariant m_Var650; // +0x650
    uint8_t m_aMid660[0x18];   // +0x660..+0x678 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var678; // +0x678
    uint8_t m_aMid688[0x18];   // +0x688..+0x6a0 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var6a0; // +0x6a0
    uint8_t m_aTail6b0[0x08];  // +0x6b0..+0x6b8 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CTriggerBrush();
    ~CTriggerBrush() override = default;
};
static_assert(offsetof(CTriggerBrush, m_Var650) == 0x650, "m_Var650");
static_assert(offsetof(CTriggerBrush, m_Var678) == 0x678, "m_Var678");
static_assert(offsetof(CTriggerBrush, m_Var6a0) == 0x6a0, "m_Var6a0");
static_assert(sizeof(CTriggerBrush) == 0x6b8, "CTriggerBrush size");

// Emit implicit scalar deleting dtor (server.dll:0x896ed0, 366 B)
CTriggerBrush::CTriggerBrush() {}
