// src: client.dll batch 36 (gem-w4 r22) - 0x09f030 (452 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include <float.h>
#include <stddef.h>
#include <stdint.h>

#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/panorama/panel2d.h"
#include "source2/client_ui_page.h"

extern CUIEventType g_EventType_10a85cc; // src: client.dll:0x10a85cc
extern CUIEventType g_EventType_10a85d4; // src: client.dll:0x10a85d4
extern CUIEventType g_EventType_10a8b08; // src: client.dll:0x10a8b08

static inline panorama::CPanoramaSymbol EventTypeToSym_09f030(CUIEventType t) {
    panorama::CPanoramaSymbol s;
    s.m_nId = t.m_nValue;
    return s;
}

// src: RTTI .?AVCDAC_DB_Page_Achievements@@ (client.dll:0xd0dac8, client.dll:0x09f030, 452 B)
class CDAC_DB_Page_Achievements : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Achievements(const char* pchID, panorama::IUIPanel* pParent);

    bool OnEvent_09f930(); // src: client.dll:0x09f930
    bool OnEvent_09f920(); // src: client.dll:0x09f920
    bool OnEvent_09f8a0(); // src: client.dll:0x09f8a0
};
static_assert(sizeof(CDAC_DB_Page_Achievements) == 0x28, "CDAC_DB_Page_Achievements size");

CDAC_DB_Page_Achievements::CDAC_DB_Page_Achievements(const char* pchID, panorama::IUIPanel* pParent)
    : CDAC_DB_Page(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchID) {
    m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_achievements.xml", false, false);
    if (g_pUIEngine) {
        g_pUIEngine->RegisterEventHandler(EventTypeToSym_09f030(g_EventType_10a85cc), this, panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Achievements::OnEvent_09f930));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(EventTypeToSym_09f030(g_EventType_10a85d4), panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Achievements::OnEvent_09f920));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(EventTypeToSym_09f030(g_EventType_10a8b08), panorama::UtlMakeDelegate(this, &CDAC_DB_Page_Achievements::OnEvent_09f8a0));
    }
}

CDAC_DB_Page_Achievements* CreateDACDBPageAchievements_09f030(const char* pchID, panorama::IUIPanel* pParent) {
    return new CDAC_DB_Page_Achievements(pchID, pParent);
}
