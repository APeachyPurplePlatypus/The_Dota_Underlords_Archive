#pragma once
// src: RTTI (.?AVC_FuncCombineBarrier@@, .?AVC_BaseModelEntity@@ in client.dll:0x7f7af0)
//      schema (work/schemas/client.dll.json C_FuncCombineBarrier sizeof 1800, 3 fields)
// Canonical Source 2 C_FuncCombineBarrier header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_game_particle_manager.h"

struct CBarrierSceneFilter {
    uint64_t m_nMask00;   // +0x00
    uint64_t m_nMask08;   // +0x08
    uint64_t m_nMask10;   // +0x10
    uint32_t m_nMask18;   // +0x18
    uint32_t m_nFlags1C;  // +0x1c
};
static_assert(sizeof(CBarrierSceneFilter) == 0x20, "CBarrierSceneFilter size");

class IBarrierSceneObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void SetFilter(const CBarrierSceneFilter* pFilter); // slot 29 (+0xe8)
};

extern void FuncCombineBarrier_UpdateEffects(void* pBarrier); // src: client.dll:0x7f78c0

class IBarrierPhysicsWorld { // guess: name (the entry's world object)
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16();
    virtual void DestroyObject(IBarrierSceneObject* pObject); // slot 17 (+0x88) guess: name (client.dll:0x7f70b2)
};

struct CBarrierPhysicsWorldEntry {
    void* m_pReserved00;            // +0x00
    IBarrierPhysicsWorld* m_pWorld; // +0x08
};

struct CBarrierPhysicsWorldMgr {
    CBarrierPhysicsWorldEntry* GetWorld(uint32_t nWorldGroupId, uint32_t nSubId); // src: client.dll:0x2b8450
};
extern CBarrierPhysicsWorldMgr* g_pBarrierPhysicsWorldMgr; // src: client.dll:0x1131fc8

struct CBarrierParticleMgr {
    void DestroyParticleEffect(ParticleIndex_t nIndex, bool bImmediate); // src: client.dll:0x6e8610
};
extern CBarrierParticleMgr* g_pBarrierParticleMgr; // src: client.dll:0x10b2e88

class IBarrierGlowManager {
public:
    virtual void v00(); virtual void v01();
    virtual void UnregisterGlowObject(uint32_t hEntity); // slot 2 (+0x10)
};
extern IBarrierGlowManager* g_pBarrierGlowManager;              // src: client.dll:0x10ab850
extern void FuncCombineBarrier_BaseUpdateOnRemove(C_BaseEntity* pEnt); // src: client.dll:0x7c56c0

class C_FuncCombineBarrier : public C_BaseModelEntity {
public:
    IBarrierSceneObject* m_pSceneObject; // +0x6e8
    ParticleIndex_t m_nAmbientEffect;    // +0x6f0
    CUtlSymbolLarge m_EffectName;        // +0x6f8
    int32_t m_eBarrierState;             // +0x700

    void UpdateOnRemove(); // vtable slot 10: client.dll:0x7f7070
    void OnDataChanged(); // src: client.dll:0x7f7af0
};
static_assert(offsetof(C_FuncCombineBarrier, m_nAmbientEffect) == 0x6f0, "m_nAmbientEffect");
static_assert(offsetof(C_FuncCombineBarrier, m_EffectName) == 0x6f8, "m_EffectName");
static_assert(offsetof(C_FuncCombineBarrier, m_eBarrierState) == 0x700, "m_eBarrierState");
static_assert(sizeof(C_FuncCombineBarrier) == 1800, "C_FuncCombineBarrier size");
