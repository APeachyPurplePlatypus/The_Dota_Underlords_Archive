#pragma once
// src: RTTI (.?AVCDAC_HUD_ItemDisplay@@, .?AVCPanel2D@panorama@@ in client.dll:0x0f04b0)
// Canonical Source 2 CDAC_HUD_ItemDisplay header (reads panorama_panel2d.h & gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"
#include "tier1/utlvector.h"
#include "client_panorama_uievent_factories_ext.h" // item_definition_index_t

struct CHudItemEntryA;

// guess: name. A panel the display made for the selected player (0xf1850 deletes them).
struct HudItemEntryB_t {
    panorama::CPanel2D* m_pPanel; // +0x00
    uint64_t m_ulUnk08;           // +0x08 not read yet
};
static_assert(sizeof(HudItemEntryB_t) == 0x10, "HudItemEntryB_t size");

extern panorama::CPanoramaSymbol g_Event_DACHudUpdate;             // src: client.dll:0x10a8f28
extern panorama::CPanoramaSymbol g_Event_DACMainUpdate;            // src: client.dll:0x10a8f90
extern panorama::CPanoramaSymbol g_Event_DACStartDraggingItem;     // src: client.dll:0x10a8f14
extern panorama::CPanoramaSymbol g_Event_DACStopDraggingItem;      // src: client.dll:0x10a8f18
extern panorama::CPanoramaSymbol g_Event_DACSelectedPlayerChanged; // src: client.dll:0x10a8f20
extern panorama::CPanoramaSymbol g_Event_DACClickedMapProp;        // src: client.dll:0x10a8f1c

// src: RTTI .?AVCDAC_HUD_ItemDisplay@@ (vtable client.dll:0xd1f230; bases CPanel2D, IUIPanelClient only),
//      constructor 0x0f02c0, factory 0x0f0230 (0x58 bytes).
class CDAC_HUD_ItemDisplay : public panorama::CPanel2D {
public:
    CDAC_HUD_ItemDisplay(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0f02c0
    ~CDAC_HUD_ItemDisplay() override;                                           // src: client.dll:0x0f04b0

    // Handlers registered by the constructor (guess: names from the event names; arguments not declared).
    bool OnUpdate();                // src: client.dll:0xf05b0 (DACHudUpdate and DACMainUpdate; one function)
    bool OnStartDraggingItem(item_definition_index_t nItemDef); // src: client.dll:0xf17d0 (one event argument)
    bool OnStopDraggingItem();      // src: client.dll:0xf1810
    bool OnSelectedPlayerChanged(); // src: client.dll:0xf1850
    bool OnClickedMapProp();        // src: client.dll:0xf1910

    CUtlVector<CHudItemEntryA*> m_vecEntriesA; // +0x20..+0x38
    item_definition_index_t m_nDraggedItemDef;         // +0x38 guess: name and type (a 32-bit value class that zeroes itself:
                                                       //       the constructor stores it in member order between the vectors)
    CUtlVector<HudItemEntryB_t> m_vecEntriesB; // +0x40..+0x58
};
static_assert(offsetof(CDAC_HUD_ItemDisplay, m_vecEntriesA) == 0x20, "CDAC_HUD_ItemDisplay::m_vecEntriesA");
static_assert(offsetof(CDAC_HUD_ItemDisplay, m_vecEntriesB) == 0x40, "CDAC_HUD_ItemDisplay::m_vecEntriesB");
static_assert(sizeof(CDAC_HUD_ItemDisplay) == 0x58, "CDAC_HUD_ItemDisplay size");
