#pragma once
// src: RTTI (.?AVCDAC_DB_Page_Credits@@, .?AVCDAC_DB_Page@@, .?AVCUI_Page@@ in client.dll:0x0b39a0)
// Canonical Source 2 CDAC_DB_Page_Credits header
// (reads gameeventmanager.h & client_dac_postgame.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "client_dac_postgame.h"

struct CDacCreditsSourceObj {
    ~CDacCreditsSourceObj(); // src: client.dll:0xaa8e30

    void* m_pData00; // +0x00
    void* m_pData08; // +0x08
};
static_assert(sizeof(CDacCreditsSourceObj) == 0x10, "CDacCreditsSourceObj size");

struct CDacCreditsEntryList {
    ~CDacCreditsEntryList(); // src: client.dll:0x0baa10

    void* m_pData00; // +0x00
    void* m_pData08; // +0x08
    void* m_pData10; // +0x10
};
static_assert(sizeof(CDacCreditsEntryList) == 0x18, "CDacCreditsEntryList size");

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

    CDAC_DB_Page_Credits(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0b37f0
    virtual ~CDAC_DB_Page_Credits() override; // src: client.dll:0x0b39a0

    CDacCreditsSourceObj* m_pCreditsData; // +0x28
    void* m_pReserved30;                  // +0x30
    void* m_pReserved38;                  // +0x38
    void* m_pReserved40;                  // +0x40
    void* m_pReserved48;                  // +0x48
    CDacCreditsEntryList m_List0;         // +0x50..+0x68
    CDacCreditsEntryList m_List1;         // +0x68..+0x80
    CDacCreditsEntryList m_List2;         // +0x80..+0x98
    CDacCreditsEntryList m_List3;         // +0x98..+0xb0
};
static_assert(offsetof(CDAC_DB_Page_Credits, m_pCreditsData) == 0x28, "CDAC_DB_Page_Credits::m_pCreditsData");
static_assert(offsetof(CDAC_DB_Page_Credits, m_List0) == 0x50, "CDAC_DB_Page_Credits::m_List0");
static_assert(offsetof(CDAC_DB_Page_Credits, m_List3) == 0x98, "CDAC_DB_Page_Credits::m_List3");
static_assert(sizeof(CDAC_DB_Page_Credits) == 0xb0, "CDAC_DB_Page_Credits size");
