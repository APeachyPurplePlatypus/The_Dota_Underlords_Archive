#pragma once
// src: RTTI (.?AVCTriggerMultiple@@, .?AVCTriggerOnce@@ in server.dll);
//      schema (work/schemas/server.dll.json: CTriggerMultiple 0x808 [m_OnTrigger at +0x7e0],
//              CTriggerOnce 0x808 [0 fields], base CBaseTrigger 0x7e0).
// Own header: the shared server_trigger*.h headers do not declare these two classes.
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_trigger.h"

namespace TriggerSpawnDetail {

void InitTrigger(CBaseTrigger* pTrigger, CEntityKeyValues* pKV);  // src: server.dll:0x96f220
void SpawnTrigger(CBaseTrigger* pTrigger, CEntityKeyValues* pKV); // src: server.dll:0x96f7c0

} // namespace TriggerSpawnDetail

class CTriggerMultiple : public CBaseTrigger {
public:
    static void MultiTouch(CBaseEntity* pSelf, CBaseEntity* pOther); // src: server.dll:0x973fe0

    CTriggerIOOutput m_OnTrigger; // +0x7e0
};
static_assert(offsetof(CTriggerMultiple, m_OnTrigger) == 0x7e0, "CTriggerMultiple::m_OnTrigger");
static_assert(sizeof(CTriggerMultiple) == 0x808, "CTriggerMultiple size");

class CTriggerOnce : public CTriggerMultiple {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x9742b0
};
static_assert(sizeof(CTriggerOnce) == 0x808, "CTriggerOnce size");
