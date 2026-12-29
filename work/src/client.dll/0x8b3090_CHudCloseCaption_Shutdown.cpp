// src: RTTI .?AVCHudCloseCaption@@ (vtable client.dll:0xea1928, slot 5);
//      public Source SDK hud_closecaption.cpp CHudCloseCaption::Shutdown / Reset (slot 10, 0x8b35b0).
#include "source2/client_hud_element.h"

class CHudCloseCaption : public CHudElement {
public:
    void Shutdown() override;
    virtual void Reset(); // slot 10 (+0x50): client.dll:0x8b35b0
};

// client.dll:0x8b3090 (205 B)
void CHudCloseCaption::Shutdown() {
    m_pMessageHooks->Shutdown();
    StopListeningForAllEvents();
    Reset();
}
