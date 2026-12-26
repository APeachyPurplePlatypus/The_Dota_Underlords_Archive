#pragma once
// CDAC_UI_InventoryItem (client.dll game UI panel), laid out by workers p8 / p9 for its single-source link-time constructor and
// factory rows.  Conventions as in p5_dac_ui_panels.h (registration helpers: p8_event_registration.h): size from the factory
// allocation, event names from the registrar stubs of the event-type globals, child-pointer names from the ids the
// constructor looks up.  A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p8_event_registration.h"
#include "p3_panorama_button.h"

extern panorama::CPanoramaSymbol g_Event_DACInventoryMouseOver; // src: client.dll:0x10a8de8
extern panorama::CPanoramaSymbol g_Event_DACInventoryMouseOut; // src: client.dll:0x10a8dec
extern panorama::CPanoramaSymbol g_Event_DACInventoryDigitalNavigateOver; // src: client.dll:0x10a8df0
extern panorama::CPanoramaSymbol g_Event_DACInventoryDigitalNavigateHover; // src: client.dll:0x10a8df4
extern panorama::CPanoramaSymbol g_Event_DACInventoryItemActivate; // src: client.dll:0x10a8e10
extern panorama::CPanoramaSymbol g_Event_DACInventoryItemPlacementDigitalNavigateSelect; // src: client.dll:0x10a8df8
extern panorama::CPanoramaSymbol g_Event_DACInventoryItemPlacementDigitalNavigateCancel; // src: client.dll:0x10a8e00
extern panorama::CPanoramaSymbol g_Event_DACInventoryItemPlacementDigitalNavigateStart; // src: client.dll:0x10a8dfc
extern panorama::CPanoramaSymbol g_Event_DACInventoryItemPlacementDigitalNavigateNextHero; // src: client.dll:0x10a8e04
extern panorama::CPanoramaSymbol g_Event_DACInventoryItemPlacementDigitalNavigateUnequip; // src: client.dll:0x10a8e08
extern panorama::CPanoramaSymbol g_Event_DACItemBeingPlaced; // src: client.dll:0x10a8e0c
extern panorama::CPanoramaSymbol g_Event_DragStart; // src: client.dll:0x104c384 (panorama event "DragStart", registrar 0x66950)
extern panorama::CPanoramaSymbol g_Event_DragEnd; // src: client.dll:0x104c394 (panorama event "DragEnd", registrar 0x66700)
extern panorama::CPanoramaSymbol g_Event_DragDrop; // src: client.dll:0x104c38c (panorama event "DragDrop", registrar 0x666a0)
extern panorama::CPanoramaSymbol g_Event_DACHudUpdate; // src: client.dll:0x10a8f28

// src: RTTI .?AVCDAC_UI_InventoryItem@@ (vtable client.dll:0xd28948), constructor 0x169040, factory 0x168fb0 (0x60 bytes)
// src: client.dll:0x168db0 (event "DACShowPrestigeItemPopup", two integer arguments)
panorama::IUIEvent* CreateUIEvent_DACShowPrestigeItemPopup(panorama::IUIPanelClient* pPanel, int nItemDef, int nPlayerSlot);

class CDAC_UI_InventoryItem : public panorama::CButton {
public:
    CDAC_UI_InventoryItem(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x169040
    virtual ~CDAC_UI_InventoryItem();

    bool OnInventoryMouseOver(); // src: client.dll:0x16aa60
    bool OnInventoryMouseOut(); // src: client.dll:0x16ab50
    bool OnInventoryDigitalNavigateOver(); // src: client.dll:0x16ac70
    bool OnInventoryDigitalNavigateHover(); // src: client.dll:0x16acd0
    bool OnInventoryItemActivate(); // src: client.dll:0x16ac20
    bool OnInventoryItemPlacementDigitalNavigateSelect(); // src: client.dll:0x16c040
    bool OnInventoryItemPlacementDigitalNavigateCancel(); // src: client.dll:0x16bd20
    bool OnInventoryItemPlacementDigitalNavigateStart(); // src: client.dll:0x16b390
    bool OnInventoryItemPlacementDigitalNavigateNextHero(); // src: client.dll:0x16ba00
    bool OnInventoryItemPlacementDigitalNavigateUnequip(); // src: client.dll:0x16ba40
    bool OnItemBeingPlaced(int nSlot); // src: client.dll:0x16c810 (one event argument, compared with m_nSlot)
    bool OnDragStart(); // src: client.dll:0x16ae10 (event "DragStart" carries the drag callbacks argument, not declared here)
    bool OnDragEnd(); // src: client.dll:0x16c540 (event "DragEnd", one argument, not declared here)
    bool OnDragDrop(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget,
                    const panorama::CPanelPtr<panorama::IUIPanel>& hDragged); // src: client.dll:0x16c770 (event "DragDrop")
    bool OnHudUpdate(); // src: client.dll:0x16c470

    struct Vector2D GetDragPosition(); // src: client.dll:0x16c2c0; guess: name (the centre of the drag panel)

    // guess: member names (uses: setter client.dll:0x169660 writes +0x20 / +0x30 / +0x34 / +0x50 and clears +0x59;
    // the mouse-over handler 0x16aa60 passes +0x20, +0x34 and +0x5c to the item tooltip event).
    int32_t m_nItemDef;                  // +0x20 0 by default
    panorama::CPanelPtr<panorama::CPanel2D> m_hDragPanel; // +0x24 default-constructed = the invalid handle (compared as a handle, client.dll:0x169562;
                                         //       resolved through CPanelPtr::Get by the placement handler 0x16c810)
    bool m_bDragging;                    // +0x2c
    int32_t m_nSlot;                     // +0x30 -1 by default
    int32_t m_nEntIndex;                 // +0x34 -1 by default
    bool m_bPlacing;                     // +0x38
    panorama::CPanel2D* m_pPlacementTarget; // +0x40 (handlers 0x16b390 / 0x16ba40 set and test it)
    panorama::CPanel2D* m_pParticleScenePanel; // +0x48 child "ParticleScenePanel"
    const class CMsgPublicPlayerState* m_pOwner; // +0x50 guess: name, given to the setter 0x169660 (player_slot +0xc8 read by 0x16c470)
    bool m_bMouseOver;                   // +0x58 (set by the mouse-over handler 0x16ab32, cleared by mouse-out)
    bool m_bLocked;                      // +0x59
    int32_t m_nOwnerPlayerSlot;          // +0x5c -1 by default
};
static_assert(offsetof(CDAC_UI_InventoryItem, m_pParticleScenePanel) == 0x48, "CDAC_UI_InventoryItem layout");
static_assert(sizeof(CDAC_UI_InventoryItem) == 0x60, "CDAC_UI_InventoryItem size");
