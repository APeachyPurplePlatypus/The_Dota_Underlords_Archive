// src: RTTI .?AVCUI_ContextMenuManager@@ (vtable client.dll:0xebd2a8),
//      .?AVCDAC_UI_ContextMenuManager@@ (vtable client.dll:0xd1bc88);
//      str "DACShowPlayerContextMenu" (0x10a8b04), "DACShowChatLineContextMenu" (0x10a8a94),
//          "DACPartyShowContextMenu" (0x10a8ab4).
//      Panel factory (client.dll:0x11a0d0, 352 B) with inlined base and derived constructors.
// src: guess - free-function name CreatePanel_CDAC_UI_ContextMenuManager, handler names
//      OnShowChatLineContextMenu and OnPartyShowContextMenu.
// Link-time form: built with /GL and linked (work/toolchain/link_ltcg.py). Plain compile reads g_pUIEngine after
// the derived vtable store; shipped code and /GL build hoist the g_pUIEngine load before it.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/panorama/iuiengine.h"

using namespace panorama;

extern CPanoramaSymbol g_Event_DACShowPlayerContextMenu;    // src: client.dll:0x10a8b04 (CUIPanelEvent1<uint64>)
extern CPanoramaSymbol g_Event_DACShowChatLineContextMenu;  // src: client.dll:0x10a8a94 (CUIPanelEvent0)
extern CPanoramaSymbol g_Event_DACPartyShowContextMenu;     // src: client.dll:0x10a8ab4 (CUIPanelEvent0)

// src: RTTI .?AVCUI_ContextMenuManager@@ (vtable client.dll:0xebd2a8, sizeof 0x20)
class CUI_ContextMenuManager : public CPanel2D {
public:
    CUI_ContextMenuManager(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->SetHitTest(false);
    }
    virtual ~CUI_ContextMenuManager() override {} // deleting destructor client.dll:0x93b700
};
static_assert(sizeof(CUI_ContextMenuManager) == 0x20, "CUI_ContextMenuManager size");

// src: RTTI .?AVCDAC_UI_ContextMenuManager@@ (vtable client.dll:0xd1bc88, sizeof 0x20)
class CDAC_UI_ContextMenuManager : public CUI_ContextMenuManager {
public:
    CDAC_UI_ContextMenuManager(CPanel2D* pParent, const char* pchPanelID)
        : CUI_ContextMenuManager(pParent, pchPanelID)
    {
        if (g_pUIEngine) {
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACShowPlayerContextMenu,
                UtlMakeDelegate(this, &CDAC_UI_ContextMenuManager::OnShowPlayerContextMenu));
        }
        if (g_pUIEngine) {
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACShowChatLineContextMenu,
                UtlMakeDelegate(this, &CDAC_UI_ContextMenuManager::OnShowChatLineContextMenu));
        }
        if (g_pUIEngine) {
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACPartyShowContextMenu,
                UtlMakeDelegate(this, &CDAC_UI_ContextMenuManager::OnPartyShowContextMenu));
        }
    }
    virtual ~CDAC_UI_ContextMenuManager() override; // src: client.dll:0x11a230

    bool OnShowPlayerContextMenu(const CPanelPtr<IUIPanel>& pPanel, uint64_t ulSteamID); // src: client.dll:0x11a2c0
    bool OnShowChatLineContextMenu(const CPanelPtr<IUIPanel>& pPanel);                   // src: client.dll:0x11a4f0
    bool OnPartyShowContextMenu(const CPanelPtr<IUIPanel>& pPanel);                      // src: client.dll:0x11aaa0
};
static_assert(sizeof(CDAC_UI_ContextMenuManager) == 0x20, "CDAC_UI_ContextMenuManager size");

// client.dll:0x11a0d0
CPanel2D* CreatePanel_CDAC_UI_ContextMenuManager(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_ContextMenuManager(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
