#pragma once
// src: RTTI (.?AVCTriggerToggleSave@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerToggleSave 0x7e8 [1 field: m_bDisabled +0x7e0], base CBaseTrigger 0x7e0);
//      str ("autosave\n");
//      reads server_trigger.h read-only.
// Standalone Source 2 server CTriggerToggleSave header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

class IEngineServerToggleSave {
public:
    virtual void Es0(); virtual void Es1(); virtual void Es2(); virtual void Es3(); virtual void Es4();
    virtual void Es5(); virtual void Es6(); virtual void Es7(); virtual void Es8(); virtual void Es9();
    virtual void Es10(); virtual void Es11(); virtual void Es12(); virtual void Es13(); virtual void Es14();
    virtual void Es15(); virtual void Es16(); virtual void Es17(); virtual void Es18(); virtual void Es19();
    virtual void Es20(); virtual void Es21(); virtual void Es22(); virtual void Es23(); virtual void Es24();
    virtual void Es25(); virtual void Es26(); virtual void Es27(); virtual void Es28(); virtual void Es29();
    virtual void Es30(); virtual void Es31(); virtual void Es32(); virtual void Es33(); virtual void Es34();
    virtual void ServerCommand(const char* pszCmd); // slot 35 (+0x118)
};

class IGameServerToggleSave {
public:
    virtual void Gs0(); virtual void Gs1(); virtual void Gs2(); virtual void Gs3(); virtual void Gs4();
    virtual void Gs5(); virtual void Gs6(); virtual void Gs7(); virtual void Gs8(); virtual void Gs9();
    virtual void Gs10(); virtual void Gs11(); virtual void Gs12(); virtual void Gs13(); virtual void Gs14();
    virtual void Gs15(); virtual void Gs16(); virtual void Gs17(); virtual void Gs18(); virtual void Gs19();
    virtual void Gs20(); virtual void Gs21(); virtual void Gs22(); virtual void Gs23(); virtual void Gs24();
    virtual void Gs25(); virtual void Gs26(); virtual void Gs27(); virtual void Gs28(); virtual void Gs29();
    virtual void Gs30(); virtual void Gs31(); virtual void Gs32(); virtual void Gs33(); virtual void Gs34();
    virtual void Gs35(); virtual void Gs36(); virtual void Gs37(); virtual void Gs38(); virtual void Gs39();
    virtual void Gs40(); virtual void Gs41(); virtual void Gs42(); virtual void Gs43(); virtual void Gs44();
    virtual void Gs45(); virtual void Gs46(); virtual void Gs47(); virtual void Gs48(); virtual void Gs49();
    virtual void Gs50(); virtual void Gs51(); virtual void Gs52(); virtual void Gs53(); virtual void Gs54();
    virtual void Gs55(); virtual void Gs56(); virtual void Gs57(); virtual void Gs58();
    virtual bool IsMultiplayer(); // slot 59 (+0x1d8)
};

extern IEngineServerToggleSave* g_pToggleSaveEngineServer; // src: server.dll:0x12b5fb8
extern IGameServerToggleSave* g_pToggleSaveGameServer;     // src: server.dll:0x12b5fc0
extern void* g_pToggleSaveEntitySystem;                    // src: server.dll:0x12538a0

void Server_ToggleSaveBaseSpawn(CBaseTrigger* pSelf, CEntityKeyValues* pKV);     // src: server.dll:0x96f220
void Server_ToggleSaveInitTrigger(CBaseTrigger* pSelf, CEntityKeyValues* pKV);   // src: server.dll:0x96f7c0
void Server_ToggleSaveRemoveEntity(void* pEntitySystem, CBaseEntity* pEnt);      // src: server.dll:0xb2b7e0

// ---- CTriggerToggleSave (schema server.dll.json: sizeof 0x7e8, 1 field, base CBaseTrigger 0x7e0) ----
class CTriggerToggleSave : public CBaseTrigger {
public:
    void Touch(CBaseEntity* pOther);   // server.dll:0x97c520 (76 B)
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x97c4c0 (93 B)

    bool m_bDisabled;                  // +0x7e0
};
static_assert(offsetof(CTriggerToggleSave, m_bDisabled) == 0x7e0, "CTriggerToggleSave::m_bDisabled");
static_assert(sizeof(CTriggerToggleSave) == 0x7e8, "CTriggerToggleSave size");
