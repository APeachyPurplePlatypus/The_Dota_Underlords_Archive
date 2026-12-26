// src: guess - panorama panel resetting owned child panel and clearing state (client.dll:0xb605e0, 136 B);
//      uses canonical source2/panorama/panelptr.h, iuipanel.h, panel2d.h.
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/panorama/panelptr.h"

namespace panorama {

class COwnedChildPanel : public CPanel2D {
public:
    void ClearContent();  // src: guess - client.dll:0xb605e0
    void SetState(int32_t nArg1, int32_t nArg2);  // src: guess - client.dll:0xb60a20

    CPanelPtr<COwnedChildPanel> m_hChild;  // +0x20
    void* m_pUserData;                     // +0x28
};
static_assert(offsetof(COwnedChildPanel, m_hChild) == 0x20, "m_hChild");
static_assert(offsetof(COwnedChildPanel, m_pUserData) == 0x28, "m_pUserData");

// client.dll:0xb605e0 (136 B)
void COwnedChildPanel::ClearContent() {
    COwnedChildPanel* pChild = m_hChild.Get();
    pChild->m_pPanel->RemoveAndDeleteChildren();
    pChild->m_pUserData = nullptr;
    SetState(0, 0);
}

} // namespace panorama
