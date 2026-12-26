// src: RTTI .?AVCDAC_DB_Page_Home@@ (client.dll:0x0c88b0, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x0c9610 (sizeof == 0x40).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_DB_Page_Home : public CPanel2D {
public:
    CDAC_DB_Page_Home(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0c9610

    uint64_t m_aFields[4]; // +0x20..+0x40
};
static_assert(sizeof(CDAC_DB_Page_Home) == 0x40, "CDAC_DB_Page_Home size");

// client.dll:0x0c88b0
CPanel2D* CreatePanel_CDAC_DB_Page_Home(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_DB_Page_Home(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
