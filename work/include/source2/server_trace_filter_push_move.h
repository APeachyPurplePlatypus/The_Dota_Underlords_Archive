#pragma once
// src: RTTI (.?AVCTraceFilterPushMove@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8b31b0 (244 B);
//      reads server_entities.h and trace_filter_skip_two.h read-only.
// Standalone Source 2 server CTraceFilterPushMove header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "trace_filter_skip_two.h"

class IPhysicsObjectPush {
public:
    virtual void Pm000(); virtual void Pm001(); virtual void Pm002(); virtual void Pm003(); virtual void Pm004();
    virtual void Pm005(); virtual void Pm006(); virtual void Pm007(); virtual void Pm008(); virtual void Pm009();
    virtual void Pm010(); virtual void Pm011(); virtual void Pm012(); virtual void Pm013(); virtual void Pm014();
    virtual void Pm015(); virtual void Pm016(); virtual void Pm017(); virtual void Pm018(); virtual void Pm019();
    virtual void Pm020(); virtual void Pm021(); virtual void Pm022(); virtual void Pm023(); virtual void Pm024();
    virtual void Pm025(); virtual void Pm026(); virtual void Pm027(); virtual void Pm028(); virtual void Pm029();
    virtual void Pm030(); virtual void Pm031(); virtual void Pm032(); virtual void Pm033(); virtual void Pm034();
    virtual void Pm035(); virtual void Pm036(); virtual void Pm037(); virtual void Pm038(); virtual void Pm039();
    virtual void Pm040(); virtual void Pm041(); virtual void Pm042(); virtual void Pm043(); virtual void Pm044();
    virtual void Pm045(); virtual void Pm046(); virtual void Pm047(); virtual void Pm048(); virtual void Pm049();
    virtual void Pm050(); virtual void Pm051(); virtual void Pm052(); virtual void Pm053(); virtual void Pm054();
    virtual void Pm055(); virtual void Pm056(); virtual void Pm057(); virtual void Pm058(); virtual void Pm059();
    virtual void Pm060(); virtual void Pm061(); virtual void Pm062(); virtual void Pm063(); virtual void Pm064();
    virtual void Pm065(); virtual void Pm066(); virtual void Pm067(); virtual void Pm068(); virtual void Pm069();
    virtual void Pm070(); virtual void Pm071(); virtual void Pm072(); virtual void Pm073(); virtual void Pm074();
    virtual void Pm075(); virtual void Pm076(); virtual void Pm077(); virtual void Pm078(); virtual void Pm079();
    virtual void Pm080(); virtual void Pm081(); virtual void Pm082(); virtual void Pm083(); virtual void Pm084();
    virtual void Pm085(); virtual void Pm086(); virtual void Pm087(); virtual void Pm088(); virtual void Pm089();
    virtual void Pm090(); virtual void Pm091(); virtual void Pm092(); virtual void Pm093(); virtual void Pm094();
    virtual void Pm095(); virtual void Pm096(); virtual void Pm097(); virtual void Pm098(); virtual void Pm099();
    virtual void Pm100(); virtual void Pm101(); virtual void Pm102(); virtual void Pm103(); virtual void Pm104();
    virtual void Pm105(); virtual void Pm106(); virtual void Pm107(); virtual void Pm108(); virtual void Pm109();
    virtual void Pm110(); virtual void Pm111(); virtual void Pm112(); virtual void Pm113(); virtual void Pm114();
    virtual void Pm115(); virtual void Pm116(); virtual void Pm117(); virtual void Pm118(); virtual void Pm119();
    virtual void Pm120(); virtual void Pm121(); virtual void Pm122(); virtual void Pm123(); virtual void Pm124();
    virtual void Pm125(); virtual void Pm126(); virtual void Pm127(); virtual void Pm128(); virtual void Pm129();
    virtual void Pm130(); virtual void Pm131(); virtual void Pm132(); virtual void Pm133(); virtual void Pm134();
    virtual void Pm135(); virtual void Pm136(); virtual void Pm137(); virtual void Pm138(); virtual void Pm139();
    virtual void Pm140(); virtual void Pm141(); virtual void Pm142(); virtual void Pm143(); virtual void Pm144();
    virtual void Pm145(); virtual void Pm146(); virtual void Pm147(); virtual void Pm148(); virtual void Pm149();
    virtual void Pm150(); virtual void Pm151(); virtual void Pm152(); virtual void Pm153(); virtual void Pm154();
    virtual void Pm155(); virtual void Pm156(); virtual void Pm157(); virtual void Pm158(); virtual void Pm159();
    virtual void Pm160(); virtual void Pm161(); virtual void Pm162(); virtual void Pm163(); virtual void Pm164();
    virtual bool IsAsleep(); // slot 165 (+0x528)
};

