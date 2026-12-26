#pragma once
// src: RTTI (.?AVCTooltip@panorama@@ @ client.dll:0xcd3060, .?AVCUI_Tooltip_Base@@ @ client.dll:0xebb2f0);
//      disasm CTooltip::CTooltip (client:0xb758b0/0xb759a0/0xb75a90), ~CTooltip (client:0xb75b10),
//      CUI_Tooltip_Base ctor/init (client:0x1c4178, 0x9457e0), CUI_Tooltip_Base scalar deleting dtor (client:0x21ef50).
// Canonical Source 2 panorama::CTooltip & CUI_Tooltip_Base header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"

namespace panorama {

// src: RTTI (.?AVCTooltip@panorama@@, sizeof 0x30)
class CTooltip : public CPanel2D {
public:
    CTooltip(CPanel2D* pParent, const char* pchID); // src: client.dll:0xb75a90 (the tooltip managers pass themselves and the tooltip id)
    virtual ~CTooltip();                            // src: client.dll:0xb75b10
    // Own virtual slot 79 (+0x278; CTooltip vtable client.dll:0xcd3060 has 80 slots, base body client.dll:0x20ea10).
    // The tooltip managers call it between SetOwnerPanel and SetVisible(true). guess: name
    virtual void CalculatePosition();

    void SetOwnerPanel(const CPanelHandle& hOwner); // src: client.dll:0xb763c0 (stores the handle at +0x24); guess: name
    void SetVisible(bool bVisible);                 // src: client.dll:0xb763d0; guess: name (declared as the free function Tooltip_Hide by the old hide-handler header)

    bool m_bVisible;            // +0x20 (zeroed via mov word [rbx+0x20], 0 in CTooltip::CTooltip)
    bool m_bLocked;             // +0x21
    CPanelHandle m_hOwnerPanel; // +0x24..+0x2c (set to g_InvalidPanelHandle in CTooltip::CTooltip)
};
static_assert(offsetof(CTooltip, m_bVisible) == 0x20, "CTooltip::m_bVisible offset");
static_assert(offsetof(CTooltip, m_hOwnerPanel) == 0x24, "CTooltip::m_hOwnerPanel offset");
static_assert(sizeof(CTooltip) == 0x30, "panorama::CTooltip size");

} // namespace panorama

// src: RTTI (.?AVCUI_Tooltip_Base@@, sizeof 0x40)
class CUI_Tooltip_Base : public panorama::CTooltip {
public:
    // Inline in every creator (e.g. client.dll:0x946c0b, 0x1c4178): base constructor, invalid target handle, then the
    // out-of-line layout loader.
    CUI_Tooltip_Base(panorama::CPanel2D* pParent, const char* pchID) : panorama::CTooltip(pParent, pchID) { LoadContents(); }
    virtual ~CUI_Tooltip_Base() override {}

    void LoadContents(); // src: client.dll:0x9457e0; guess: name (creates the contents panel at +0x30 and registers the two handlers below)

    // Panel-type handlers the layout loader client.dll:0x9457e0 registers (event symbols 0x104cf70 / 0x104cf74, null
    // delegate object): fire "onshowtooltip" / "onhidetooltip" on the contents when the event's panel is this tooltip.
    // guess: names
    bool OnTooltipShown(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel);  // src: client.dll:0x945920
    bool OnTooltipHidden(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel); // src: client.dll:0x945a10

    panorama::CPanel2D* m_pContents; // +0x30 (set in CUI_Tooltip_Base::Init @ client:0x94582e)
    CPanelHandle m_hTargetPanel;     // +0x38..+0x40 (set to g_InvalidPanelHandle @ client:0x1c4189)
};
static_assert(offsetof(CUI_Tooltip_Base, m_pContents) == 0x30, "CUI_Tooltip_Base::m_pContents offset");
static_assert(offsetof(CUI_Tooltip_Base, m_hTargetPanel) == 0x38, "CUI_Tooltip_Base::m_hTargetPanel offset");
static_assert(sizeof(CUI_Tooltip_Base) == 0x40, "CUI_Tooltip_Base size");
