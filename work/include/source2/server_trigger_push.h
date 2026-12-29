#pragma once
// src: RTTI .?AVCTriggerPush@@; schema (work/schemas/server.dll.json: CTriggerPush, base CBaseTrigger).
#include "source2/server_trigger.h"

class CTriggerPush : public CBaseTrigger {
public:
    bool PassesTriggerFilters(CBaseEntity* pOther) override; // slot 224 (+0x700)
    void Spawn(CEntityKeyValues* pKeyValues); // server.dll:0x979c50 (251 B, slot 7)
    void StartTouch(CBaseEntity* pOther); // server.dll:0x979dd0 (305 B, slot 117)

    Vector m_vecPushDir;          // +0x7e0
    bool m_bPushDirIsLocal;       // +0x7ec
    bool m_bTriggerOnStartTouch;  // +0x7ed
    float m_flAlternateTicksFix;  // +0x7f0
    float m_flPushSpeed;          // +0x7f4
};
static_assert(sizeof(CTriggerPush) == 0x7f8, "CTriggerPush size");

// src: RTTI .?AVCScriptTriggerPush@@; schema (work/schemas/server.dll.json: sizeof 0x808, base CTriggerPush 0x7f8)
class CScriptTriggerPush : public CTriggerPush {
public:
    void Spawn(CEntityKeyValues* pKeyValues); // server.dll:0x979ae0 (350 B, slot 7)

    Vector m_vExtent; // +0x7f8
};
static_assert(offsetof(CScriptTriggerPush, m_vExtent) == 0x7f8, "CScriptTriggerPush::m_vExtent");
static_assert(sizeof(CScriptTriggerPush) == 0x808, "CScriptTriggerPush size");
