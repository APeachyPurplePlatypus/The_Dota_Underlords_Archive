// src: RTTI (.?AVCDAC_UI_NotificationContainer@@) + str "file://{resources}/layout/dac_ui_notification_container.xml"
// client.dll:0x1992e0 (1087 B) - CDAC_UI_NotificationContainer::CDAC_UI_NotificationContainer
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "source2/panorama_event.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"

struct IUIPanelLayoutFindView {
    panorama::IUIPanel* FindChildInLayoutFile(const char* pszID) {
        using Fn = panorama::IUIPanel* (*)(IUIPanelLayoutFindView*, const char*);
        return (*reinterpret_cast<Fn**>(this))[48](this, pszID); // slot 48 (+0x180)
    }
};

extern panorama::CPanoramaSymbol g_Event_NotifC_10a8fbc; // src: client.dll:0x10a8fbc
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8c80; // src: client.dll:0x10a8c80
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8c9c; // src: client.dll:0x10a8c9c
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8bd0; // src: client.dll:0x10a8bd0
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8c78; // src: client.dll:0x10a8c78
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8c88; // src: client.dll:0x10a8c88
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8c8c; // src: client.dll:0x10a8c8c
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8c98; // src: client.dll:0x10a8c98
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8c90; // src: client.dll:0x10a8c90
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8c94; // src: client.dll:0x10a8c94
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8ca4; // src: client.dll:0x10a8ca4
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8fd0; // src: client.dll:0x10a8fd0
extern panorama::CPanoramaSymbol g_Event_NotifC_10a8fc0; // src: client.dll:0x10a8fc0

extern bool NotificationContainerLessFunc(const int32_t& a, const int32_t& b); // src: client.dll:0x086d10
extern panorama::IUIEvent* CreateNotificationContainerCheckEvent(panorama::IUIPanelClient* pPanel); // src: client.dll:0x198a20

struct NotificationQueue {
    CUtlVector<panorama::CPanel2D*> m_vec;
    bool m_bDirty;
    NotificationQueue() : m_bDirty(false) {}
};

class CDAC_UI_NotificationContainer : public panorama::CPanel2D {
public:
    CDAC_UI_NotificationContainer(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_NotificationContainer() override;

    bool OnEvent10a8fbc(); // src: client.dll:0x19a090
    bool OnEvent10a8c80(); // src: client.dll:0x19bc00
    bool OnEvent10a8c9c(); // src: client.dll:0x1999b0
    bool OnEvent10a8bd0(); // src: client.dll:0x199bd0
    bool OnEvent10a8c78(); // src: client.dll:0x19b770
    bool OnEvent10a8c88(); // src: client.dll:0x19c410
    bool OnEvent10a8c8c(); // src: client.dll:0x19c210
    bool OnEvent10a8c98(); // src: client.dll:0x19c0d0
    bool OnEvent10a8c90(); // src: client.dll:0x19c5c0
    bool OnEvent10a8c94(); // src: client.dll:0x19c860
    bool OnEvent10a8ca4(); // src: client.dll:0x19e520
    bool OnEvent10a8fd0(); // src: client.dll:0x19cb30
    bool OnEvent10a8fc0(); // src: client.dll:0x19e0c0

    int32_t m_nPlayerSlot;                                // +0x20
    bool m_bField24;                                      // +0x24
    NotificationQueue m_Notifications;                    // +0x28..+0x48
    panorama::CPanel2D* m_pEventNotificationContainer;    // +0x48 child "EventNotificationContainer"
    CUtlVector<panorama::CPanel2D*> m_vecPending;         // +0x50..+0x68
    CUtlVector<panorama::CPanel2D*> m_vecEvents;          // +0x68..+0x80
    CUtlMap<int32_t, int32_t, unsigned short> m_mapPlayers; // +0x80..+0xa8
    bool m_bFieldA8;                                      // +0xa8
    int32_t m_nFieldAC;                                   // +0xac
};
static_assert(offsetof(CDAC_UI_NotificationContainer, m_nFieldAC) == 0xac, "m_nFieldAC");
static_assert(sizeof(CDAC_UI_NotificationContainer) == 0xb0, "CDAC_UI_NotificationContainer size");

CDAC_UI_NotificationContainer::CDAC_UI_NotificationContainer(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_nPlayerSlot(-1)
    , m_bField24(true)
    , m_pEventNotificationContainer(nullptr)
    , m_mapPlayers(0, 0, &NotificationContainerLessFunc)
    , m_bFieldA8(false)
    , m_nFieldAC(-1)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_notification_container.xml", false, false);
    RegisterEventHandler(g_Event_NotifC_10a8fbc, this, this, &CDAC_UI_NotificationContainer::OnEvent10a8fbc);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8c80, this, &CDAC_UI_NotificationContainer::OnEvent10a8c80);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8c9c, this, &CDAC_UI_NotificationContainer::OnEvent10a8c9c);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8bd0, this, &CDAC_UI_NotificationContainer::OnEvent10a8bd0);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8c78, this, &CDAC_UI_NotificationContainer::OnEvent10a8c78);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8c88, this, &CDAC_UI_NotificationContainer::OnEvent10a8c88);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8c8c, this, &CDAC_UI_NotificationContainer::OnEvent10a8c8c);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8c98, this, &CDAC_UI_NotificationContainer::OnEvent10a8c98);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8c90, this, &CDAC_UI_NotificationContainer::OnEvent10a8c90);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8c94, this, &CDAC_UI_NotificationContainer::OnEvent10a8c94);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8ca4, this, &CDAC_UI_NotificationContainer::OnEvent10a8ca4);
    RegisterForUnhandledEvent(g_Event_NotifC_10a8fd0, this, &CDAC_UI_NotificationContainer::OnEvent10a8fd0);
    RegisterEventHandler(g_Event_NotifC_10a8fc0, this, this, &CDAC_UI_NotificationContainer::OnEvent10a8fc0);
    panorama::IUIPanel* pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("EventNotificationContainer");
    m_pEventNotificationContainer = pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
    panorama::UIEngine()->DispatchEventAsync(0.1f, CreateNotificationContainerCheckEvent(this));
}
