// src: RTTI .?AVCDAC_DB_Page_Loadout@@ (constructor client.dll 0x0cba30 registers this handler);
//      str "Show%s", "CurrentCategory"
// Loadout page: switch the "CurrentCategory" class slot to "Show<category>". Real name unknown: FUN_<rva>.
// Canonical recipe: area=game (14.29.30037, --profile valve, /d2OptimizeMagicStatics- /fp:fast).
// Calls the CPanel2D::SwitchClass inline forwarder (IUIPanel slot 160) of the canonical panorama CPanel2D: the CFmtStr
// temporary is built before m_pPanel is read.
#include "../../include/source2/client_db_page_loadout.h"
#include "../../include/source2/tier1/fmtstr.h"

bool CDAC_DB_Page_Loadout::FUN_000ccdf0(const char* pszCategory) {
    SwitchClass("CurrentCategory", CFmtStr("Show%s", pszCategory));
    return true;
}
