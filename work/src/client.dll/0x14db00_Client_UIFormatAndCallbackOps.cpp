// src: disasm (client.dll:0x14db00, 0x08b630, 0x25efb0, 0x286ab0, 0x27d4f0, 0x125070, 0x0cb110, 0x1720b0, 0x208870, 0x187860)
// Client zero-filler entity origin/velocity accessors, callback token, and UI action handlers.

#include "source2/client_ui_format_and_callback_ops.h"

int32_t CClientUIFormatResolver::ResolveFormatKey(void* pKeyValue, void* pUnused) {
    (void)pUnused;
    void* pKeyCopy = pKeyValue;
    uint64_t nOutResult;
    ResolveClientUIFormatBinding(&nOutResult, this, pKeyValue, &pKeyCopy);
    return 0;
}

CClientUICallbackToken* CClientUICallbackToken::SetupToken(void* pArgA, void* pArgB) {
    InitializeToken(pArgA, pArgA, pArgB);
    return this;
}

const Vector& CClientEntityOriginAccessor::GetUpdatedAbsOrigin() {
    return m_pGameSceneNode->GetAbsOrigin();
}

const Vector& CClientEntityVelocityAccessor::GetUpdatedAbsVelocity() {
    RefreshAbsVelocity();
    return m_vecAbsVelocity;
}

bool CClientSceneNotifyHandler::OnSceneNotify(void* pEvent) {
    ForwardSceneNotify(pEvent, g_pClientSceneDispatchContext);
    return true;
}

bool CClientUIShopPromoHandler::OnOpenShopPromoPopup() {
    TriggerClientShopPopup(0x2769, 1);
    return true;
}

bool CClientUIOverlayController::OnOverlayOptionToggled(int32_t nOptionId, bool bEnabled) {
    DispatchClientOverlayOption(nOptionId, bEnabled);
    return true;
}

bool CClientUIOverlayPhasePanel::OnCheckPhaseOverlay() {
    if (g_nClientOverlayPhase == 3) {
        RefreshPhaseOverlay();
    }
    return true;
}

bool CClientUITabSlotDialog::OnSelectTabSlot(int32_t nSlotIndex) {
    if (nSlotIndex >= 0 && static_cast<uint32_t>(nSlotIndex) < 4u) {
        ActivateTabSlot(nSlotIndex, true);
    }
    return true;
}

bool CClientUIPlayerHealthDialog::OnPublishPlayerHealth(int32_t nHealth) {
    SetDialogIntVariable("playerStateHP", nHealth);
    return true;
}
