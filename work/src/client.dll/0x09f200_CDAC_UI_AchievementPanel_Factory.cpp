// src: RTTI .?AVCDAC_UI_AchievementPanel@@ (vtable client.dll:0xd0d848; base panorama::CPanel2D),
//      RTTI .?AVEventClaimID_t@@;
//      str "file://{resources}/layout/dac_ui_achievement_panel.xml" (0xd11520),
//          "DACClaimAchievement" (event global client.dll:0x10a85d0),
//          "claimID" / "description" (BSetProperty client.dll:0x09ff30).
//      Panel factory (client.dll:0x09f200, 260 B) with inlined constructor.
// src: guess - free-function name CreatePanel_CDAC_UI_AchievementPanel, EventAchievementCacheState_t
//      struct/member names, handler name OnClaimAchievement.
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/panorama/iuiengine.h"
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/client_panorama_uievent_factories_ext.h"
#include "../../include/source2/dac_event_ids.h"

using namespace panorama;

extern CPanoramaSymbol g_Event_DACClaimAchievement; // src: client.dll:0x10a85d0 (CUIEvent0 "DACClaimAchievement")

// src: guess - 24-byte event data cache state (account id + EventID_t matching EventDataCacheKey_t,
//      cached entry pointer, sequence value, and validity flag; zero-initialized by default constructor).
struct EventAchievementCacheState_t {
    EventAchievementCacheState_t()
        : m_unAccountID(0)
        , m_unEventID()
        , m_pEventData(nullptr)
        , m_nStateValue(0)
        , m_bValid(false) {}

    uint32_t m_unAccountID; // +0x00
    EventID_t m_unEventID;  // +0x04
    void* m_pEventData;     // +0x08
    uint32_t m_nStateValue; // +0x10
    bool m_bValid;          // +0x14
};
static_assert(sizeof(EventAchievementCacheState_t) == 0x18, "EventAchievementCacheState_t size");

// src: RTTI .?AVCDAC_UI_AchievementPanel@@ (vtable client.dll:0xd0d848, sizeof 0x48)
class CDAC_UI_AchievementPanel : public CPanel2D {
public:
    CDAC_UI_AchievementPanel(CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_AchievementPanel() override {}

    bool OnClaimAchievement(); // src: client.dll:0x0a0050

    EventAchievementCacheState_t m_CacheState; // +0x20..+0x38
    EventClaimID_t m_nClaimID;                 // +0x38 property "claimID" (0x09ff30)
    CUtlString m_sDescription;                 // +0x40 property "description" (0x09ff30)
};
static_assert(offsetof(CDAC_UI_AchievementPanel, m_nClaimID) == 0x38, "CDAC_UI_AchievementPanel::m_nClaimID");
static_assert(offsetof(CDAC_UI_AchievementPanel, m_sDescription) == 0x40, "CDAC_UI_AchievementPanel::m_sDescription");
static_assert(sizeof(CDAC_UI_AchievementPanel) == 0x48, "CDAC_UI_AchievementPanel size");

inline CDAC_UI_AchievementPanel::CDAC_UI_AchievementPanel(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID)
    , m_sDescription("")
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_achievement_panel.xml", false, false);
    if (g_pUIEngine) {
        g_pUIEngine->RegisterEventHandler(
            g_Event_DACClaimAchievement,
            static_cast<IUIPanelClient*>(this),
            UtlMakeDelegate(this, &CDAC_UI_AchievementPanel::OnClaimAchievement));
    }
}

// client.dll:0x09f200
CPanel2D* CreatePanel_CDAC_UI_AchievementPanel(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_AchievementPanel(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
