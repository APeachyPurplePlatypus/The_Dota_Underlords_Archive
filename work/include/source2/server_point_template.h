#pragma once
// src: RTTI (.?AVCPointTemplate@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPointTemplate 0x4d0 [12 fields], base CLogicalEntity);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n", "defaultSession");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPointTemplate header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "vscript/hscript.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class ITemplatePrecacheMgr {
public:
    virtual void Pm0(); virtual void Pm1();
    virtual void AddEntityLump(const char* pszLumpSpec); // slot 2 (+0x10)
    virtual void FormatEntityLumpSpec(
        const char* pszSession,
        const char* pszWorld,
        const char* pszLump,
        const char* pszFilter,
        char* pOutBuf,
        int32_t nBufSize); // slot 3 (+0x18)
};

struct CPointTemplatePrecacheCtx {
    uint8_t m_Opaque00[0x10];            // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CEntityPrecacheContext prefix before lump manager (+0x10)
    ITemplatePrecacheMgr* m_pLumpMgr;    // +0x10
};
static_assert(offsetof(CPointTemplatePrecacheCtx, m_pLumpMgr) == 0x10, "CPointTemplatePrecacheCtx::m_pLumpMgr");

bool Server_PointTemplateKVHasKey(CEntityKeyValues* pKV, uint32_t nKeyHash);    // src: server.dll:0xb38060
void Server_PointTemplateKVRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390
void Server_PointTemplateBaseSpawn(CBaseEntity* pSelf, CEntityKeyValues* pKV);  // src: server.dll:0x7d94a0
void Server_PointTemplateRegister(CBaseEntity* pSelf);                          // src: server.dll:0xb1a6d0
void Server_PointTemplateBasePrecache(CBaseEntity* pSelf, CPointTemplatePrecacheCtx* pCtx); // src: server.dll:0xb19690

class IPointTemplateVTable {
public:
    virtual void Pt000(); virtual void Pt001(); virtual void Pt002(); virtual void Pt003(); virtual void Pt004();
    virtual void Pt005(); virtual void Pt006(); virtual void Pt007(); virtual void Pt008(); virtual void Pt009();
    virtual void Pt010(); virtual void Pt011(); virtual void Pt012(); virtual void Pt013(); virtual void Pt014();
    virtual void Pt015(); virtual void Pt016(); virtual void Pt017(); virtual void Pt018(); virtual void Pt019();
    virtual void Pt020(); virtual void Pt021(); virtual void Pt022(); virtual void Pt023(); virtual void Pt024();
    virtual void Pt025(); virtual void Pt026(); virtual void Pt027(); virtual void Pt028(); virtual void Pt029();
    virtual void Pt030(); virtual void Pt031(); virtual void Pt032(); virtual void Pt033(); virtual void Pt034();
    virtual void Pt035(); virtual void Pt036(); virtual void Pt037(); virtual void Pt038(); virtual void Pt039();
    virtual void Pt040(); virtual void Pt041(); virtual void Pt042(); virtual void Pt043(); virtual void Pt044();
    virtual void Pt045(); virtual void Pt046(); virtual void Pt047(); virtual void Pt048(); virtual void Pt049();
    virtual void Pt050(); virtual void Pt051(); virtual void Pt052(); virtual void Pt053(); virtual void Pt054();
    virtual void Pt055(); virtual void Pt056(); virtual void Pt057(); virtual void Pt058(); virtual void Pt059();
    virtual void Pt060(); virtual void Pt061(); virtual void Pt062(); virtual void Pt063(); virtual void Pt064();
    virtual void Pt065(); virtual void Pt066(); virtual void Pt067(); virtual void Pt068(); virtual void Pt069();
    virtual void Pt070(); virtual void Pt071(); virtual void Pt072(); virtual void Pt073(); virtual void Pt074();
    virtual void Pt075(); virtual void Pt076(); virtual void Pt077(); virtual void Pt078(); virtual void Pt079();
    virtual void Pt080(); virtual void Pt081(); virtual void Pt082(); virtual void Pt083(); virtual void Pt084();
    virtual void Pt085(); virtual void Pt086(); virtual void Pt087(); virtual void Pt088(); virtual void Pt089();
    virtual void Pt090(); virtual void Pt091(); virtual void Pt092(); virtual void Pt093(); virtual void Pt094();
    virtual void Pt095(); virtual void Pt096(); virtual void Pt097(); virtual void Pt098(); virtual void Pt099();
    virtual void Pt100(); virtual void Pt101(); virtual void Pt102(); virtual void Pt103(); virtual void Pt104();
    virtual void Pt105(); virtual void Pt106(); virtual void Pt107(); virtual void Pt108(); virtual void Pt109();
    virtual void Pt110(); virtual void Pt111(); virtual void Pt112(); virtual void Pt113(); virtual void Pt114();
    virtual void Pt115(); virtual void Pt116(); virtual void Pt117(); virtual void Pt118(); virtual void Pt119();
    virtual void Pt120(); virtual void Pt121(); virtual void Pt122(); virtual void Pt123(); virtual void Pt124();
    virtual void Pt125(); virtual void Pt126(); virtual void Pt127(); virtual void Pt128(); virtual void Pt129();
    virtual void Pt130(); virtual void Pt131(); virtual void Pt132(); virtual void Pt133(); virtual void Pt134();
    virtual void Pt135(); virtual void Pt136(); virtual void Pt137(); virtual void Pt138(); virtual void Pt139();
    virtual void Pt140(); virtual void Pt141(); virtual void Pt142(); virtual void Pt143(); virtual void Pt144();
    virtual void Pt145(); virtual void Pt146(); virtual void Pt147(); virtual void Pt148(); virtual void Pt149();
    virtual void Pt150(); virtual void Pt151(); virtual void Pt152(); virtual void Pt153(); virtual void Pt154();
    virtual void Pt155(); virtual void Pt156(); virtual void Pt157(); virtual void Pt158(); virtual void Pt159();
    virtual void Pt160(); virtual void Pt161(); virtual void Pt162(); virtual void Pt163(); virtual void Pt164();
    virtual void Pt165(); virtual void Pt166(); virtual void Pt167(); virtual void Pt168(); virtual void Pt169();
    virtual void Pt170(); virtual void Pt171(); virtual void Pt172(); virtual void Pt173(); virtual void Pt174();
    virtual void Pt175(); virtual void Pt176(); virtual void Pt177(); virtual void Pt178(); virtual void Pt179();
    virtual void Pt180(); virtual void Pt181(); virtual void Pt182(); virtual void Pt183(); virtual void Pt184();
    virtual void Pt185(); virtual void Pt186(); virtual void Pt187(); virtual void Pt188(); virtual void Pt189();
    virtual void Pt190(); virtual void Pt191(); virtual void Pt192(); virtual void Pt193(); virtual void Pt194();
    virtual void Pt195(); virtual void Pt196(); virtual void Pt197(); virtual void Pt198(); virtual void Pt199();
    virtual void Pt200(); virtual void Pt201(); virtual void Pt202(); virtual void Pt203(); virtual void Pt204();
    virtual void Pt205(); virtual void Pt206(); virtual void Pt207(); virtual void Pt208(); virtual void Pt209();
    virtual int32_t GetClientOnlySpawnMode(); // slot 210 (+0x690)
    virtual bool ShouldPrecacheAsync();       // slot 211 (+0x698)
};

