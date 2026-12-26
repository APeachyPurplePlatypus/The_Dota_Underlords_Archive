// src: RTTI .?AVCDAC_DB_Page_Underlords@@ (client.dll:0x0e1e60, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x0e2280 (sizeof == 0x38).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_DB_Page_Underlords : public CPanel2D {
public:
    CDAC_DB_Page_Underlords(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0e2280

    uint64_t m_aFields[3]; // +0x20..+0x38
};
static_assert(sizeof(CDAC_DB_Page_Underlords) == 0x38, "CDAC_DB_Page_Underlords size");

// client.dll:0x0e1e60
CPanel2D* CreatePanel_CDAC_DB_Page_Underlords(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_DB_Page_Underlords(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
