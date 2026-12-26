#pragma once
// src: RTTI (.?AVCDAC_UI_FriendMenu@@ in client.dll:0x143bf0)
// Canonical Source 2 CDAC_UI_FriendMenu header (reads gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "panorama/panel2d.h"

// src: client.dll:0x1435b0 clears seven categories starting at +0x30,
// then looks up each category panel and its "FriendList" child.
struct CFriendMenuBucket {
    panorama::CPanel2D* m_pCategory;
    panorama::CPanel2D* m_pFriendList;
    CUtlVectorMemAlloc<void*> m_vecEntries;
    uint64_t m_Unknown28;
};
static_assert(offsetof(CFriendMenuBucket, m_vecEntries) == 0x10, "friend entry vector");
static_assert(sizeof(CFriendMenuBucket) == 0x30, "CFriendMenuBucket size");

class CDAC_UI_FriendMenu : public panorama::CPanel2D {
public:
    ~CDAC_UI_FriendMenu() override; // src: client.dll:0x143bf0
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) override; // slot 26

    // Handler registered by the constructor client.dll:0x1435b0: toggles class "Collapsed" on the grandparent of the
    // event panel; uses no member (p6's REQUEST).
    bool OnToggleCollapsed(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel); // src: client.dll:0x143dc0

    panorama::CPanel2D* m_pFriendListEmptyMessage; // +0x20
    bool m_bShowLobbies;
    bool m_bShowBroadcastingParties;
    bool m_bShowBroadcastingPartiesAsRegularParties;
    CFriendMenuBucket m_aCategories[7];
    uint64_t m_Unknown180;
    uint64_t m_Unknown188;
};
static_assert(offsetof(CDAC_UI_FriendMenu, m_bShowLobbies) == 0x28, "friend display flags");
static_assert(offsetof(CDAC_UI_FriendMenu, m_aCategories) == 0x30, "CDAC_UI_FriendMenu::m_aCategories");
static_assert(sizeof(CDAC_UI_FriendMenu) == 0x190, "CDAC_UI_FriendMenu size");
