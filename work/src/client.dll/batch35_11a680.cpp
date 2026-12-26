// src: client.dll batch 35 (gem-w4 r21) - 0x11a680 (433 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/panorama/button.h"

extern CUIEventType g_EventType_104ce64; // src: client.dll:0x104ce64

namespace panorama {

class CLabel : public CPanel2D {
public:
    CLabel(CPanel2D* pParent, const char* pchID); // src: client.dll:0xb09470
    uint8_t m_OpaqueLabel[0xe8]; // RULE-EXCEPTION: filler-member, opaque CLabel state (sizeof 0x108)

    virtual void SetText(const char* pchText, int eTextType); // slot 79 (+0x278)
};
static_assert(sizeof(CLabel) == 0x108, "CLabel size");

class CContextMenuPanel {
public:
    virtual IUIPanel* UIPanel() const = 0; // slot 0 (+0x00)
};

// src: client.dll:0xafe980 - sets panel "onactivate" event
void SetPanelOnActivateEvent(CButton* pButton, IUIEvent* pEvent);

// src: guess - adds a labeled menu item button that dispatches an event on activate (client.dll:0x11a680)
void AddMenuItem_11a680(CContextMenuPanel* pOwner, CPanel2D* pParent, const char* pchText, IUIEvent* pEvent) {
    CButton* pButton = new CButton(pParent, nullptr);
    SetPanelOnActivateEvent(pButton, new CUIPanelEvent1<IUIEvent*>(
        g_EventType_104ce64, pOwner ? pOwner->UIPanel() : nullptr, pEvent));
    if (pParent->m_pPanel->GetChildCount() == 1) {
        pButton->AddClass("First");
    }
    CLabel* pLabel = new CLabel(pButton, nullptr);
    pLabel->SetText(pchText, 0);
}

} // namespace panorama
