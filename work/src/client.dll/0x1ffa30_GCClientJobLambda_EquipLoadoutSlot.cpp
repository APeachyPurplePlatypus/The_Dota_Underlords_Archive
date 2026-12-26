// src: RTTI (.?AV?$GCClientJobLambda@...@GCSDK@@, .?AVCDACClientGCSystem@@ in client.dll)
//      str ("DACEquipLoadoutSuccess", "DACEquipLoadoutFailed" in callee client.dll:0x648610)
//      client.dll:0x1ffa30 (44 B) - GCClientJobLambda::BYieldingRunJob for loadout equip

#include <stdint.h>
#include "source2/client_dac_gcsystem.h"
#include "source2/gcsdk_job_lambda.h"

extern bool BYieldingEquipLoadout(
    CDACClientGCSystem* pGCSystem,
    uint32_t unDefIndex,
    uint32_t unLoadoutSlot,
    uint16_t unSubSlot); // src: client.dll:0x648610; guess: name

// src: guess - lambda closure for GCClientJobLambda at client.dll:0x1ffa30
struct EquipLoadoutSlotClosure {
    uint32_t m_unDefIndex;
    uint32_t m_unLoadoutSlot;
    uint16_t m_unSubSlot;

    void operator()() const {
        BYieldingEquipLoadout(&g_DACClientGCSystem, m_unDefIndex, m_unLoadoutSlot, m_unSubSlot);
    }
};

template class GCSDK::GCClientJobLambda<EquipLoadoutSlotClosure>;
