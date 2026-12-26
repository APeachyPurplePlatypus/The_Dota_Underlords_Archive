// CDACClientSimulation::GameDeactivate: client.dll:0x66c7d0 (142 B, vtable slot 11)
// src: RTTI .?AVCDACClientSimulation@@; the event's type static 0x10a8fa8 is registered as "DACGameDeactivate" (client.dll:0x13780).
// Recipe: game area with /GL; the shipped code reads the two globals before it writes the member.
#include "source2/tier0_memalloc.h"

#include "source2/dac_client_simulation.h"
#include "source2/panorama_event0.h"

DECLARE_UI_EVENT0(DACGameDeactivate, CUIEvent0) // s_EventType client.dll:0x10a8fa8

void CDACClientSimulation::GameDeactivate(const EventGameDeactivate_t& msg) {
    m_nUnk784 = 0;
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACGameDeactivate::MakeEvent(nullptr));
}
