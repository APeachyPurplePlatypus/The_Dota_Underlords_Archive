// src: RTTI .?AVCDAC_UI_UnderlordConfig@@ (constructor client.dll 0x229520 registers this handler);
//      str "TabSelected%d", "TabSelected"
// Underlord config panel: switch the "TabSelected" class slot to the 1-based tab class. Real name unknown: FUN_<rva>.
// Canonical recipe: area=game (14.29.30037, --profile valve, /d2OptimizeMagicStatics- /fp:fast).
// Calls the CPanel2D::SwitchClass inline forwarder (IUIPanel slot 160) of the canonical panorama CPanel2D: the CFmtStr
// temporary is built before m_pPanel is read.
#include "../../include/source2/client_panorama_panel_state_handlers.h"
#include "../../include/source2/tier1/fmtstr.h"

bool CDAC_UI_UnderlordConfig::FUN_0022a4e0(int nTab) {
    SwitchClass("TabSelected", CFmtStr("TabSelected%d", nTab + 1));
    return true;
}
