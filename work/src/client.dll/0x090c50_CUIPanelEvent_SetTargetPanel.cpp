// src: RTTI (.?AV?$CUIPanelEvent2@W4GenericPopupResult_t@@PEBD@panorama@@), vtable slot 2 (+0x10)
//      shared across CUIEvent*/CUIPanelEvent* vtables (client.dll:0x090c50, 68 B).
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panelptr.h"

namespace panorama {

class CUIEventTargetBase {
public:
    virtual ~CUIEventTargetBase();
    uint16_t m_EventType;              // +0x08
    CPanelPtr<IUIPanel> m_TargetPanel; // +0x0c

    // src: RTTI (vtable slot 2 across CUIPanelEvent*/CUIEvent* vtables)
    virtual void SetTargetPanel(const IUIPanel* pPanel);
};
static_assert(offsetof(CUIEventTargetBase, m_TargetPanel) == 0x0c, "m_TargetPanel offset");

void CUIEventTargetBase::SetTargetPanel(const IUIPanel* pPanel) {
    m_TargetPanel = pPanel;
}

} // namespace panorama
