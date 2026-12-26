// src: RTTI .?AVCDAC_UI_ContextMenuManager@@ (client.dll): destructor (drops the DACShowPlayerContextMenu handler,
//      then the inline CUI_ContextMenuManager destructor and the base panel).
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // scalar deleting destructors of game panels call the out-of-line sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_ui_context_menu_manager.h"

using namespace panorama;

// client.dll:0x11a230 (136 B)
CDAC_UI_ContextMenuManager::~CDAC_UI_ContextMenuManager() {
    if (g_pUIEngine)
        g_pUIEngine->UnregisterForUnhandledEvent(
            g_Event_DACShowPlayerContextMenu,
            UtlMakeDelegate(this, &CDAC_UI_ContextMenuManager::OnShowPlayerContextMenu));
}
