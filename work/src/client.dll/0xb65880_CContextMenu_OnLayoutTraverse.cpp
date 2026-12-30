// src: RTTI (.?AVCContextMenu@panorama@@, vtable client.dll:0xcd0f58),
//      str "ContextMenuBody" @ client.dll:0xcd1488.
// panorama::CContextMenu::OnLayoutTraverse (client.dll:0xb65880, 459 B, 5 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#include <float.h>
#include <stdint.h>

#include "source2/client_ui_context_menu.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

// guess: struct and method names; constructed by client.dll:0xb730d0 and consumed by 0xb72360.
struct ContextUITargetBounds_t {
    float m_flBounds[6];

    ContextUITargetBounds_t(CPanel2D* pTarget, IUIWindow* pWindow); // src: client.dll:0xb730d0
};
static_assert(sizeof(ContextUITargetBounds_t) == 0x18, "ContextUITargetBounds_t size");

// guess: struct name; 4-byte position order + 4 CUILength fields (arrow X/Y, body X/Y).
struct ContextUIPositionParams_t {
    uint8_t m_ePositionOrder[4];
    CUILength m_ArrowPositionX;
    CUILength m_ArrowPositionY;
    CUILength m_BodyPositionX;
    CUILength m_BodyPositionY;

    ContextUIPositionParams_t()
        : m_ArrowPositionX{ FLT_MIN, 0 }
        , m_ArrowPositionY{ FLT_MIN, 0 }
        , m_BodyPositionX{ FLT_MIN, 0 }
        , m_BodyPositionY{ FLT_MIN, 0 } {}
};
static_assert(sizeof(ContextUIPositionParams_t) == 0x24, "ContextUIPositionParams_t size");

// src: client.dll:0xb72360; guess: name (positions a context menu/tooltip/dropdown body panel)
void PositionContextUIPanel(CPanel2D* pBody, const ContextUITargetBounds_t& bounds, const ContextUIPositionParams_t& params);

// guess: lightweight value wrapper around IUIPanelStyle* (Valve Panorama CPanelStyle / AccessStyle pattern).
class CPanelStyle {
public:
    explicit CPanelStyle(IUIPanelStyle* pStyle) : m_pStyle(pStyle) {}

    bool GetContextMenuPosition(uint8_t* pOrder) { return m_pStyle->GetContextMenuPosition(pOrder); }
    bool GetContextMenuArrowPosition(CUILength* pX, CUILength* pY) { return m_pStyle->GetContextMenuArrowPosition(pX, pY); }
    bool GetContextMenuBodyPosition(CUILength* pX, CUILength* pY) { return m_pStyle->GetContextMenuBodyPosition(pX, pY); }

    IUIPanelStyle* m_pStyle;
};

// client.dll:0xb65880 (459 B, 5 chunks)
void CContextMenu::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);
    if (!m_bNeedsReposition)
        return;

    IUIPanel* pBodyPanel = m_pPanel->FindChildInLayoutFile("ContextMenuBody");
    CPanel2D* pBody = pBodyPanel ? static_cast<CPanel2D*>(pBodyPanel->ClientPtr()) : nullptr;
    if (!pBody)
        pBody = this;

    CPanel2D* pPositionTarget = nullptr;
    if (m_pContentPanel.GetUIPanel()) {
        pPositionTarget = static_cast<CPanel2D*>(m_pContentPanel.GetUIPanel()->ClientPtr());
    }

    ContextUITargetBounds_t targetBounds(pPositionTarget, m_pPanel->GetParentWindow());
    ContextUIPositionParams_t positionParams;

    IUIPanel* pStylePanel = pPositionTarget ? pPositionTarget->m_pPanel : m_pPanel;
    CPanelStyle style(pStylePanel->AccessIUIStyle());
    style.GetContextMenuPosition(positionParams.m_ePositionOrder);
    style.GetContextMenuArrowPosition(&positionParams.m_ArrowPositionX, &positionParams.m_ArrowPositionY);
    style.GetContextMenuBodyPosition(&positionParams.m_BodyPositionX, &positionParams.m_BodyPositionY);

    PositionContextUIPanel(pBody, targetBounds, positionParams);
    m_bNeedsReposition = false;
}

} // namespace panorama
