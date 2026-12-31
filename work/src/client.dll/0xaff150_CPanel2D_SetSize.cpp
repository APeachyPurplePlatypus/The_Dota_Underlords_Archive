// src: client.dll:0xaff150 (97 B), panorama::CPanel2D::SetSize (non-virtual, panel2d.h:142).
// Each setter re-fetches the style via m_pPanel->AccessIUIStyleDirty() (IUIPanel slot 69, +0x228);
// SetWidth is IUIPanelStyle slot 64 (+0x200), SetHeight slot 67 (+0x218, tail jump).
#include "source2/panorama/panel2d.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/iuipanelstyle.h"

void panorama::CPanel2D::SetSize(CUILength width, CUILength height) {
    m_pPanel->AccessIUIStyleDirty()->SetWidth(width);
    m_pPanel->AccessIUIStyleDirty()->SetHeight(height);
}
