// src: RTTI .?AVCDAC_DB_Page_Heropedia_Items@@ (client.dll:0x0b81b0, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x0b8240 (sizeof == 0x50).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_DB_Page_Heropedia_Items : public CPanel2D {
public:
    CDAC_DB_Page_Heropedia_Items(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0b8240

    uint64_t m_aFields[6]; // +0x20..+0x50
};
static_assert(sizeof(CDAC_DB_Page_Heropedia_Items) == 0x50, "CDAC_DB_Page_Heropedia_Items size");

// client.dll:0x0b81b0
CPanel2D* CreatePanel_CDAC_DB_Page_Heropedia_Items(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_DB_Page_Heropedia_Items(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
