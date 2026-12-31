#pragma once
// The Heropedia sub-pages (client.dll): CDAC_DB_Page subclasses created from the heropedia layouts.
// src: RTTI .?AVCDAC_DB_Page_Heropedia_Heroes@@ (vtable 0xd0c8c0), ..._HowToPlay@@ (0xd0bff0), ..._Season@@ (0xd15940),
//      ..._Items@@ (0xd0bd00), ..._Synergies@@ (0xd15650), ..._Creeps@@ (0xd0cbb0); constructors inlined in the page
//      factories client.dll:0x0b6cd0 (heroes), 0x0b7f10 (how to play), 0x0c65e0 (season), 0x0b8240 (items).
// p4 2026-11-28: members now follow the constructors (the heroes page had pointer-typed stand-ins for the mode
// value and the two child pages); the other sub-pages are new here.
#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "client_dac_postgame.h"
#include "client_ui_page.h"
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlvector.h"

// guess: class name (RTTI has CDAC_DB_Page_Heropedia_Heroes_ByName / _ByTier; the "NamePageContainer" child gets the
// two calls below from the popup handler client.dll:0x1bf430).
class CDAC_DB_Page_Heropedia_Heroes_ByName;

// The hero id lists of the heropedia, built once. src: client.dll:0x0b5af0 (0xa0 bytes, constructor inlined), filled by
// client.dll:0x0b5d50. guess: class and member names
struct HeropediaHeroLists_t {
    ~HeropediaHeroLists_t(); // src: client.dll:0x0b5bf0
    CUtlHashMapLarge<int, CUtlVector<int>*> m_mapHeroesByKeyword; // +0x00 keyed by the ids at DACUnitDef +0x8c
    CUtlVector<int> m_vecSynergies;                               // +0x58 the synergy ids the synergies page lists (client.dll:0xc696b)
    CUtlVector<int> m_vecHeroes;                                  // +0x70 the unit ids the by-name page lists
    CUtlVector<int> m_vecUnk88;                                   // +0x88 not read yet
};
static_assert(offsetof(HeropediaHeroLists_t, m_vecHeroes) == 0x70, "HeropediaHeroLists_t::m_vecHeroes");
static_assert(sizeof(HeropediaHeroLists_t) == 0xa0, "HeropediaHeroLists_t size");

// p9: event symbols the heroes-page constructor client.dll:0x0b6cd0 registers for (registration order).
extern panorama::CPanoramaSymbol g_Event_DACHeropediaShowHeroesByTierPage; // src: client.dll:0x10a868c
extern panorama::CPanoramaSymbol g_Event_DACHeropediaShowHeroesByNamePage; // src: client.dll:0x10a8690
extern panorama::CPanoramaSymbol g_Event_DACShowHeroPopup; // src: client.dll:0x10a91c4

class CDAC_DB_Page_Heropedia_Heroes : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Heropedia_Heroes(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0b6cd0 (out of line; factory 0x0b6c40, 0x58 bytes)
    virtual ~CDAC_DB_Page_Heropedia_Heroes() override; // src: client.dll:0x0b6ea0

    // p9: handlers registered by the constructor (guess: names from the events; arguments not declared).
    bool OnHeropediaShowHeroesByTierPage(); // src: client.dll:0xb7170
    bool OnHeropediaShowHeroesByNamePage(); // src: client.dll:0xb71d0
    bool OnShowHeroPopup(); // src: client.dll:0xb7230 (event DACShowHeroPopup carries 1 argument(s), not declared here)

    void EnsurePopulated();                    // src: client.dll:0x0b6f50; guess: name
    static HeropediaHeroLists_t* GetHeroSortList(); // src: client.dll:0x0b5af0; guess: name

    // Inlined into the popup handler client.dll:0x1bf430. guess: name
    void SetViewMode(int nMode, bool bOwnedOnly);

    CUtlVector<const char*> m_vecViewClasses;            // +0x28 guess: name; element [n] is the class switched on "HeroesPanelSwitch"
    int32_t m_nViewMode;                                 // +0x40 guess: name
    bool m_bPopulated;                                   // +0x44 guess: name
    panorama::CPanel2D* m_pTierPage;                     // +0x48 child "TierPageContainer"
    CDAC_DB_Page_Heropedia_Heroes_ByName* m_pNamePage;   // +0x50 child "NamePageContainer"
};
static_assert(offsetof(CDAC_DB_Page_Heropedia_Heroes, m_vecViewClasses) == 0x28, "CDAC_DB_Page_Heropedia_Heroes::m_vecViewClasses");
static_assert(offsetof(CDAC_DB_Page_Heropedia_Heroes, m_nViewMode) == 0x40, "CDAC_DB_Page_Heropedia_Heroes::m_nViewMode");
static_assert(offsetof(CDAC_DB_Page_Heropedia_Heroes, m_pNamePage) == 0x50, "CDAC_DB_Page_Heropedia_Heroes::m_pNamePage");
static_assert(sizeof(CDAC_DB_Page_Heropedia_Heroes) == 0x58, "CDAC_DB_Page_Heropedia_Heroes size");

struct DACUnitDef;
// src: guess - client.dll:0x09ea70 creates a panel for the unit under the supplied parent.
panorama::CPanel2D* CreateHeroCard(const DACUnitDef* pHero, panorama::CPanel2D* pParent);

