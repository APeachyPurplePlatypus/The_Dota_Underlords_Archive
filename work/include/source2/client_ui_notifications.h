#pragma once
// src: RTTI (.?AVCDAC_UI_Notifications@@ in client.dll:0x1985a0)
// Canonical Source 2 CDAC_UI_Notifications header (reads gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"

struct CNotificationVector {
    int32_t m_Size;                      // +0x00
    uint32_t m_nAlign04;                 // +0x04
    CUtlMemoryMemAlloc<void*> m_Memory;  // +0x08..+0x18

    void DestroyElements(); // src: client.dll:0x1b6f40
    ~CNotificationVector() {
        DestroyElements();
    }
};
static_assert(sizeof(CNotificationVector) == 0x18, "CNotificationVector size");

class CDAC_UI_NotificationsBase {
public:
    virtual ~CDAC_UI_NotificationsBase(); // src: client.dll:0xaf5df0

    uint8_t m_Opaque08[0x20]; // +0x08..+0x28 // RULE-EXCEPTION: filler-member, opaque Panorama CPanel2D + notifications prefix before m_vecNotifications (+0x28)
};
static_assert(sizeof(CDAC_UI_NotificationsBase) == 0x28, "CDAC_UI_NotificationsBase size");

class CDAC_UI_Notifications : public CDAC_UI_NotificationsBase {
public:
    virtual ~CDAC_UI_Notifications() override; // src: client.dll:0x1985a0

    CNotificationVector m_vecNotifications; // +0x28..+0x40
    uint8_t m_Opaque40[0x10];               // +0x40..+0x50 // RULE-EXCEPTION: filler-member, opaque CDAC_UI_Notifications tail fields
};
static_assert(offsetof(CDAC_UI_Notifications, m_vecNotifications) == 0x28, "CDAC_UI_Notifications::m_vecNotifications");
static_assert(sizeof(CDAC_UI_Notifications) == 0x50, "CDAC_UI_Notifications size");
