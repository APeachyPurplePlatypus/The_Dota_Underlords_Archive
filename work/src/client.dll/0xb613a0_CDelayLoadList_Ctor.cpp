// src: RTTI (.?AVCDelayLoadList@panorama@@ in client.dll, vtable 0xcd08a0)
//      layout verified against 0xb615f0_CDelayLoadList_Dtor.cpp (sizeof 0xa8, m_fnUpdate at +0x50, m_pOwned at +0x98).
// Reconstructed panorama::CDelayLoadList::CDelayLoadList (client.dll:0xb613a0, 580 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <functional>

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/panorama/delay_load_list.h"

namespace panorama {

extern CPanoramaSymbol g_symDelayLoadList;     // src: client.dll:0x104ce24
extern CPanoramaSymbol g_symDelayLoadListEvtA; // src: client.dll:0x104c1e8
extern CPanoramaSymbol g_symDelayLoadListEvtB; // src: client.dll:0x104c1ec
extern CPanoramaSymbol g_symDelayLoadListEvtC; // src: client.dll:0x104ce28
extern CPanoramaSymbol g_symDelayLoadListEvtD; // src: client.dll:0x104ce20

// client.dll:0xb613a0 (580 B)
CDelayLoadList::CDelayLoadList(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID),
      m_nField28(0),
      m_bField48(true),
      m_fnUpdate() {
    m_nField3C = 0;
    m_LastRange = {};
    m_pOwned = nullptr;
    m_nRequestID = 0;
    m_pPanel->Unk_66(true);
    m_pContent = new CPanel2D(this, nullptr, 1);
    m_pContent->m_pPanel->SetVisible(false);
    m_pPanel->RegisterForReadyEvents(true);
    if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symDelayLoadList)) {
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symDelayLoadListEvtA, g_symDelayLoadList,
                UtlMakeDelegate(&CDelayLoadList::OnEventA), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symDelayLoadListEvtB, g_symDelayLoadList,
                UtlMakeDelegate(&CDelayLoadList::OnEventB), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symDelayLoadListEvtC, g_symDelayLoadList,
                UtlMakeDelegate(&CDelayLoadList::OnEventC), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symDelayLoadListEvtD, g_symDelayLoadList,
                UtlMakeDelegate(&CDelayLoadList::OnEventD), false);
        }
    }
    m_pPanel->SetAttribute("AllowOversized", 1);
}

} // namespace panorama
