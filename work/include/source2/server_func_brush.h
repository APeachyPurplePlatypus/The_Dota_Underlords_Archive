#pragma once
// src: RTTI (.?AVCFuncCombineBarrier@@, .?AVCFuncElectrifiedVolume@@, .?AVCFuncBrush@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFuncCombineBarrier 0x6a0 [4 fields],
//              CFuncElectrifiedVolume 0x690 [1 field], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CFuncCombineBarrier & CFuncElectrifiedVolume header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_func_brush_ent.h"

struct CBarrierCollisionFilter {
    uint64_t m_nInteractsAs;          // +0x00
    uint64_t m_nInteractsWith;        // +0x08
    uint64_t m_nInteractsExclude;     // +0x10
    uint32_t m_nEntityId;             // +0x18
    uint16_t m_nHierarchyId;          // +0x1c
    uint8_t m_nCollisionGroup;        // +0x1e
    uint8_t m_nCollisionFunctionMask; // +0x1f
};
static_assert(sizeof(CBarrierCollisionFilter) == 0x20, "CBarrierCollisionFilter size");

class IBarrierPhysicsBody {
public:
    virtual void Pb0();  virtual void Pb1();  virtual void Pb2();  virtual void Pb3();
    virtual void Pb4();  virtual void Pb5();  virtual void Pb6();  virtual void Pb7();
    virtual void Pb8();  virtual void Pb9();  virtual void Pb10(); virtual void Pb11();
    virtual void Pb12(); virtual void Pb13(); virtual void Pb14(); virtual void Pb15();
    virtual void Pb16(); virtual void Pb17(); virtual void Pb18(); virtual void Pb19();
    virtual void Pb20(); virtual void Pb21(); virtual void Pb22(); virtual void Pb23();
    virtual void Pb24(); virtual void Pb25(); virtual void Pb26(); virtual void Pb27();
    virtual void Pb28();
    virtual void SetCollisionFilter(const CBarrierCollisionFilter& filter); // slot 29 (+0xe8)
};

class IBarrierPhysicsWorld {
public:
    virtual void Pw0();  virtual void Pw1();  virtual void Pw2();  virtual void Pw3();
    virtual void Pw4();  virtual void Pw5();  virtual void Pw6();  virtual void Pw7();
    virtual void Pw8();  virtual void Pw9();  virtual void Pw10(); virtual void Pw11();
    virtual void Pw12(); virtual void Pw13(); virtual void Pw14(); virtual void Pw15();
    virtual void Pw16();
    virtual void DestroyBody(IBarrierPhysicsBody* pBody); // slot 17 (+0x88)
};

struct CBarrierPhysicsWorldHandle {
    void* m_pReserved00;          // +0x00
    IBarrierPhysicsWorld* m_pWorld; // +0x08
};

struct CBarrierPhysicsSystem {
    CBarrierPhysicsWorldHandle* GetWorld(uint32_t worldGroupId, uint32_t nFlagsHigh); // src: server.dll:0x3f7e90
};

extern CBarrierPhysicsSystem* g_pBarrierPhysicsSystem; // src: server.dll:0x125e688

typedef CFuncBrush CFuncBrushBase; // older spelling of this header (RTTI: CFuncCombineBarrier : CFuncBrush; class in server_func_brush_ent.h)

void Server_FuncBrushTurnOff(CFuncBrushBase* pSelf);                             // src: server.dll:0x893870
void Server_FuncBrushTurnOn(CFuncBrushBase* pSelf);                              // src: server.dll:0x8939a0
void Server_FuncBarrierRebuildVisuals(CFuncBrushBase* pSelf);                    // src: server.dll:0x8944c0
void Server_FuncBrushBaseUpdateOnRemove(CBaseEntity* pSelf);                     // src: server.dll:0x7d5ab0

// ---- CFuncCombineBarrier (schema server.dll.json: sizeof 0x6a0, base CFuncBrushBase 0x658) ----
class CFuncCombineBarrier : public CFuncBrush {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void Spawn(const CEntityKeyValues* pKeyValues); // server.dll:0x893e70 (229 B, slot 7)
    bool CreateVPhysics() override;                 // server.dll:0x893f60 (754 B)
    void Precache(struct CEntityPrecacheContext* pContext); // server.dll:0x894730 (289 B, slot 5)
    void UpdateOnRemove(); // server.dll:0x894590 (104 B, slot 10)
    void TurnOn();         // server.dll:0x894600 (145 B, slot 216)
    void TurnOff();        // server.dll:0x8946a0 (136 B, slot 215)

    IBarrierPhysicsBody* m_pPhysicsBody = nullptr;             // +0x658
    CUtlSymbolLarge m_EffectName = { nullptr };                // +0x660 (datadesc 0x893b00)
    CUtlSymbolLarge m_EffectInterpenetrateName = { nullptr };  // +0x668 (datadesc)
    int32_t m_eBarrierState = 0;                               // +0x670
    CUtlVector<CBaseHandle> m_vecTouchingEntities;             // +0x678 guess: name/element type from CFuncElectrifiedVolume's sibling member
    CUtlSymbolLarge m_iFilterName = { nullptr };               // +0x690
    CBaseHandle m_hFilter;                                     // +0x698
};
static_assert(offsetof(CFuncCombineBarrier, m_pPhysicsBody) == 0x658, "CFuncCombineBarrier::m_pPhysicsBody");
static_assert(offsetof(CFuncCombineBarrier, m_eBarrierState) == 0x670, "CFuncCombineBarrier::m_eBarrierState");
static_assert(sizeof(CFuncCombineBarrier) == 0x6a0, "CFuncCombineBarrier size");
