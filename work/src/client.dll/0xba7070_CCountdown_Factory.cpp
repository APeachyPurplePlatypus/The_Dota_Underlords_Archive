// src: RTTI (.?AVCCountdown@panorama@@, vtable client.dll:0xcda1b0);
//      str "Countdown" (panel factory registrar client.dll:0x071ec0 -> 0xba7070),
//      str "countdown_time" (client.dll:0xcda430),
//      str "ReadyForDisplay" (event 0x104c1e8), str "UpdateCountdownInternal" (event 0x104d2b4).
// guess: free-function name CreatePanel_CCountdown, handler names EventReadyForDisplay /
//        EventUpdateCountdownInternal, member name m_nUpdateCounter.
// Canonical panorama recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlstring.h"

namespace panorama {

extern CPanoramaSymbol g_symPanelType_CCountdown;        // src: client.dll:0x104d2b0 (str "Countdown")
extern CPanoramaSymbol g_Event_ReadyForDisplay;          // src: client.dll:0x104c1e8 (str "ReadyForDisplay")
extern CPanoramaSymbol g_Event_UpdateCountdownInternal;  // src: client.dll:0x104d2b4 (str "UpdateCountdownInternal")

// src: RTTI (.?AVCCountdown@panorama@@, sizeof 0x48, vtable client.dll:0xcda1b0)
class CCountdown : public CPanel2D {
public:
    CCountdown(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID),
          m_nStartTime(0),
          m_nEndTime(0),
          m_flUpdateInterval(1.0f),
          m_strTimeDialogVar("countdown_time"),
          m_nUpdateCounter(0) {
        m_pPanel->RegisterForReadyEvents(true);
        if (!g_pUIEngine->HaveEventHandlersRegisteredForType(g_symPanelType_CCountdown)) {
            if (g_pUIEngine)
                g_pUIEngine->RegisterPanelTypeEventHandler(
                    g_Event_ReadyForDisplay, g_symPanelType_CCountdown,
                    UtlMakeDelegate(static_cast<CCountdown*>(nullptr), &CCountdown::EventReadyForDisplay), false);
            if (g_pUIEngine)
                g_pUIEngine->RegisterPanelTypeEventHandler(
                    g_Event_UpdateCountdownInternal, g_symPanelType_CCountdown,
                    UtlMakeDelegate(static_cast<CCountdown*>(nullptr), &CCountdown::EventUpdateCountdownInternal), false);
        }
    }
    virtual ~CCountdown();

    bool EventReadyForDisplay();                    // src: client.dll:0xba7200
    bool EventUpdateCountdownInternal(int nCookie); // src: client.dll:0xba7210

    int64_t m_nStartTime;           // +0x20
    uint64_t m_nEndTime;            // +0x28
    float m_flUpdateInterval;       // +0x30
    CUtlString m_strTimeDialogVar;  // +0x38
    int32_t m_nUpdateCounter;       // +0x40
};
static_assert(offsetof(CCountdown, m_nStartTime) == 0x20, "CCountdown::m_nStartTime");
static_assert(offsetof(CCountdown, m_nEndTime) == 0x28, "CCountdown::m_nEndTime");
static_assert(offsetof(CCountdown, m_flUpdateInterval) == 0x30, "CCountdown::m_flUpdateInterval");
static_assert(offsetof(CCountdown, m_strTimeDialogVar) == 0x38, "CCountdown::m_strTimeDialogVar");
static_assert(offsetof(CCountdown, m_nUpdateCounter) == 0x40, "CCountdown::m_nUpdateCounter");
static_assert(sizeof(CCountdown) == 0x48, "CCountdown size");

// src: guess - panel factory registered for "Countdown" (client.dll:0xba7070, 395 B)
CPanel2D* CreatePanel_CCountdown(const char* pchPanelID, IUIPanel* pParent) {
    return new CCountdown(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

} // namespace panorama
