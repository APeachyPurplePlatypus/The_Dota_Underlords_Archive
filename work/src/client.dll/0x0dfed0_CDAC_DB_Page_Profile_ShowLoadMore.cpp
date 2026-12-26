// src: str "LoadMore"; called by the match list functions of CDAC_DB_Page_Profile (client.dll:0xde871, 0xe0190)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_db_page_profile.h"
#include "source2/panorama/panel_children.h"

using namespace panorama;

// client.dll:0x0dfed0
void CDAC_DB_Page_Profile::ShowLoadMore(bool bShow) {
    for (CPanel2D* pChild : PanelChildren<CPanel2D>{m_pMatchList}) {
        if (pChild->m_pPanel->GetAttribute("LoadMore", 0)) {
            delete pChild;
            break;
        }
    }
    if (bShow) {
        CPanel2D* pLoadMore = new CPanel2D(m_pMatchList, "LoadMore");
        pLoadMore->m_pPanel->SetAttribute("LoadMore", 1);
        pLoadMore->m_pPanel->LoadLayoutSnippet("LoadMore");
    }
}
