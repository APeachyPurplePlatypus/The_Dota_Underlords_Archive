#pragma once
// src: RTTI CTriggerPush; schema (work/schemas/server.dll.json: CTriggerPush 0x7f8, base CBaseTrigger 0x7e0)
#include "../../../include/source2/server_trigger.h"

// src: server.dll:0xbdb030 (ctor) and server.dll:0xbdb1b0 (placeholder removal run by the destructor)
class ConVarRef {
public:
    explicit ConVarRef(const char* pszName);
    ~ConVarRef();
    bool GetBool() const { return m_pConVarState->m_nValue != 0; }

    void* m_pConVar;        // +0x00
    ConVar* m_pConVarState; // +0x08
};

void FUN_96f490(CBaseTrigger* pThis, int nArg); // src: server.dll:0x96f490 (CBaseTrigger tag)

class CTriggerPush : public CBaseTrigger {
public:
    Vector m_vecPushDir;          // +0x7e0
    bool m_bPushDirIsLocal;       // +0x7ec
    bool m_bTriggerOnStartTouch;  // +0x7ed
    float m_flAlternateTicksFix;  // +0x7f0
    float m_flPushSpeed;          // +0x7f4

    void FUN_979d50(int nArg);    // server.dll:0x979d50
    void Spawn(CEntityKeyValues* pKeyValues); // server.dll:0x979c50 (251 B, slot 7)
    void InputSetPushDirection(inputdata_t& inputdata); // server.dll:0x97a420 (134 B)
};
static_assert(offsetof(CTriggerPush, m_vecPushDir) == 0x7e0, "m_vecPushDir");
static_assert(offsetof(CTriggerPush, m_flAlternateTicksFix) == 0x7f0, "m_flAlternateTicksFix");
static_assert(offsetof(CTriggerPush, m_flPushSpeed) == 0x7f4, "m_flPushSpeed");
static_assert(sizeof(CTriggerPush) == 0x7f8, "CTriggerPush size");
