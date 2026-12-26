#pragma once
// src: RTTI (.?AVCFogTrigger@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFogTrigger 0x840 [1 field], base CBaseTrigger 0x7e0);
//      reads server_trigger.h and server_entities.h read-only.
// Standalone Source 2 server CFogTrigger header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

class CFogTrigger;

void Server_BaseTriggerSpawn(CBaseTrigger* pSelf, CEntityKeyValues* pKV);         // src: server.dll:0x96f220
void Server_BaseTriggerInitTrigger(CBaseTrigger* pSelf, CEntityKeyValues* pKV);   // src: server.dll:0x96f7c0
void Server_BaseTriggerStartTouch(CBaseTrigger* pSelf, CBaseEntity* pOther);      // src: server.dll:0x9700d0
void Server_BaseTriggerEndTouch(CBaseTrigger* pSelf, CBaseEntity* pOther);        // src: server.dll:0x970360
void Server_PlayerOnEnterFogTrigger(CBasePlayer* pPlayer, CFogTrigger* pTrigger); // src: server.dll:0x7c1d20
void Server_FogListFindAndRemove(void* pFogList, const CEntityHandle* pHandle);   // src: server.dll:0x7e2100

// ---- CFogTrigger (schema server.dll.json: sizeof 0x840, 1 field, base CBaseTrigger) ----
class CFogTrigger : public CBaseTrigger {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    // slots 210..214 are CBaseModelEntity's (server_entities.h)
    virtual void FtSlot215();
    virtual void FtSlot216(); virtual void FtSlot217(); virtual void FtSlot218(); virtual void FtSlot219();
    virtual void FtSlot220(); virtual void FtSlot221(); virtual void FtSlot222(); virtual void FtSlot223();
    virtual bool PassesTriggerFilters(CBaseEntity* pOther); // slot 224 (+0x700)

    void Spawn(CEntityKeyValues* pKV);    // server.dll:0x3cbd10 (105 B)
    void StartTouch(CBaseEntity* pOther); // server.dll:0x3cbd80 (79 B)
    void EndTouch(CBaseEntity* pOther);   // server.dll:0x3cbdd0 (151 B)

    CServerFogParams m_fog; // +0x7e0..+0x840
};
static_assert(offsetof(CFogTrigger, m_fog) == 0x7e0, "CFogTrigger::m_fog");
static_assert(sizeof(CFogTrigger) == 0x840, "CFogTrigger size");