// ---- CPointTemplate (schema server.dll.json: sizeof 0x4d0, 12 fields, base CLogicalEntity) ----
class CPointTemplate : public CLogicalEntity {
public:
    void Spawn(CEntityKeyValues* pKV);                      // server.dll:0x905b60 (243 B)
    void Precache(CPointTemplatePrecacheCtx* pCtx);         // server.dll:0x905cd0 (176 B)

    // src: script binding names in the class description builder server.dll:0x4448f0 (#func strings)
    HSCRIPT ScriptGetSpawnedEntities();                                         // server.dll:0x905ff0
    void ScriptSetSpawnCallback(HSCRIPT hCallbackFunc, HSCRIPT hCallbackScope); // server.dll:0x9061a0
    void ScriptForceSpawn();                                                    // server.dll:0x9061f0
    void ScriptDeleteCreatedSpawnGroups();                                      // server.dll:0x906260

    const char* m_iszWorldName;                 // +0x440
    const char* m_iszSource2EntityLumpName;     // +0x448
    const char* m_iszEntityFilterName;          // +0x450
    float m_flTimeoutInterval;                  // +0x458
    bool m_bAsynchronouslySpawnEntities;        // +0x45c
    uint8_t m_nAlign45d[3];                     // +0x45d..+0x460
    CEntityOutput m_pOutputOnSpawned;           // +0x460..+0x488
    int32_t m_clientOnlyEntityBehavior;         // +0x488
    int32_t m_ownerSpawnGroupType;              // +0x48c
    CUtlVectorRaw m_createdSpawnGroupHandles;   // +0x490..+0x4a8
    CUtlVectorRaw m_SpawnedEntityHandles;       // +0x4a8..+0x4c0
    uint64_t m_ScriptSpawnCallback;             // +0x4c0
    uint64_t m_ScriptCallbackScope;             // +0x4c8
};
static_assert(offsetof(CPointTemplate, m_iszWorldName) == 0x440, "CPointTemplate::m_iszWorldName");
static_assert(offsetof(CPointTemplate, m_flTimeoutInterval) == 0x458, "CPointTemplate::m_flTimeoutInterval");
static_assert(offsetof(CPointTemplate, m_bAsynchronouslySpawnEntities) == 0x45c, "CPointTemplate::m_bAsynchronouslySpawnEntities");
static_assert(offsetof(CPointTemplate, m_clientOnlyEntityBehavior) == 0x488, "CPointTemplate::m_clientOnlyEntityBehavior");
static_assert(offsetof(CPointTemplate, m_ScriptCallbackScope) == 0x4c8, "CPointTemplate::m_ScriptCallbackScope");
static_assert(sizeof(CPointTemplate) == 0x4d0, "CPointTemplate size");
