// src: RTTI .?AVC_PointHintUi@@ (vtable client.dll:0xd032c0), schema C_PointHintUi (sizeof 2496) and CPointOffScreenIndicatorUi;
//      str "ControllerHint", "ItemHint", "LargeItemHint", "file://{resources}/layout/world_hint.xml". Method names: guess, by role.
#include <string.h>

#include "source2/client_point_hint_ui.h"

static constexpr float CLIENT_THINK_NEVER = -1293.0f; // client.dll:0xecf140

// As in client.dll:0x7f480
static inline void ScheduleClientThink(C_BaseEntity* pEnt, float flNextThink, void (*pfnThink)() = &ClientUIHud_ClientThinkThunk) {
    if (pfnThink) {
        g_ClientUIHudThinkList.SetNextClientThink(pEnt->GetEntityHandle(), 0, pfnThink, flNextThink);
    }
}

// client.dll:0x848d0 (232 B)
void C_PointHintUi::DisableClientThink() {
    m_hPanel.SetClient(m_hPanel.Get());
    ScheduleClientThink(this, CLIENT_THINK_NEVER);
}

// client.dll:0x84d50 (128 B)
void C_PointHintUi::EnableClientThink() {
    ScheduleClientThink(this, ReadClientCurTime());
}

// client.dll:0x84fa0 (602 B)
void C_PointHintUi::OnOffScreenIndicatorCreated(CPointOffScreenIndicatorUi* pIndicator) {
    m_pOffScreenIndicator = pIndicator;
    pIndicator->m_pTargetPanel = this;
    pIndicator->SetDefaultText();
    if (GetDialogLayoutFile() && strcmp(GetDialogLayoutFile(), "file://{resources}/layout/world_hint.xml") != 0) {
        return;
    }
    switch (m_attachType) {
        case 1:
        case 2:
            pIndicator->m_hPanel.Get()->m_pPanel->AddClass("ControllerHint");
            break;
        case 3:
            pIndicator->m_hPanel.Get()->m_pPanel->AddClass("ItemHint");
            break;
        case 5:
            pIndicator->m_hPanel.Get()->m_pPanel->AddClass("LargeItemHint");
            // the shipped code runs on into the next case (client.dll:0x850a1)
        case 4:
            pIndicator->m_hPanel.Get()->m_pPanel->AddClass("LargeItemHint");
            break;
    }
}
