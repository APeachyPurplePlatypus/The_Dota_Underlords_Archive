// FUN_000f48a0; src: str "item_index"; plain function wrapped in a std::function by client.dll:0x0f4440 (the
//      constructor of the panel that owns a panorama::CMagnifingScrollList), which hands it to a child sort. Area game.
#include "../../include/source2/panorama_panel2d.h"

// guess: name. Orders two item panels by their "item_index" attribute.
int SortPanelsByItemIndex(panorama::IUIPanelClient* pLeft, panorama::IUIPanelClient* pRight)
{
    int nLeft = static_cast<panorama::CPanel2D*>(pLeft)->m_pPanel->GetAttribute("item_index", -1);
    int nRight = static_cast<panorama::CPanel2D*>(pRight)->m_pPanel->GetAttribute("item_index", -1);
    if (nLeft == nRight)
        return 0;
    return nLeft < nRight ? -1 : 1;
}
