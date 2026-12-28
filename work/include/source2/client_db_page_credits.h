#pragma once
// src: RTTI (.?AVCDAC_DB_Page_Credits@@, .?AVCDAC_DB_Page@@, .?AVCUI_Page@@ in client.dll:0x0b39a0)
// Canonical Source 2 CDAC_DB_Page_Credits header
// (reads gameeventmanager.h & client_dac_postgame.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_ui_page.h"
#include "gameeventmanager.h"
#include "client_dac_postgame.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct KeyValues3; // tier1/kv3.h

// One line of the credits. guess: names (client.dll:0xb3dd0 shows them as the dialog variables "name" and "roles").
// The lists of the page below are CUtlVector<DACCreditsEntry_t>.
struct DACCreditsEntry_t {
    CUtlString m_strName;               // +0x00
    CUtlVector<CUtlString> m_vecRoles;  // +0x08
};
static_assert(sizeof(DACCreditsEntry_t) == 0x20, "DACCreditsEntry_t size");

class CDAC_DB_Page_Credits : public CDAC_DB_Page {
public:
    // guess: name. Fills one panel with rows of names: one name in a row for actors, four for the others.
    void FillCreditsPanel(panorama::CPanel2D* pContainer, const CUtlVector<DACCreditsEntry_t>& vecEntries, bool bActors); // src: client.dll:0x0b3dd0

    // guess: name. Loads "scripts/credits.json" once, fills the four panels and starts the scroll; returns the transition mode.
    int32_t Open(); // src: client.dll:0x0b3a40

    CDAC_DB_Page_Credits(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0b37f0
    virtual ~CDAC_DB_Page_Credits() override; // src: client.dll:0x0b39a0

    KeyValues3* m_pCreditsData;                          // +0x28 guess: name ("scripts/credits.json", client.dll:0x0b3a40)
    panorama::CPanel2D* m_pDevNamesContainer;            // +0x30 child "DevNamesContainer"
    panorama::CPanel2D* m_pContractorNamesContainer;     // +0x38 child "ContractorNamesContainer"
    panorama::CPanel2D* m_pActorNamesContainer;          // +0x40 child "ActorNamesContainer"
    panorama::CPanel2D* m_pThanksNamesContainer;         // +0x48 child "ThanksNamesContainer"
    // guess: names, from the members of the file that fill them (client.dll:0x0b3a40)
    CUtlVector<DACCreditsEntry_t> m_vecValve;            // +0x50 member "valve"
    CUtlVector<DACCreditsEntry_t> m_vecContractors;      // +0x68 member "contractors"
    CUtlVector<DACCreditsEntry_t> m_vecThanks;           // +0x80 member "thanks"
    CUtlVector<DACCreditsEntry_t> m_vecActors;           // +0x98 member "actors"
};
static_assert(offsetof(CDAC_DB_Page_Credits, m_pCreditsData) == 0x28, "CDAC_DB_Page_Credits::m_pCreditsData");
static_assert(offsetof(CDAC_DB_Page_Credits, m_vecValve) == 0x50, "CDAC_DB_Page_Credits::m_vecValve");
static_assert(offsetof(CDAC_DB_Page_Credits, m_vecActors) == 0x98, "CDAC_DB_Page_Credits::m_vecActors");
static_assert(sizeof(CDAC_DB_Page_Credits) == 0xb0, "CDAC_DB_Page_Credits size");
