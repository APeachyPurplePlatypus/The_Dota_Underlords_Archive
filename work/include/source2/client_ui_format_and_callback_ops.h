#pragma once
// src: disasm (client.dll:0x14db00, 0x08b630, 0x25efb0, 0x286ab0, 0x27d4f0, 0x125070, 0x0cb110, 0x1720b0, 0x208870, 0x187860)
// Client zero-filler entity origin/velocity accessors, callback token, and UI action helpers
// (reads frozen client_entities.h 100% read-only; 0 filler arrays, 0 pad virtuals, 0 ODR).

#include <stdint.h>

#include "source2/client_entities.h"

void ResolveClientUIFormatBinding(void* pOutResult,
                                  void* pOwner,
                                  void* pKeyValue,
                                  void** ppKeyValue); // src: client.dll:0xaf47f0

class CClientUIFormatResolver {
public:
    int32_t ResolveFormatKey(void* pKeyValue, void* pUnused); // src: client.dll:0x14db00
};

class CClientUICallbackToken {
public:
    void InitializeToken(void* pKeyA, void* pKeyB, void* pArgB); // src: client.dll:0x08b650
    CClientUICallbackToken* SetupToken(void* pArgA, void* pArgB); // src: client.dll:0x08b630
};

class CClientEntityOriginAccessor : public C_BaseEntity {
public:
    const Vector& GetUpdatedAbsOrigin(); // src: client.dll:0x25efb0
};

class CClientEntityVelocityAccessor : public C_BaseEntity {
public:
    void RefreshAbsVelocity();             // src: client.dll:0x7cace0
    const Vector& GetUpdatedAbsVelocity(); // src: client.dll:0x286ab0
};

extern void* g_pClientSceneDispatchContext; // src: client.dll:0x1181c00

class CClientSceneNotifyHandler {
public:
    void ForwardSceneNotify(void* pEvent, void* pContext); // src: client.dll:0x277cf0
    bool OnSceneNotify(void* pEvent);                      // src: client.dll:0x27d4f0
};

void TriggerClientShopPopup(int32_t nPopupId, int32_t nMode);           // src: client.dll:0x106110
void DispatchClientOverlayOption(int32_t nOptionId, int32_t nEnabled);  // src: client.dll:0x1ceb20
extern int32_t g_nClientOverlayPhase;                                   // src: client.dll:0x115a360

class CClientUIShopPromoHandler {
public:
    bool OnOpenShopPromoPopup(); // src: client.dll:0x125070
};

class CClientUIOverlayController {
public:
    bool OnOverlayOptionToggled(int32_t nOptionId, bool bEnabled); // src: client.dll:0x0cb110
};

class CClientUIOverlayPhasePanel {
public:
    void RefreshPhaseOverlay(); // src: client.dll:0x1724b0
    bool OnCheckPhaseOverlay(); // src: client.dll:0x1720b0
};

class CClientUITabSlotDialog {
public:
    void ActivateTabSlot(int32_t nSlotIndex, bool bFocus); // src: client.dll:0x2092f0
    bool OnSelectTabSlot(int32_t nSlotIndex);              // src: client.dll:0x208870
};

class CClientUIPlayerHealthDialog {
public:
    void SetDialogIntVariable(const char* pszName, int32_t nValue); // src: client.dll:0xafe4b0
    bool OnPublishPlayerHealth(int32_t nHealth);                    // src: client.dll:0x187860
};