// src: RTTI .?AVCDAC_DB_Page_Heropedia_Heroes_ByTier@@, factory client.dll:0x0b7920
class CDAC_DB_Page_Heropedia_Heroes_ByTier : public CDAC_DB_Page {
public:
    bool SetHeroList(HeropediaHeroLists_t* pList); // src: client.dll:0x0b7a30, guess: name
    bool m_bPopulated;
};
static_assert(offsetof(CDAC_DB_Page_Heropedia_Heroes_ByTier, m_bPopulated) == 0x28, "ByTier populated flag");
static_assert(sizeof(CDAC_DB_Page_Heropedia_Heroes_ByTier) == 0x30, "ByTier page size");

class CDAC_DB_Page_Heropedia_Heroes_ByName : public CDAC_DB_Page {
public:
    bool SetHeroList(HeropediaHeroLists_t* pList); // src: client.dll:0x0b7750; guess: name
    bool SetOwnedOnly(bool bOwned);                // src: client.dll:0x0b75f0; guess: name

    bool m_bPopulated;                // +0x28 guess: name
    panorama::CPanel2D* m_pHeroList;  // +0x30 child "HeroList" (constructor inlined in the factory that loads dac_db_page_heropedia_heroes_byname.xml)
};
static_assert(offsetof(CDAC_DB_Page_Heropedia_Heroes_ByName, m_pHeroList) == 0x30, "CDAC_DB_Page_Heropedia_Heroes_ByName::m_pHeroList");
static_assert(sizeof(CDAC_DB_Page_Heropedia_Heroes_ByName) == 0x38, "CDAC_DB_Page_Heropedia_Heroes_ByName size");

inline void CDAC_DB_Page_Heropedia_Heroes::SetViewMode(int nMode, bool bOwnedOnly) {
    EnsurePopulated();
    m_nViewMode = nMode;
    m_pPanel->SwitchClass("HeroesPanelSwitch", m_vecViewClasses[nMode]);
    m_pNamePage->SetHeroList(GetHeroSortList());
    m_pNamePage->SetOwnedOnly(bOwnedOnly);
}

class CDAC_DB_Page_Heropedia_HowToPlay : public CDAC_DB_Page {
public:
    ~CDAC_DB_Page_Heropedia_HowToPlay() override; // src: client.dll:0xb80b0 (scalar deleting destructor)

    bool m_bShown; // +0x28 guess: name (false in the constructor, set by the popup's switch handler client.dll:0x1bf3f0)
};
static_assert(sizeof(CDAC_DB_Page_Heropedia_HowToPlay) == 0x30, "CDAC_DB_Page_Heropedia_HowToPlay size");

class CDAC_DB_Page_Heropedia_Season : public CDAC_DB_Page {
public:
    bool m_bShown; // +0x28 guess: name (false in the constructor, set by client.dll:0x1bf600)
};
static_assert(sizeof(CDAC_DB_Page_Heropedia_Season) == 0x30, "CDAC_DB_Page_Heropedia_Season size");

class CDAC_DB_Page_Heropedia_Items_ByTier {
public:
    void EnsurePopulated(); // src: client.dll:0x0c4770; guess: name
};

class CDAC_DB_Page_Heropedia_Items_ByType {
public:
    void EnsurePopulated(); // src: client.dll:0x0c4d20; guess: name (fills "TypeList" once)
};

class CDAC_DB_Page_Heropedia_Items_ByName : public CDAC_DB_Page {
public:
    void EnsurePopulated(); // src: client.dll:0x0c4280; guess: name (fills the item list once)
    bool SetOwnedOnly(bool bOwned); // expanded in client.dll:0x0b8770; guess: name (as the heroes page's 0x0b75f0)

    bool m_bPopulated;               // +0x28 guess: name
    panorama::CPanel2D* m_pItemList; // +0x30 guess: name (0xb87ef)
};

class CDAC_DB_Page_Heropedia_Items : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Heropedia_Items(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xb8240
    ~CDAC_DB_Page_Heropedia_Items() override; // src: client.dll:0xb84d0 (scalar deleting destructor)
    void Populate();                 // src: client.dll:0x0b85d0; guess: name
    bool SetOwnedOnly(bool bOwned);  // src: client.dll:0x0b8770; guess: name
    bool OnShowItemsByTierPage();    // src: client.dll:0x0b8620; guess: name (class "TierPageSwitch")
    bool OnShowItemsByTypePage();    // src: client.dll:0x0b8670; guess: name (class "TypePageSwitch")
    bool OnShowItemsByNamePage();    // src: client.dll:0x0b86f0; guess: name (class "NamePageSwitch")

    // Inlined into the popup handler client.dll:0x1bf4e0. guess: name
    void Show()
    {
        if (!m_bShown) {
            m_bShown = true;
            Populate();
            m_pTierPage->EnsurePopulated();
            m_nViewMode = 1;
            m_pPanel->SwitchClass("ItemsPanelSwitch", "TierPageSwitch");
        }
    }

    bool m_bShown;                                     // +0x28 guess: name
    CDAC_DB_Page_Heropedia_Items_ByTier* m_pTierPage;  // +0x30 child "TierPageContainer"
    CDAC_DB_Page_Heropedia_Items_ByType* m_pTypePage;  // +0x38 child "TypePageContainer"
    CDAC_DB_Page_Heropedia_Items_ByName* m_pNamePage;  // +0x40 child "NamePageContainer"
    int32_t m_nViewMode;                               // +0x48 guess: name
};
static_assert(offsetof(CDAC_DB_Page_Heropedia_Items, m_nViewMode) == 0x48, "CDAC_DB_Page_Heropedia_Items::m_nViewMode");
static_assert(sizeof(CDAC_DB_Page_Heropedia_Items) == 0x50, "CDAC_DB_Page_Heropedia_Items size");
