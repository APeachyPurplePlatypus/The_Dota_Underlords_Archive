// src: RTTI (.?AV?$GCClientJobLambda@...@GCSDK@@, .?AVCDACClientGCSystem@@ in client.dll)
//      str ("DACEquipLoadoutSuccess", "DACEquipLoadoutFailed" in callee client.dll:0x648610)
//      client.dll:0x0eb880 (43 B) - GCClientJobLambda::BYieldingRunJob for fixed loadout slot 0x16

#include <stdint.h>
#include "source2/client_dac_gcsystem.h"
#include "source2/gcsdk_job_lambda.h"

extern bool BYieldingEquipLoadout(
    CDACClientGCSystem* pGCSystem,
    uint32_t unDefIndex,
    uint32_t unLoadoutSlot,
    uint16_t unSubSlot); // src: client.dll:0x648610; guess: name

// src: guess - lambda closure for GCClientJobLambda at client.dll:0x0eb880
struct EquipFixedSlotLoadoutClosure {
    uint16_t m_unSubSlot;
    uint32_t m_unDefIndex;

    void operator()() const {
        BYieldingEquipLoadout(&g_DACClientGCSystem, m_unDefIndex, 0x16u, m_unSubSlot);
    }
};

template class GCSDK::GCClientJobLambda<EquipFixedSlotLoadoutClosure>;
