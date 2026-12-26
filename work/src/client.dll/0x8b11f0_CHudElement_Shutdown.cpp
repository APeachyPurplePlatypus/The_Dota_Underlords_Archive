#include "source2/client_hud_element.h"

// src: RTTI - CHudElement slot 5 at client.dll:0xea1b50.
// src: guess - shut down the message hooks owned by this HUD element.
void CHudElement::Shutdown() {
    m_pMessageHooks->Shutdown();
}
