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

extern panorama::CPanoramaSymbol g_Event_DACAcknowledgeViolator;        // src: client.dll:0x10a96c4 (CUIEvent1<const char*>)
extern panorama::CPanoramaSymbol g_Event_DACViolatorManagerInitialized; // src: client.dll:0x10a96c8 (CUIEvent0)

struct DACViolatorManagerInitialized {
    static panorama::CPanoramaSymbol s_symEvent;                             // src: client.dll:0x10a96c8
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget); // src: client.dll:0x243ee0
};

// src: public SDK tier1/strtools.h
inline int V_strlen(const char* pszString) { return (int)strlen(pszString); }

static const char* const k_pszAcknowledgedViolatorsKey = "AcknowledgedViolators";
static const char* const k_pszAcknowledgedViolatorsFile = "scripts/dac_acknowledged_violators.txt";

// guess: class, member and method names (event DACViolatorManagerInitialized). The names of the violators the player has
// acknowledged, kept in the Steam cloud file "scripts/dac_acknowledged_violators.txt". The manager owns the strings.
class CDACViolatorManager {
public:
    CDACViolatorManager() : m_bLoaded(false) {
        if (panorama::IUIEngine* pUIEngine = panorama::UIEngine())
            pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACAcknowledgeViolator, panorama::UtlMakeDelegate(this, &CDACViolatorManager::OnAcknowledgeViolator));
    }

    bool OnAcknowledgeViolator(const char* pchName); // src: client.dll:0x244750
    void LoadAcknowledged();                         // src: client.dll:0x244290
    void SaveAcknowledged();                         // src: client.dll:0x2448e0
    bool IsAcknowledged(const char* pchName) const { // expanded in client.dll:0x244750 and in the violator panel
        for (int i = 0; i < m_vecAcknowledged.Count(); ++i) {
            if (strcmp(pchName, m_vecAcknowledged[i]) == 0)
                return true;
        }
        return false;
    }
    // guess: name. Expanded in client.dll:0x244750 and 0x244290
    static char* CopyName(const char* pszName) {
        if (!pszName)
            return nullptr;
        size_t nBufferSize = V_strlen(pszName) + 1;
        char* pszCopy = (char*)g_pMemAlloc->Alloc(nBufferSize);
        strcpy(pszCopy, pszName);
        return pszCopy;
    }

    CUtlVector<const char*> m_vecAcknowledged; // +0x00
    bool m_bLoaded;                            // +0x18 panels test it before they trust the list
};
static_assert(offsetof(CDACViolatorManager, m_bLoaded) == 0x18, "CDACViolatorManager::m_bLoaded");
extern CDACViolatorManager* GetDACViolatorManager(); // src: client.dll:0x2441b0; guess: name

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

    // expanded into BSetProperty and the initialized handler
    static bool IsAcknowledged(const char* pchName) { return GetDACViolatorManager()->IsAcknowledged(pchName); }

    CUtlString m_sName; // +0x20 property "name"
};
static_assert(offsetof(CDAC_UI_Violator, m_sName) == 0x20, "CDAC_UI_Violator::m_sName");
static_assert(sizeof(CDAC_UI_Violator) == 0x28, "CDAC_UI_Violator size");
