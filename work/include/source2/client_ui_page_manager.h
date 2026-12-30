#pragma once
// src: RTTI (.?AVCUI_PageManager@@, .?AVCPanel2D@panorama@@ in client.dll:0x93d7a0)
// Canonical Source 2 CUI_PageManager header (reads panorama_panel2d.h, tier1_containers.h, tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "client_ui_page.h"
#include "panorama_panel2d.h"
#include "tier0_memalloc.h"
#include "tier1/utlmap.h"
#include "tier1/utlstring.h"

struct CPageMgrUtlString {
    CPageMgrUtlString() : m_pString(nullptr) {}
    char* m_pString; // +0x00

    CPageMgrUtlString& operator=(const CPageMgrUtlString&); // src: client.dll:0xbf6490
    void Set(const char* value); // src: client.dll:0xbf6550
    void Purge(); // src: client.dll:0xaf4d00
    ~CPageMgrUtlString() {
        if (m_pString) {
            Purge();
        }
    }
};
static_assert(sizeof(CPageMgrUtlString) == 0x08, "CPageMgrUtlString size");

class CPageMgrPanelBase : public panorama::CPanel2D {
public:
    using panorama::CPanel2D::CPanel2D;
    virtual ~CPageMgrPanelBase(); // src: client.dll:0xaf5df0
};
static_assert(sizeof(CPageMgrPanelBase) == 0x20, "CPageMgrPanelBase size");

// History access and 16-byte stride in client.dll:0x17be05..0x17be49.
struct PageHistoryEntry_t {
    panorama::IUIEvent* m_pEvent;
    CPageMgrUtlString m_strPage;
};

struct CPageMgrSub28 {
    CUtlVector<PageHistoryEntry_t> m_vecEntries;
    int m_nCurrent;
    bool m_bRestoring;
    int m_nNavigationLocks; // guess: name (no history step while it is positive, client.dll:0x182cea)
    unsigned int m_nClearRequest; // src: guess - 0x93ec20 ignores stale clear requests.

    CPageMgrSub28()
        : m_nCurrent(-1), m_bRestoring(false), m_nNavigationLocks(0), m_nClearRequest(1) {}

    ~CPageMgrSub28(); // src: client.dll:0x948560
};
static_assert(offsetof(CPageMgrSub28, m_vecEntries) == 0x00, "history storage");
static_assert(offsetof(CPageMgrSub28, m_nClearRequest) == 0x24, "clear request");
static_assert(sizeof(CPageMgrSub28) == 0x28, "CPageMgrSub28 size");

// What the page manager keeps for each page name. src: client.dll:0x947f40 deletes it through slot 0, so it is no panel (their
// destructor is slot 57). guess: name; only the destructor is known.
class IPageEntry {
public:
    virtual ~IPageEntry() {}
};

// src: the constructor client.dll:0x93d5a0 (0x93d5eb..0x93d62f: less function, memory, root 0xffff, first free and last alloc -1)
// and Purge, client.dll:0x94a030 (24-byte nodes: links, CUtlString key +0x08, element +0x10).
typedef CUtlMap<CUtlString, IPageEntry*, unsigned short> PageMap_t;
static_assert(sizeof(PageMap_t) == 0x28, "PageMap_t size");
extern template void PageMap_t::CTree::Purge(); // src: client.dll:0x94a030

// src: client.dll:0x947f40; public SDK CUtlMap::PurgeAndDeleteElements (a member there; tier1/utlmap.h does not have it)
void PurgeAndDeleteElements(PageMap_t& mapPages);

class CUI_PageManager : public CPageMgrPanelBase {
public:
    CUI_PageManager(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x93d5a0

    bool OnWindowVisibilityChanged(panorama::IUIWindow* pWindow); // src: guess - client.dll:0x93e9c0
    bool OnClearHiddenPagesReadyForDisplay(unsigned int request); // src: guess - client.dll:0x93ec20

    // Inline in client.dll:0x182c60; guess: names (the active page may keep a history of its own: slots 88 to 91).
    bool CanGoForward() const {
        if (m_pActivePage && m_pActivePage->BHasOwnHistory())
            return m_pActivePage->BCanGoForward();
        return m_Sub28.m_nCurrent < m_Sub28.m_vecEntries.Count() - 1;
    }
    void GoForward() {
        if (m_pActivePage && m_pActivePage->BBlocksNavigation())
            return;
        if (m_pActivePage && m_pActivePage->BHasOwnHistory()) {
            m_pActivePage->GoForward();
            return;
        }
        if (m_Sub28.m_nNavigationLocks > 0)
            return;
        GoToHistoryEntry(m_Sub28.m_nCurrent + 1);
    }
    void GoToHistoryEntry(int nIndex);

    CUI_Page* m_pActivePage;   // +0x20
    CPageMgrSub28 m_Sub28;     // +0x28..+0x50
    PageMap_t m_mapPagesA;     // guess: names of both maps; +0x50..+0x78
    PageMap_t m_mapPagesB;     // +0x78..+0xa0
    CPageMgrUtlString m_strA;  // +0xa0
    CPageMgrUtlString m_strB;  // +0xa8

    ~CUI_PageManager() override; // src: client.dll:0x93d7a0
};
static_assert(offsetof(CUI_PageManager, m_Sub28) == 0x28, "CUI_PageManager::m_Sub28");
static_assert(offsetof(CUI_PageManager, m_mapPagesA) == 0x50, "CUI_PageManager::m_mapPagesA");
static_assert(offsetof(CUI_PageManager, m_mapPagesB) == 0x78, "CUI_PageManager::m_mapPagesB");
static_assert(offsetof(CUI_PageManager, m_strA) == 0xa0, "CUI_PageManager::m_strA");
static_assert(offsetof(CUI_PageManager, m_strB) == 0xa8, "CUI_PageManager::m_strB");
static_assert(sizeof(CUI_PageManager) == 0xb0, "CUI_PageManager size");
