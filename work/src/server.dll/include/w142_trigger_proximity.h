#pragma once
// src: RTTI CTriggerProximity; schema (work/schemas/server.dll.json: CTriggerProximity 0x820, base CBaseTrigger 0x7e0)
// Fields listed up to the one used; the shared header's virtual-slot run is not needed for a non-virtual method.
#include "../../../include/source2/server_trigger.h"

void FUN_96f220(CBaseTrigger* pThis, void* pArg); // src: server.dll:0x96f220 (CBaseTrigger tag)
void FUN_96f7c0(CBaseTrigger* pThis, void* pArg); // src: server.dll:0x96f7c0

class CTriggerProximity : public CBaseTrigger {
public:
    CBaseHandle m_hMeasureTarget;  // +0x7e0
    int64_t m_iszMeasureTarget;    // +0x7e8
    float m_fRadius;               // +0x7f0 (schema types it uint32_t; compared and set as float)

    void FUN_980940(void* pArg);   // server.dll:0x980940
};
static_assert(offsetof(CTriggerProximity, m_hMeasureTarget) == 0x7e0, "m_hMeasureTarget");
static_assert(offsetof(CTriggerProximity, m_iszMeasureTarget) == 0x7e8, "m_iszMeasureTarget");
static_assert(offsetof(CTriggerProximity, m_fRadius) == 0x7f0, "m_fRadius");
