#pragma once
// src: RTTI .?AVCTriggerPush@@; schema (work/schemas/server.dll.json: CTriggerPush, base CBaseTrigger).
#include "source2/server_trigger.h"

class CTriggerPush : public CBaseTrigger {
public:
    bool PassesTriggerFilters(CBaseEntity* pOther) override; // slot 224 (+0x700)
    void StartTouch(CBaseEntity* pOther); // server.dll:0x979dd0 (305 B, slot 117)

    Vector m_vecPushDir;          // +0x7e0
    bool m_bPushDirIsLocal;       // +0x7ec
    bool m_bTriggerOnStartTouch;  // +0x7ed
    float m_flAlternateTicksFix;  // +0x7f0
    float m_flPushSpeed;          // +0x7f4
};
