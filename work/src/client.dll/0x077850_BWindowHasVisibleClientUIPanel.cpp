// src: disasm client.dll:0x077850, str "client_ui_panel"; guess: function and style method names
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/iuiwindow.h"

bool BWindowHasVisibleClientUIPanel(panorama::IUIWindow* pWindow) {
    const CUtlLinkedList<panorama::IUIPanel*, unsigned short>& listPanels = pWindow->GetPanels();
    for (unsigned short idx = listPanels.Head(); idx != listPanels.InvalidIndex(); idx = listPanels.Next(idx)) {
        panorama::IUIPanel* pRootPanel = listPanels.Element(idx);
        if (pRootPanel->AccessIUIStyleDirty()->BIsVisibilityCollapsed()) {
            continue;
        }
        panorama::IUIPanel* pClientUIPanel = pRootPanel->FindChild("client_ui_panel");
        if (!pClientUIPanel) {
            return true;
        }
        if (pClientUIPanel->AccessIUIStyleDirty()->BIsVisibilityCollapsed()) {
            continue;
        }
        if (pClientUIPanel->GetChildCount() != 1) {
            return true;
        }
        panorama::IUIPanel* pFirstChild = pClientUIPanel->GetFirstChild();
        if (!pFirstChild) {
            return true;
        }
        if (!pFirstChild->AccessIUIStyleDirty()->BIsVisibilityCollapsed()) {
            return true;
        }
    }
    return false;
}
