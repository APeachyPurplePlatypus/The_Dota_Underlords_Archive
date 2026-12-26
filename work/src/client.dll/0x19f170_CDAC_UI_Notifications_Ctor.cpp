// src: RTTI (.?AVCDAC_UI_Notifications@@) + str "file://{resources}/layout/dac_ui_notifications.xml"
// client.dll:0x19f170 (756 B) - CDAC_UI_Notifications::CDAC_UI_Notifications
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "source2/tier1/utlmap.h"

struct IUIPanelLayoutFindView {
    panorama::IUIPanel* FindChildInLayoutFile(const char* pszID) {
        using Fn = panorama::IUIPanel* (*)(IUIPanelLayoutFindView*, const char*);
        return (*reinterpret_cast<Fn**>(this))[48](this, pszID); // slot 48 (+0x180)
    }
};

extern panorama::CPanoramaSymbol g_Event_Notif_10a8c78; // src: client.dll:0x10a8c78
extern panorama::CPanoramaSymbol g_Event_Notif_10a8c80; // src: client.dll:0x10a8c80
extern panorama::CPanoramaSymbol g_Event_Notif_10a8c84; // src: client.dll:0x10a8c84
extern panorama::CPanoramaSymbol g_Event_Notif_10a8c88; // src: client.dll:0x10a8c88
extern panorama::CPanoramaSymbol g_Event_Notif_10a8c8c; // src: client.dll:0x10a8c8c
extern panorama::CPanoramaSymbol g_Event_Notif_10a8c98; // src: client.dll:0x10a8c98
extern panorama::CPanoramaSymbol g_Event_Notif_10a8c90; // src: client.dll:0x10a8c90
extern panorama::CPanoramaSymbol g_Event_Notif_10a8ca4; // src: client.dll:0x10a8ca4
extern panorama::CPanoramaSymbol g_Event_Notif_10a8fd4; // src: client.dll:0x10a8fd4
extern panorama::CPanoramaSymbol g_Event_Notif_10a8f28; // src: client.dll:0x10a8f28

extern bool NotificationLessFunc(const uint64_t& a, const uint64_t& b); // src: client.dll:0x086d10

class CDAC_UI_Notifications : public panorama::CPanel2D {
public:
    CDAC_UI_Notifications(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_Notifications() override;

    bool OnEvent10a8c78(); // src: client.dll:0x19f940
    bool OnEvent10a8c80(); // src: client.dll:0x19fb30
    bool OnEvent10a8c84(); // src: client.dll:0x1a0310
    bool OnEvent10a8c88(); // src: client.dll:0x1a0000
    bool OnEvent10a8c8c(); // src: client.dll:0x19fee0
    bool OnEvent10a8c98(); // src: client.dll:0x19fe40
    bool OnEvent10a8c90(); // src: client.dll:0x1a0160
    bool OnEvent10a8ca4(); // src: client.dll:0x1a0e70
    bool OnEvent10a8fd4(); // src: client.dll:0x1a09e0
    bool OnEvent10a8f28(); // src: client.dll:0x1a1700

    panorama::CPanel2D* m_pNotificationsContainer; // +0x20 child "NotificationsContainer"
    CUtlMap<uint64_t, void*, unsigned short> m_mapNotifications; // +0x28..+0x50
};
static_assert(offsetof(CDAC_UI_Notifications, m_pNotificationsContainer) == 0x20, "m_pNotificationsContainer");
static_assert(offsetof(CDAC_UI_Notifications, m_mapNotifications) == 0x28, "m_mapNotifications");
static_assert(sizeof(CDAC_UI_Notifications) == 0x50, "CDAC_UI_Notifications size");

CDAC_UI_Notifications::CDAC_UI_Notifications(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_mapNotifications(0, 0, &NotificationLessFunc)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_notifications.xml", false, false);
    RegisterForUnhandledEvent(g_Event_Notif_10a8c78, this, &CDAC_UI_Notifications::OnEvent10a8c78);
    RegisterForUnhandledEvent(g_Event_Notif_10a8c80, this, &CDAC_UI_Notifications::OnEvent10a8c80);
    RegisterForUnhandledEvent(g_Event_Notif_10a8c84, this, &CDAC_UI_Notifications::OnEvent10a8c84);
    RegisterForUnhandledEvent(g_Event_Notif_10a8c88, this, &CDAC_UI_Notifications::OnEvent10a8c88);
    RegisterForUnhandledEvent(g_Event_Notif_10a8c8c, this, &CDAC_UI_Notifications::OnEvent10a8c8c);
    RegisterForUnhandledEvent(g_Event_Notif_10a8c98, this, &CDAC_UI_Notifications::OnEvent10a8c98);
    RegisterForUnhandledEvent(g_Event_Notif_10a8c90, this, &CDAC_UI_Notifications::OnEvent10a8c90);
    RegisterForUnhandledEvent(g_Event_Notif_10a8ca4, this, &CDAC_UI_Notifications::OnEvent10a8ca4);
    RegisterEventHandler(g_Event_Notif_10a8fd4, this, this, &CDAC_UI_Notifications::OnEvent10a8fd4);
    RegisterForUnhandledEvent(g_Event_Notif_10a8f28, this, &CDAC_UI_Notifications::OnEvent10a8f28);
    panorama::IUIPanel* pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("NotificationsContainer");
    m_pNotificationsContainer = pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
}
