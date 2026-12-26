// src: RTTI .?AVCDAC_DB_Page_Heropedia_Synergies@@ (client.dll:0x0c6800, 295 B).
//      str "file://{resources}/layout/dac_db_page_heropedia_synergies.xml", "SynergyList".
//      Panel factory with inlined CDAC_DB_Page_Heropedia_Synergies ctor (reuses client_ui_page.h).
// guess: free-function name CreatePanel_CDAC_DB_Page_Heropedia_Synergies and member names.

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_ui_page.h"

using namespace panorama;

class CDAC_DB_Page_Heropedia_Synergies : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Heropedia_Synergies(CPanel2D* pParent, const char* pchPanelID)
        : CDAC_DB_Page(pParent, pchPanelID)
        , m_bPopulated(false) {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_heropedia_synergies.xml", false, false);
        IUIPanel* pList = m_pPanel->FindChildInLayoutFileRequired("SynergyList");
        m_pSynergyList = pList ? static_cast<CPanel2D*>(pList->ClientPtr()) : nullptr;
    }

    bool m_bPopulated;          // +0x28
    CPanel2D* m_pSynergyList;   // +0x30
};
static_assert(sizeof(CDAC_DB_Page_Heropedia_Synergies) == 0x38, "CDAC_DB_Page_Heropedia_Synergies size");

// client.dll:0x0c6800
CPanel2D* CreatePanel_CDAC_DB_Page_Heropedia_Synergies(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_DB_Page_Heropedia_Synergies(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
