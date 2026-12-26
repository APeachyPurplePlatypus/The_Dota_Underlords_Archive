// src: disasm client.dll:0x077850, str "client_ui_panel"; guess: function and style method names
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/iuiwindow.h"

namespace panorama {

class IUIPanelStyleVisibility : public IUIPanelStyle {
public:
    virtual void ReservedStyleSlot113() = 0;
    virtual void ReservedStyleSlot114() = 0;
    virtual void ReservedStyleSlot115() = 0;
    virtual void ReservedStyleSlot116() = 0;
    virtual void ReservedStyleSlot117() = 0;
    virtual void ReservedStyleSlot118() = 0;
    virtual void ReservedStyleSlot119() = 0;
    virtual void ReservedStyleSlot120() = 0;
    virtual bool BIsVisibilityCollapsed() = 0; // slot 121 (+0x3c8) guess: name
};

} // namespace panorama

bool BWindowHasVisibleClientUIPanel(panorama::IUIWindow* pWindow) {
    const CUtlLinkedList<panorama::IUIPanel*, unsigned short>& listPanels = pWindow->GetPanels();
    for (unsigned short idx = listPanels.Head(); idx != listPanels.InvalidIndex(); idx = listPanels.Next(idx)) {
        panorama::IUIPanel* pRootPanel = listPanels.Element(idx);
        if (static_cast<panorama::IUIPanelStyleVisibility*>(pRootPanel->AccessIUIStyleDirty())->BIsVisibilityCollapsed()) {
            continue;
        }
        panorama::IUIPanel* pClientUIPanel = pRootPanel->FindChild("client_ui_panel");
        if (!pClientUIPanel) {
            return true;
        }
        if (static_cast<panorama::IUIPanelStyleVisibility*>(pClientUIPanel->AccessIUIStyleDirty())->BIsVisibilityCollapsed()) {
            continue;
        }
        if (pClientUIPanel->GetChildCount() != 1) {
            return true;
        }
        panorama::IUIPanel* pFirstChild = pClientUIPanel->GetFirstChild();
        if (!pFirstChild) {
            return true;
        }
        if (!static_cast<panorama::IUIPanelStyleVisibility*>(pFirstChild->AccessIUIStyleDirty())->BIsVisibilityCollapsed()) {
            return true;
        }
    }
    return false;
}
