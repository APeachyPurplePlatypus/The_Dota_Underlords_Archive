#pragma once
// src: RTTI .?AVCDACDialogVariableHandlers@@ (client.dll:0xd12d38, 0xd12d08), .?AV?$CCallback@VCDACDialogVariableHandlers@@
//      UPersonaStateChange_t@@$0A@@@ (0xd129c8); str "dac_item_price", "dac_persona", "dac_user_credits" ... (client.dll:0xe5b70)
// The functions that write the text of the panorama arguments "{s:dac_...}", and the panels that show such a text.
#include <stddef.h>
#include <stdint.h>

#include "gameeventlistener.h"
#include "gcsdk_shared_object_cache.h"
#include "gcsdk_shared_object_listener.h"
#include "panorama/panelptr.h"
#include "steam_callback.h"
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct PersonaStateChange_t { // public Steamworks SDK steam/isteamfriends.h
    enum { k_iCallback = 304 };
    uint64_t m_ulSteamID;
    int m_nChangeFlags;
};

// guess: name. A panel whose dialog variable must be written again when the text changes.
struct DialogVariablePanel_t {
    panorama::CPanelPtr<panorama::IUIPanelClient> m_pPanel;
    CUtlString m_strVariable;
};
static_assert(offsetof(DialogVariablePanel_t, m_strVariable) == 0x08, "Dialog variable name offset");
static_assert(sizeof(DialogVariablePanel_t) == 0x10, "Dialog variable panel size");
typedef CUtlVector<DialogVariablePanel_t> DialogVariablePanelVector_t;

class CDACDialogVariableHandlers : public CGameEventListener, public GCSDK::ISharedObjectListener {
public:
    CDACDialogVariableHandlers();           // expanded in client.dll:0xe5780
    ~CDACDialogVariableHandlers() override; // src: client.dll:0xe5960
    void RegisterHandlers();                // src: client.dll:0xe5b70; guess: name

    // src: vtables client.dll:0xd12d38 (slot 1) and 0xd12d08 (slots 0 to 4): all but SOUpdated are the empty body client.dll:0x74100
    void FireGameEvent(IGameEvent* pEvent) override {}
    void SOCreated(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override {}
    void SOUpdated(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override; // src: client.dll:0xe6600
    void SODestroyed(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override {}
    void SOCacheSubscribed(GCSDK::CSOID owner, int32_t eEvent) override {}
    void SOCacheUnsubscribed(GCSDK::CSOID owner, int32_t eEvent) override {}

    void OnPersonaStateChange(PersonaStateChange_t* pParam); // src: client.dll:0xe69c0; guess: name

    CCallback<CDACDialogVariableHandlers, PersonaStateChange_t> m_PersonaStateChange; // +0x18 callback 304
    CUtlHashMapLarge<uint32_t, DialogVariablePanelVector_t*> m_mapPersonaPanels; // +0x40 guess: name
    DialogVariablePanelVector_t m_vecPricePanels;                           // +0x98 guess: name
    DialogVariablePanelVector_t m_vecCreditPanels;                          // +0xb0 guess: name
    int32_t m_nGameEventListenerID;                                         // +0xc8 result of the registration for "player_info_individual_updated"
};
static_assert(offsetof(CDACDialogVariableHandlers, m_vecPricePanels) == 0x98, "CDACDialogVariableHandlers::m_vecPricePanels");
static_assert(offsetof(CDACDialogVariableHandlers, m_vecCreditPanels) == 0xb0, "CDACDialogVariableHandlers::m_vecCreditPanels");
static_assert(sizeof(CDACDialogVariableHandlers) == 0xd0, "CDACDialogVariableHandlers size");

// The four texts that a function returns in turn, so that a result stays valid for the next three calls. guess: name
class CRotatingTextBuffer {
public:
    enum { NUM_BUFFERS = 4, BUFFER_SIZE = 512 };

    CRotatingTextBuffer() : m_nCurrent(0) {}

    char* Next() {
        m_nCurrent = (m_nCurrent + 1) % NUM_BUFFERS;
        m_szText[m_nCurrent][0] = '\0';
        return m_szText[m_nCurrent];
    }

private:
    char m_szText[NUM_BUFFERS][BUFFER_SIZE];
    uint32_t m_nCurrent;
};
static_assert(sizeof(CRotatingTextBuffer) == 0x804, "CRotatingTextBuffer size");

// guess: every function name
CDACDialogVariableHandlers& GetDACDialogVariableHandlers(); // src: client.dll:0xe5780
void AddDialogVariablePanel(DialogVariablePanelVector_t& vecPanels, panorama::IUIPanel* pPanel, const char* pszVariable); // src: client.dll:0xe7430
const char* FormatItemPrice(uint32_t unAmount);                                                                          // src: client.dll:0xe6160

const char* LocalizeDacItemName(const CUtlString& strValue, int nItemDef);  // src: client.dll:0xe5eb0
const char* LocalizeDacUnitName(const CUtlString& strUnitID);               // src: client.dll:0xe6010
const char* FormatDacUserCredits(const CUtlString& strValue, int nValue, panorama::IUIPanel* pPanel, const char* pszVariable, int nOptions,
                                 CDACDialogVariableHandlers* pHandlers);    // src: client.dll:0xe6090
const char* FormatDacPrice(const CUtlString& strValue, int nAmount);        // src: client.dll:0xe6270
const char* FormatDacItemPrice(const CUtlString& strValue, int nItemDef, panorama::IUIPanel* pPanel, const char* pszVariable, int nOptions,
                               CDACDialogVariableHandlers* pHandlers);      // src: client.dll:0xe6280
const char* FormatDacItemBasePrice(const CUtlString& strValue, int nItemDef, panorama::IUIPanel* pPanel, const char* pszVariable, int nOptions,
                                   CDACDialogVariableHandlers* pHandlers);  // src: client.dll:0xe6440
const char* FormatDacFilteredString(const CUtlString& strValue);            // src: client.dll:0xe6620
const char* FormatDacPlayerSlotPersona(const CUtlString& strValue, int nPlayerSlot, panorama::IUIPanel* pPanel, const char* pszVariable, int nOptions,
                                       CDACDialogVariableHandlers* pHandlers); // src: client.dll:0xe67b0
const char* FormatDacPersona(const CUtlString& strValue, int nAccountID, panorama::IUIPanel* pPanel, const char* pszVariable, int nOptions,
                             CDACDialogVariableHandlers* pHandlers);        // src: client.dll:0xe67e0
int ParsePersonaNameFlags(const char* pszOptions, int nUnused);             // src: client.dll:0xe6810
