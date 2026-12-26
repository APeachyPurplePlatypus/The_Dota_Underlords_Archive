#pragma once
// CDAC_UI_Violator (client.dll): a "new!" marker panel that hides itself once its name has been acknowledged.
// src: RTTI .?AVCDAC_UI_Violator@@ (vtable client.dll:0xd51cb0; bases CPanel2D, IUIPanelClient), factory
//      client.dll:0x2440a0 (0x28 bytes), str "name" @ 0xd00bb0, "Acknowledged" @ 0xd56ce8.
// p3 2026-11-28: was a stand-in (private base CDacViolatorPanelBase, string stand-in CDacViolatorString, padded
// registry struct); now the canonical CPanel2D subclass with CUtlString / CUtlVector members.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "tier0_memalloc.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"
#include "panorama_event.h"
#include "panorama_panel2d.h"

// guess: type and member names. The function-local static that client.dll:0x2441b0 returns (it registers its own
// DACAcknowledgeViolator handler 0x244750 when first used): the acknowledged names (count at +0x0, elements at
// +0x8: a CUtlVector) and a flag at +0x18 that panels test before trusting the list.
class CDACViolatorManager {
public:
    CUtlVector<const char*> m_vecAcknowledged; // +0x00
    bool m_bLoaded;                            // +0x18
};
static_assert(offsetof(CDACViolatorManager, m_bLoaded) == 0x18, "CDACViolatorManager::m_bLoaded");
extern CDACViolatorManager* GetDACViolatorManager(); // src: client.dll:0x2441b0; guess: name

extern panorama::CPanoramaSymbol g_Event_DACAcknowledgeViolator;        // src: client.dll:0x10a96c4 (CUIEvent1<const char*>)
extern panorama::CPanoramaSymbol g_Event_DACViolatorManagerInitialized; // src: client.dll:0x10a96c8 (CUIEvent0)

class CDAC_UI_Violator : public panorama::CPanel2D {
public:
    CDAC_UI_Violator(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID)
    {
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACAcknowledgeViolator, panorama::UtlMakeDelegate(this, &CDAC_UI_Violator::OnAcknowledgeViolator));
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACViolatorManagerInitialized,
                panorama::UtlMakeDelegate(this, &CDAC_UI_Violator::OnViolatorManagerInitialized));
    }
    virtual bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0x244a20

    bool OnAcknowledgeViolator(const char* pchName); // src: client.dll:0x244b70
    bool OnViolatorManagerInitialized();             // src: client.dll:0x244bd0

    // True when the manager lists the name as acknowledged (inlined into BSetProperty and the initialized handler).
    static bool IsAcknowledged(const char* pchName)
    {
        CDACViolatorManager* pManager = GetDACViolatorManager();
        for (int i = 0; i < pManager->m_vecAcknowledged.Count(); ++i) {
            if (strcmp(pchName, pManager->m_vecAcknowledged[i]) == 0)
                return true;
        }
        return false;
    }

    CUtlString m_sName; // +0x20 property "name"
};
static_assert(offsetof(CDAC_UI_Violator, m_sName) == 0x20, "CDAC_UI_Violator::m_sName");
static_assert(sizeof(CDAC_UI_Violator) == 0x28, "CDAC_UI_Violator size");