class IPhysicsAggregatePush {
public:
    virtual void Pa00(); virtual void Pa01(); virtual void Pa02(); virtual void Pa03();
    virtual void Pa04(); virtual void Pa05(); virtual void Pa06(); virtual void Pa07();
    virtual void Pa08(); virtual void Pa09(); virtual void Pa10(); virtual void Pa11();
    virtual int32_t GetBodyCount();                  // slot 12 (+0x60)
    virtual void Pa13();
    virtual IPhysicsObjectPush* GetBody(int32_t i);  // slot 14 (+0x70)
};

class CPhysModelStatePush {
public:
    virtual ~CPhysModelStatePush();       // +0x00 (CModelState vtable)
    void* m_pBoneCache08;                 // +0x08
    void* m_pBoneCache10;                 // +0x10
    void* m_pBoneCache18;                 // +0x18
    void* m_pBoneCache20;                 // +0x20
    void* m_pBoneCache28;                 // +0x28
    void* m_pBoneCache30;                 // +0x30
    void* m_pBoneCache38;                 // +0x38
    void* m_pBoneCache40;                 // +0x40
    void* m_pBoneCache48;                 // +0x48
    void* m_pBoneCache50;                 // +0x50
    void* m_pBoneCache58;                 // +0x58
    void* m_pBoneCache60;                 // +0x60
    void* m_pBoneCache68;                 // +0x68
    void* m_pBoneCache70;                 // +0x70
    void* m_pBoneCache78;                 // +0x78
    void* m_pBoneCache80;                 // +0x80
    void* m_pBoneCache88;                 // +0x88
    void* m_pBoneCache90;                 // +0x90
    void* m_pBoneCache98;                 // +0x98
    void* m_hModel;                       // +0xa0 (schema: CModelState::m_hModel)
    CUtlSymbolLarge m_ModelName;          // +0xa8 (schema: CModelState::m_ModelName)
    void* m_pClothStateB0;                // +0xb0
    void* m_pClothStateB8;                // +0xb8
    void* m_pClothStateC0;                // +0xc0
    void* m_pClothStateC8;                // +0xc8
    void* m_pClothStateD0;                // +0xd0
    void* m_pClothStateD8;                // +0xd8
    IPhysicsAggregatePush* m_pAggregate;  // +0xe0 (CSkeletonInstance+0x250)
};
static_assert(offsetof(CPhysModelStatePush, m_pAggregate) == 0xe0, "CPhysModelStatePush::m_pAggregate");

class CPhysSkeletonNodePush : public CGameSceneNode {
public:
    uint64_t m_nSkeletonHierarchyFlags0;  // +0x160
    uint64_t m_nSkeletonHierarchyFlags1;  // +0x168
    CPhysModelStatePush m_modelState;     // +0x170
};
static_assert(offsetof(CPhysSkeletonNodePush, m_modelState) == 0x170, "CPhysSkeletonNodePush::m_modelState");

class CTraceFilterPushMove;
bool Server_PushMoveShouldIgnore(CBaseEntity* pPusher, CBaseEntity* pEntity);            // src: server.dll:0x790c80
bool Server_TraceFilterSimpleShouldHit(CTraceFilterPushMove* pSelf, CBaseEntity* pEnt);  // src: server.dll:0x74fd10

// ---- CTraceFilterPushMove (server.dll:0x8b31b0, inherits frozen CTraceFilterSimple sizeof 0x40) ----
class CTraceFilterPushMove : public CTraceFilterSimple {
public:
    bool ShouldHitEntity(CBaseEntity* pEntity); // server.dll:0x8b31b0 (244 B)

    CBaseEntity* m_pPusher; // +0x40
};
static_assert(offsetof(CTraceFilterPushMove, m_pPusher) == 0x40, "CTraceFilterPushMove::m_pPusher");
