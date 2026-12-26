// src: RTTI .?AVCDAC_DB_Page_Loadout@@ (client.dll:0x0cb6a0, 139 B).
//      Sibling of CDAC_DB_Page_Credits factory (client.dll:0x0b3760); calls
//      out-of-line constructor client.dll:0x0cba30.
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_db_page_loadout.h"

using namespace panorama;

class CDAC_DB_Page_Loadout_FactoryView : public CDAC_DB_Page_Loadout {
public:
    CDAC_DB_Page_Loadout_FactoryView(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0cba30
};
static_assert(sizeof(CDAC_DB_Page_Loadout_FactoryView) == 0xb0, "CDAC_DB_Page_Loadout_FactoryView size");

// client.dll:0x0cb6a0
CPanel2D* CreatePanel_CDAC_DB_Page_Loadout(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_DB_Page_Loadout_FactoryView(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
