// src: RTTI (.?AVClientModeDACNormal@@, .?AVClientModeShared@@, .?AVIClientMode@@, .?AVCGameEventListener@@)
//      disasm client.dll:0x0359b0 (139 B), 0x035a40 (139 B) - dynamic initializers for global ClientModeDACNormal instances

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/gameeventlistener.h"

class IClientViewport;

// src: guess - 0x20-byte helper owned by ClientModeShared (client.dll:0x0359b0, dtor 0x70d160)
struct CClientModeObjectList {
    ~CClientModeObjectList(); // src: client.dll:0x70d160

    CUtlVector<void*> m_Elements; // +0x00
    bool m_bActive = true;        // +0x18
};
static_assert(sizeof(CClientModeObjectList) == 0x20, "CClientModeObjectList size");

class IClientMode {
public:
    virtual ~IClientMode() {}
};

template <typename T>
class CClientModePtr {
public:
    explicit CClientModePtr(T* p = nullptr) : m_p(p) {}
    ~CClientModePtr() {
        T* p = m_p;
        m_p = nullptr;
        delete p;
    }
    T* m_p;
};

class ClientModeShared : public IClientMode, public CGameEventListener {
public:
    ClientModeShared() : m_pObjectList(new CClientModeObjectList()) {
        m_pViewport = nullptr;
        m_nModeFlags = 0;
        m_nViewportWidth = -1;
        m_nViewportHeight = -1;
        m_bLayoutDirty = false;
        m_bInGame = false;
    }

    virtual ~ClientModeShared() override {}

    void FireGameEvent(IGameEvent* pEvent) override;

    int32_t m_nModeFlags;                        // +0x18
    int32_t m_nViewportWidth;                    // +0x1c
    int32_t m_nViewportHeight;                   // +0x20
    bool m_bLayoutDirty;                         // +0x24
    bool m_bInGame;                              // +0x25
    IClientViewport* m_pViewport;                // +0x28
    void* m_pChatElement;                        // +0x30
    CClientModePtr<CClientModeObjectList> m_pObjectList; // +0x38
};
static_assert(offsetof(ClientModeShared, m_nModeFlags) == 0x18, "m_nModeFlags");
static_assert(offsetof(ClientModeShared, m_nViewportWidth) == 0x1c, "m_nViewportWidth");
static_assert(offsetof(ClientModeShared, m_bLayoutDirty) == 0x24, "m_bLayoutDirty");
static_assert(offsetof(ClientModeShared, m_pViewport) == 0x28, "m_pViewport");
static_assert(offsetof(ClientModeShared, m_pObjectList) == 0x38, "m_pObjectList");
static_assert(sizeof(ClientModeShared) == 0x40, "ClientModeShared size");

class ClientModeDACNormal : public ClientModeShared {
public:
    ClientModeDACNormal() {}
    virtual ~ClientModeDACNormal() override {}
};

static ClientModeDACNormal s_ClientModeDACNormal;
static ClientModeDACNormal s_ClientModeDACFullscreen;
