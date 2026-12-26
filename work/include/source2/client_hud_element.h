#pragma once
// src: RTTI (.?AVCHudElement@@ in client.dll:0x8b10b0)
// Canonical Source 2 CHudElement header (reads tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "tier0_memalloc.h"

extern void HudElement_DestroyPool(void* pMem, size_t nSize); // src: client.dll:0x74100

#include "gameeventlistener.h"
#include "gamemessage_hooks.h"

class CHud;

// src: RTTI - CHudElement vtable 0xea1b28. Destructor 0x8b1110 restores
// CGameEventListener and removes this listener via g_pGameEventManager2.
class CHudElement : public CGameEventListener {
public:
    virtual ~CHudElement(); // src: client.dll:0x8b1110 (??_G @ 0x8b10b0)

    void FireGameEvent(IGameEvent* event) override; // slot 1
    // src: guess - slot 2 stores the HUD pointer, slots 3 and 4 return false and true.
    virtual void SetHud(CHud* hud);
    virtual bool Slot03();
    virtual bool Slot04();
    virtual void Shutdown(); // slot 5

    // src: guess - CHudCloseCaption constructor 0x8b2590, setter 0x8b12a0,
    // visibility check 0x8b12b0 and vector cleanup in ~CHudElement.
    bool m_bActive;                        // +0x10
    int m_iHiddenBits;                     // +0x14
    int m_nSplitScreenSlot;                // +0x18
    CAutoGameMessageHooks* m_pMessageHooks; // +0x20
    const char* m_pElementName;            // +0x28
    CUtlVector<int> m_RenderGroups;         // +0x30
    CHud* m_pHud;                          // +0x48

    static void operator delete(void* pMem) {
        g_pMemAlloc->Free(pMem);
    }
    static void operator delete(void* pMem, size_t nSize) {
        HudElement_DestroyPool(pMem, nSize);
    }
};
static_assert(sizeof(CHudElement) == 0x50, "CHudElement size");
static_assert(offsetof(CHudElement, m_pMessageHooks) == 0x20, "CHudElement hooks");
