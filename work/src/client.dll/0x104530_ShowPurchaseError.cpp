#include "source2/client_ui_message_popup.h"

// client.dll:0x104530
void ShowPurchaseError(const char* pszError) {
    if (pszError && pszError[0])
        ShowMessagePopup(GetActivePopupManager(), "#DAC_PurchaseError_ErrorTitle", pszError);
}
