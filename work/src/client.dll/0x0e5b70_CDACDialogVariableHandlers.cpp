// src: RTTI .?AVCDACDialogVariableHandlers@@; str "dac_item_name", "dac_item_price", "dac_user_credits", "dac_filtered_string"
//      (client.dll:0xe5b70 registers each function under its argument name)
#include "source2/client_dac_dialog_variable_handlers.h"
#include "source2/client_dac_gcsystem.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuilocalization.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);                  // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
extern "C" __declspec(dllimport) bool V_BasicHtmlEntityEncode(char* pDest, int nDestSize, const char* pIn, int nInSize,
                                                             bool bPreserveWhitespace); // src: imp:tier0.dll!V_BasicHtmlEntityEncode

extern CGCClientSystem* g_pGCClientSystem; // src: client.dll:0x118fd00

// client.dll:0xe5b70
void CDACDialogVariableHandlers::RegisterHandlers() {
    g_pUIEngine->UILocalize()->RegisterDialogVariableHandler("dac_item_name", &LocalizeDacItemName, nullptr, nullptr);
    g_pUIEngine->UILocalize()->RegisterDialogVariableHandler("dac_item_price", &FormatDacItemPrice, nullptr, this);
    g_pUIEngine->UILocalize()->RegisterDialogVariableHandler("dac_item_base_price", &FormatDacItemBasePrice, nullptr, this);
    g_pUIEngine->UILocalize()->RegisterDialogVariableHandler("dac_persona", &FormatDacPersona, &ParsePersonaNameFlags, this);
    g_pUIEngine->UILocalize()->RegisterDialogVariableHandler("dac_player_slot_persona", &FormatDacPlayerSlotPersona, &ParsePersonaNameFlags, this);
    g_pUIEngine->UILocalize()->RegisterDialogVariableHandler("dac_filtered_string", &FormatDacFilteredString, nullptr, nullptr);
    g_pUIEngine->UILocalize()->RegisterDialogVariableHandler("dac_price", &FormatDacPrice, nullptr, this);
    g_pUIEngine->UILocalize()->RegisterDialogVariableHandler("dac_unit_name", &LocalizeDacUnitName, nullptr, this);
    g_pUIEngine->UILocalize()->RegisterDialogVariableHandler("dac_user_credits", &FormatDacUserCredits, nullptr, this);
    g_pGCClientSystem->m_GCClient.AddSOCacheListener(this);
}

// client.dll:0xe6090
const char* FormatDacUserCredits(const CUtlString& strValue, int nValue, panorama::IUIPanel* pPanel, const char* pszVariable, int nOptions,
                                 CDACDialogVariableHandlers* pHandlers) {
    AddDialogVariablePanel(pHandlers->m_vecCreditPanels, pPanel, pszVariable);
    static CRotatingTextBuffer s_Text;
    char* pszText = s_Text.Next();
    V_snprintf(pszText, CRotatingTextBuffer::BUFFER_SIZE, "%u", g_DACClientGCSystem.GetAccountCredits());
    return pszText;
}

// guess: names and roles. The text filter is off in this build; what is left of it is the static with its result.
inline bool IsTextFilterEnabled() { return false; }

inline CUtlString FilterText(const char* pszText) {
    static bool s_bFilterText = IsTextFilterEnabled(); // src: client.dll:0x1190f64
    return CUtlString(pszText);
}

// client.dll:0xe6620
const char* FormatDacFilteredString(const CUtlString& strValue) {
    static CRotatingTextBuffer s_Text;
    char* pszText = s_Text.Next();
    const char* pszValue = strValue.Get();
    char szEncoded[1024] = {};
    V_BasicHtmlEntityEncode(szEncoded, sizeof(szEncoded), pszValue, static_cast<int>(strlen(pszValue)), false);
    _V_strncpy(pszText, FilterText(szEncoded).Get(), CRotatingTextBuffer::BUFFER_SIZE);
    return pszText;
}
