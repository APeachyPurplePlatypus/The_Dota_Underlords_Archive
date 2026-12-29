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
#include "tier1/utlmap.h"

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
    virtual void Shutdown(); // slot 5 (+0x28)
    // src: public Source SDK game/client/hud_element.h; vtable client.dll:0xea1b28 slots 6..17
    virtual void VidInit();             // slot 6 (+0x30): called by CHud::VidInit (client.dll:0x8b1601)
    virtual void LevelInit();           // slot 7 (+0x38)
    virtual void LevelShutdown();       // slot 8 (+0x40)
    virtual void Init();                // slot 9 (+0x48)
    virtual void Reset();               // slot 10 (+0x50): called by CHud::VidInit (client.dll:0x8b1642)
    virtual void ProcessInput();        // slot 11 (+0x58)
    virtual void OnThink();             // slot 12 (+0x60): called by CSource2Client::HudUpdate (client.dll:0x81ba60)
    virtual void ApplySchemeSettings(); // slot 13 (+0x68)
    virtual const char* GetName();      // slot 14 (+0x70)
    virtual bool ShouldDraw();          // slot 15 (+0x78): client.dll:0x8b12b0, called by HudUpdate (0x81ba47)
    virtual bool IsActive();            // slot 16 (+0x80): client.dll:0x8acc50
    virtual void SetActive(bool bActive); // slot 17 (+0x88): client.dll:0x8b12a0, called by HudUpdate (0x81ba53)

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

struct CHudElementEntry {
    CHudElement* m_pElement; // +0x00
};

// Per-splitscreen HUD state returned by GetHud (client.dll:0x8b14e0); client_hud_texture.h defines the separate
// global icon table (client.dll:0x10c7f88) under the name CHud.
struct CHudState {
    int m_iKeyBits;                                         // +0x00
    float m_flMouseSensitivity;                             // +0x04
    float m_flMouseSensitivityFactor;                       // +0x08
    float m_flFOVSensitivityAdjust;                         // +0x0c
    CUtlMap<const char*, CHudElementEntry*, int> m_HudList; // +0x10..+0x40
    CUtlMap<const char*, void*, int> m_RenderGroups;        // +0x40..+0x70 guess: field
    int m_iHiddenBits;                                      // +0x70 guess: field
    int m_iRes;                                             // +0x74 guess: field
    int m_iScreenWidth;                                     // +0x78 guess: field
    int m_iScreenHeight;                                    // +0x7c guess: field
    float m_flScreenShotTime;                               // +0x80
    int m_nSplitScreenSlot;                                 // +0x84
    bool m_bActive;                                         // +0x88
    bool m_bHudTexturesLoaded;                              // +0x89
};
static_assert(offsetof(CHudState, m_HudList) == 0x10, "CHudState::m_HudList");
static_assert(offsetof(CHudState, m_flScreenShotTime) == 0x80, "CHudState::m_flScreenShotTime");
static_assert(offsetof(CHudState, m_bActive) == 0x88, "CHudState::m_bActive");

struct CHudGameSystem;
extern CHudGameSystem* g_pHudGameSystem; // src: client.dll:0x118f5d0
extern CHudState* GetHud(int nSplitSlot = -1); // src: client.dll:0x8b14e0
