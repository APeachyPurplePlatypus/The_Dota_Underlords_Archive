// src: RTTI (.?AV?$GCClientJobLambda@...@GCSDK@@, .?AVCDACClientGCSystem@@, .?AVCPanel2D@panorama@@ in client.dll)
//      str ("DACEquipLoadoutSuccess", "DACEquipLoadoutFailed" in callee client.dll:0x648610)
//      client.dll:0x18ff80 (45 B) - GCClientJobLambda::BYieldingRunJob for panel loadout equip

#include <stdint.h>
#include "source2/client_dac_gcsystem.h"
#include "source2/gcsdk_job_lambda.h"
#include "source2/panorama/panel2d.h"

extern bool BYieldingEquipLoadout(
    CDACClientGCSystem* pGCSystem,
    uint32_t unDefIndex,
    uint32_t unLoadoutSlot,
    uint16_t unSubSlot); // src: client.dll:0x648610; guess: name

// src: guess - Panorama loadout slot panel with slot/subslot fields right after CPanel2D (+0x20, +0x24)
class CDACLoadoutSlotPanel : public panorama::CPanel2D {
public:
    uint32_t m_unLoadoutSlot;
    uint16_t m_unSubSlot;
};

// src: guess - lambda closure for GCClientJobLambda at client.dll:0x18ff80
struct EquipPanelLoadoutClosure {
    uint32_t m_unDefIndex;
    const CDACLoadoutSlotPanel* m_pSlotPanel;

    void operator()() const {
        BYieldingEquipLoadout(
            &g_DACClientGCSystem,
            m_unDefIndex,
            m_pSlotPanel->m_unLoadoutSlot,
            m_pSlotPanel->m_unSubSlot);
    }
};

template class GCSDK::GCClientJobLambda<EquipPanelLoadoutClosure>;
