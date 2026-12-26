// src: client.dll batch 37 (gem-w4 r23) - 0x0ce770 (538 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include <float.h>
#include <stddef.h>
#include <stdint.h>

#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/panorama/panel2d.h"
#include "source2/client_ui_page.h"

extern CUIEventType g_EventType_10a8738; // src: client.dll:0x10a8738
extern CUIEventType g_EventType_10a873c; // src: client.dll:0x10a873c
extern CUIEventType g_EventType_10a8740; // src: client.dll:0x10a8740
extern CUIEventType g_EventType_10a8fa0; // src: client.dll:0x10a8fa0
extern CUIEventType g_EventType_10a8f90; // src: client.dll:0x10a8f90

static inline panorama::CPanoramaSymbol EventTypeToSym_0ce770(CUIEventType t) {
    panorama::CPanoramaSymbol s;
    s.m_nId = t.m_nValue;
    return s;
}

// src: RTTI .?AVCDAC_DB_Page_Map_Prop_Editor@@ (client.dll:0xd147d0, client.dll:0x0ce770, 538 B)
class CDAC_DB_Page_Map_Prop_Editor : public CDAC_DB_Page {
public:
    void* m_pPropData; // +0x28

    CDAC_DB_Page_Map_Prop_Editor(const char* pchID, panorama::IUIPanel* pParent);

    bool OnEvent_0ceac0(); // src: client.dll:0x0ceac0
    bool OnEvent_0cf100(); // src: client.dll:0x0cf100
    bool OnEvent_0cf190(); // src: client.dll:0x0cf190
    bool OnEvent_0cf3d0(); // src: client.dll:0x0cf3d0
    bool OnEvent_0cea20(); // src: client.dll:0x0cea20
};
static_assert(sizeof(CDAC_DB_Page_Map_Prop_Editor) == 0x30, "CDAC_DB_Page_Map_Prop_Editor size");

CDAC_DB_Page_Map_Prop_Editor::CDAC_DB_Page_Map_Prop_Editor(const char* pchID, panorama::IUIPanel* pParent)
    : CDAC_DB_Page(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchID),
      m_pPropData(nullptr) {
    m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_map_prop_editor.xml", false, false);
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(EventTypeToSym_0ce770(g_EventType_10a8738), panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Map_Prop_Editor::OnEvent_0ceac0));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(EventTypeToSym_0ce770(g_EventType_10a873c), panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Map_Prop_Editor::OnEvent_0cf100));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(EventTypeToSym_0ce770(g_EventType_10a8740), panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Map_Prop_Editor::OnEvent_0cf190));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(EventTypeToSym_0ce770(g_EventType_10a8fa0), panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Map_Prop_Editor::OnEvent_0cf3d0));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(EventTypeToSym_0ce770(g_EventType_10a8f90), panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Map_Prop_Editor::OnEvent_0cea20));
    }
}

CDAC_DB_Page_Map_Prop_Editor* CreateDACDBPageMapPropEditor_0ce770(const char* pchID, panorama::IUIPanel* pParent) {
    return new CDAC_DB_Page_Map_Prop_Editor(pchID, pParent);
}
