// src: client.dll batch 26 (gem-w4 r15) - gcsdk CInlineJob callback
// Canonical gcsdk recipe: --profile valve --toolset 14.29.30148 -- /Iwork/include

#include <stdint.h>
#include "source2/panorama_event_parse.h"

class DACEvent_10ae9f4 {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10ae9f4
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

extern uint8_t* GetCurrencyMgr_918b80();                             // src: client.dll:0x918b80
extern void CopyCurrencyPrices_9352f0(void* pDst, const void* pMsg); // src: client.dll:0x9352f0
extern uint8_t* GetStoreUI_0e5780();                                 // src: client.dll:0x0e5780
extern void RefreshStore_0e5d60(void* pObj);                         // src: client.dll:0x0e5d60

// src: cls CInlineJob_CMsgGCToClientCurrencyPricePoints (client.dll:0x649ce0, 172 B)
void CInlineJob_CMsgGCToClientCurrencyPricePoints_Run(void* pSelf, void* pUnused, const void* pMsg) {
    CopyCurrencyPrices_9352f0(GetCurrencyMgr_918b80() + 0x550, pMsg);
    RefreshStore_0e5d60(GetStoreUI_0e5780() + 0x98);
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACEvent_10ae9f4::MakeEvent(nullptr));
}
