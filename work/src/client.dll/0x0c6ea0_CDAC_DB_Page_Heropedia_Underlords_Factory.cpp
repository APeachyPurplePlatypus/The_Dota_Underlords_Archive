// src: RTTI .?AVCDAC_DB_Page_Heropedia_Underlords@@ (client.dll:0x0c6ea0, 320 B).
//      str "file://{resources}/layout/dac_db_page_heropedia_underlords.xml".
//      Panel factory with inlined ctor (reuses client_ui_page.h & panorama/iuiengine.h).
// guess: free-function name CreatePanel_CDAC_DB_Page_Heropedia_Underlords, event/handler/member names.

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_ui_page.h"
#include "../../include/source2/panorama/iuiengine.h"

using namespace panorama;

extern CPanoramaSymbol g_symHeropediaUnderlordsEvent; // client.dll:0x10a86cc

class CDAC_DB_Page_Heropedia_Underlords : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Heropedia_Underlords(CPanel2D* pParent, const char* pchPanelID)
        : CDAC_DB_Page(pParent, pchPanelID)
        , m_bPopulated(false) {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_heropedia_underlords.xml", false, false);
        if (g_pUIEngine) {
            g_pUIEngine->RegisterEventHandler(
                g_symHeropediaUnderlordsEvent,
                static_cast<IUIPanelClient*>(this),
                UtlMakeDelegate(this, &CDAC_DB_Page_Heropedia_Underlords::OnHeropediaUnderlordsEvent));
        }
    }

    bool OnHeropediaUnderlordsEvent(); // src: client.dll:0x0c7730

    bool m_bPopulated; // +0x28
};
static_assert(sizeof(CDAC_DB_Page_Heropedia_Underlords) == 0x30, "CDAC_DB_Page_Heropedia_Underlords size");

// client.dll:0x0c6ea0
CPanel2D* CreatePanel_CDAC_DB_Page_Heropedia_Underlords(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_DB_Page_Heropedia_Underlords(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
