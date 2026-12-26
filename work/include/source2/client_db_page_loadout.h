#pragma once
// src: RTTI (.?AVCDAC_DB_Page_Loadout@@, .?AVCDAC_DB_Page@@, .?AVCUI_Page@@ in client.dll:0x0cbe60)
// Canonical Source 2 CDAC_DB_Page_Loadout header
// (reads gameeventmanager.h & client_dac_postgame.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "client_dac_postgame.h"

struct CDacLoadoutSubState {
    void Shutdown(); // src: client.dll:0x0e7bd0
    ~CDacLoadoutSubState(); // src: client.dll:0x0b8bc0

    uint64_t m_aFields[14]; // +0x00..+0x70
};
static_assert(sizeof(CDacLoadoutSubState) == 0x70, "CDacLoadoutSubState size");

class CDAC_DB_Page_Loadout : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Loadout(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xcba30
    virtual ~CDAC_DB_Page_Loadout() override; // src: client.dll:0x0cbe60

    bool FUN_000ccdf0(const char* pszCategory); // src: client.dll:0x0ccdf0 (str "Show%s", "CurrentCategory")

    CUtlVectorMemAlloc<void*> m_vecSlots; // +0x28..+0x40
    CDacLoadoutSubState m_LoadoutState;   // +0x40..+0xb0
};
static_assert(offsetof(CDAC_DB_Page_Loadout, m_vecSlots) == 0x28, "CDAC_DB_Page_Loadout::m_vecSlots");
static_assert(offsetof(CDAC_DB_Page_Loadout, m_LoadoutState) == 0x40, "CDAC_DB_Page_Loadout::m_LoadoutState");
static_assert(sizeof(CDAC_DB_Page_Loadout) == 0xb0, "CDAC_DB_Page_Loadout size");
