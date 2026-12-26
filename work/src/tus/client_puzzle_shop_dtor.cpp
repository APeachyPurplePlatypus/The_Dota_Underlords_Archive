// game/client/dac/ui/dac_ui_puzzle_shop.cpp
// src: RTTI (.?AVCDAC_UI_Puzzle_Shop@@ vtable client.dll:0xd44700 / +0x20 0xd44980,
//            .?AVCUI_Root@@, .?AVCPanel2D@panorama@@, .?AVIUIPanelClient@panorama@@,
//            .?AVCGameEventListener@@ +0x20, .?AVIGameEventListener2@@ +0x20);
//      str "file://{resources}/layout/dac_ui_puzzle_shop.xml", "AllianceDescContainer",
//          "UnitsShopContainer", "DragUnitTooltipSnippet";
//      ctor client.dll:0x1dc2b0, base dtor CUI_Root::~CUI_Root client.dll:0x943aa0,
//      singleton client.dll:0x1181688, sized operator delete client.dll:0xacbeb0.
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules `s_pInstance = nullptr` between the two vtable stores (client.dll:0x1dc8e5..0x1dc8ec).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_ui_root.h"
#include "source2/client_game_particle_manager.h"
#include "source2/panorama/panelptr.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class CDAC_UI_Puzzle_Shop : public CUI_Root {
public:
    static CDAC_UI_Puzzle_Shop* s_pInstance; // src: client.dll:0x1181688; guess: name (set in ctor 0x1dc322, cleared in dtor 0x1dc8e5)

    ~CDAC_UI_Puzzle_Shop() override; // src: client.dll:0x1dc8c0 (169 B, scalar deleting dtor, slot 57)


    // CDAC_UI_Puzzle_Shop members (verified from ctor 0x1dc2b0 and handlers 0x1dca30..0x1e01c0)
    bool m_bNeedsRefresh;                                // +0x50 (init true in ctor 0x1dc2ca)
    const void* m_pPuzzleDef;                            // +0x58 (ctor 0x1dc2ce / 0x1dc894)
    panorama::CPanelPtr<panorama::IUIPanel> m_hDragTip;  // +0x60 ("DragUnitTooltipSnippet", ctor 0x1dc2e7)
    int32_t m_nSelectedAllianceIndex;                    // +0x68 (ctor 0x1dc308, handler 0x1e01e1)
    bool m_bCanAffordSelection;                          // +0x6c (written 0x1dda1f, zeroed 0x1dc30b)
    float m_flDragStartTime;                             // +0x70 (written 0x1de72f, read 0x1def4b)
    panorama::CPanel2D* m_pAllianceDescContainer;        // +0x78 ("AllianceDescContainer", ctor 0x1dc843)
    panorama::CPanel2D* m_pUnitsShopContainer;           // +0x80 ("UnitsShopContainer", ctor 0x1dc86f)
    int32_t m_nDragUnitID;                               // +0x88 guess: name
    int32_t m_nDragUnitRank;                             // +0x8c guess: name
    int32_t m_nDragOriginX;                              // +0x90 guess: name
    int32_t m_nDragOriginY;                              // +0x94 guess: name
    int32_t m_nDragOffsetX;                              // +0x98 guess: name
    int32_t m_nDragOffsetY;                              // +0x9c guess: name
    void* m_pDragSourcePanel;                            // +0xa0 guess: name
    void* m_pDragTargetPanel;                            // +0xa8 guess: name
    int32_t m_nDragState;                                // +0xb0 (zeroed in ctor 0x1dc30f; guess: name)
    CParticleEffectReference m_DragEffectRef;            // +0xb8..+0xd0 (unlinked in dtor 0x1dc8f3..0x1dc93c)
    void* m_pDragEffectSelf;                             // +0xd0 (set to &m_DragEffectRef in ctor 0x1dc304)
    uint32_t m_hHoverSoundGuid;                          // +0xd8 (zeroed 0x1dc315, SndOpEventGuid in 0x1de3f4/0x1de64f)
    int32_t m_nHoverSoundPriority;                       // +0xdc (set to 1 in 0x1de655, tested in 0x1de418)
};
static_assert(offsetof(CDAC_UI_Puzzle_Shop, m_pAllianceDescContainer) == 0x78, "CDAC_UI_Puzzle_Shop::m_pAllianceDescContainer");
static_assert(offsetof(CDAC_UI_Puzzle_Shop, m_DragEffectRef) == 0xb8, "CDAC_UI_Puzzle_Shop::m_DragEffectRef");
static_assert(offsetof(CDAC_UI_Puzzle_Shop, m_hHoverSoundGuid) == 0xd8, "CDAC_UI_Puzzle_Shop::m_hHoverSoundGuid");
static_assert(sizeof(CDAC_UI_Puzzle_Shop) == 0xe0, "CDAC_UI_Puzzle_Shop size");

// src: client.dll:0x1dc8c0 (169 B, scalar deleting dtor)
CDAC_UI_Puzzle_Shop::~CDAC_UI_Puzzle_Shop() {
    s_pInstance = nullptr;
}
