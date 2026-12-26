// src: RTTI CDAC_UI_Panorama_Tutorial; str "file://{resources}/layout/dac_ui_panorama_tutorial.xml"
// Panel factory (stored by the panel-type registration stub 0x152c0); the class constructor is inline in it.
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
// client.dll:0x1a1950
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_panorama_switchclass_handlers.h"

// guess: name (panel-type factory, signature (id, parent) from the registration table)
panorama::CPanel2D* CreatePanel_CDAC_UI_Panorama_Tutorial(const char* pchPanelID, panorama::IUIPanel* pParent)
{
    return new CDAC_UI_Panorama_Tutorial(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr,
                                         pchPanelID);
}
