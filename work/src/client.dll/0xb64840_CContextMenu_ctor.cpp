// src: RTTI .?AVCContextMenu@panorama@@ (vtable client.dll:0xcd0f58), base .?AVCPanel2D@panorama@@
// panorama::CContextMenu::CContextMenu (client.dll:0xb64840): base CPanel2D(parent, id), two panel
// pointers default to the invalid handle, then the out-of-line setup takes the target panel.
// guess: member and setup names. FUN_00b652d0 stores the target's handle at +0x20 and reads
// str "ContextMenuFadoutTime".
// Recipe: panorama area, 14.29.30037 valve /fp:fast.

#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

class CContextMenu : public CPanel2D {
public:
    CContextMenu(CPanel2D* pParent, const char* pchPanelID, CPanel2D* pTargetPanel);
    virtual ~CContextMenu();

    // FUN_00b652d0
    void Initialize(CPanel2D* pTargetPanel);

    CPanelPtr<CPanel2D> m_pTargetPanel;   // +0x20
    CPanelPtr<CPanel2D> m_pContentPanel;  // +0x28
};
static_assert(offsetof(CContextMenu, m_pTargetPanel) == 0x20, "CContextMenu::m_pTargetPanel");

CContextMenu::CContextMenu(CPanel2D* pParent, const char* pchPanelID, CPanel2D* pTargetPanel)
    : CPanel2D(pParent, pchPanelID)
{
    Initialize(pTargetPanel);
}

} // namespace panorama
