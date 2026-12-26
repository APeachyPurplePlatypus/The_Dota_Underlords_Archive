// src: RTTI (.?AVCLogicGameEventListener@@ in server.dll:0x877510, 195 B)
//      RTTI base (.?AVIGameEventListener2@@, vtable server.dll:0xc8cc08)
//      RTTI base (.?AVCGameEventListener@@, vtable server.dll:0xc8cc20)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CLogicGameEventListener scalar deleting dtor (size 0x490).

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

class IGameEventManager2 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void RemoveListener(void* pListener) = 0; // +0x28
};
extern IGameEventManager2* gameeventmanager; // src: server.dll:0x12b3870

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    bool m_bRegisteredForEvents; // +0x08

    ~CGameEventListener() override {
        if (m_bRegisteredForEvents) {
            if (gameeventmanager) {
                gameeventmanager->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x438]; // +0x08..+0x440 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CLogicGameEventListener : public CBaseEntity, public CGameEventListener {
public:
    uint8_t m_aMid450[0x18];   // +0x450..+0x468 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var468; // +0x468
    uint8_t m_aTail478[0x18];  // +0x478..+0x490 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CLogicGameEventListener();
    ~CLogicGameEventListener() override = default;
};
static_assert(offsetof(CLogicGameEventListener, m_Var468) == 0x468, "m_Var468");
static_assert(sizeof(CLogicGameEventListener) == 0x490, "CLogicGameEventListener size");

// Emit implicit scalar deleting dtor (server.dll:0x877510, 195 B)
CLogicGameEventListener::CLogicGameEventListener() {}
