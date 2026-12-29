#pragma once
// src: RTTI (.?AVCBreakable@@, .?AVIBreakableWithPropData@@ in server.dll);
//      schema (work/schemas/server.dll.json: CBreakable 0x710 [24 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CBreakable base header (shared by CPushable and CPhysBox).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "entity_io.h"

// ---- CBreakable (schema server.dll.json: sizeof 0x710, 24 fields, base CBaseModelEntity 0x638 + IBreakableWithPropDataServer 0x08) ----
class CBreakable : public CBaseModelEntity, public IBreakableWithPropDataServer, public CDefaultPlayerPickupVPhysics {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x841310
    bool CreateVPhysics() override; // slot 53, server.dll:0x841bd0
    void StartTouch(CBaseEntity* pOther) override; // slot 117, server.dll:0x841fd0
    virtual void Die(); // slot 215, server.dll:0x8436f0; public Source SDK func_break.cpp
    void Break(CBaseEntity* pBreaker); // expanded in 0x8427c0; public Source SDK func_break.cpp
    bool UpdateHealth(int iNewHealth, CBaseEntity* pActivator); // server.dll:0x8427c0; public Source SDK func_break.cpp
    void DamageSound(); // server.dll:0x841c80; public Source SDK func_break.cpp
    void InputSetMass(inputdata_t& inputdata); // server.dll:0x8426e0 (data description 0x840420)
    void Event_Killed(const CTakeDamageInfo& info) override; // slot 98, server.dll:0x843fc0
    int OnTakeDamage(const CTakeDamageInfo& info) override; // slot 96, server.dll:0x843140
    bool TraceAttack(const CTakeDamageInfo& info, const Vector& vecDir, class CGameTrace* ptr) override; // slot 142, server.dll:0x842ab0
    void VPhysicsCollision(int index, struct gamevcollisionevent_t* pEvent) override; // slot 61, server.dll:0x842c70

    // +0x640: the vtable of CDefaultPlayerPickupVPhysics
    int32_t m_Material;                           // +0x648
    CBaseHandle m_hBreaker;                       // +0x64c
    int32_t m_iPrevHealth;                        // +0x650
    int32_t m_Explosion;                          // +0x654
    QAngle m_GibDir;                              // +0x658
    uint32_t m_nGibDirRest;                       // +0x664
    CUtlSymbolLarge m_iszSpawnObject;             // +0x668
    float m_flPressureDelay;                      // +0x670
    int32_t m_iMinHealthDmg;                      // +0x674
    bool m_bTookPhysicsDamage;                    // +0x678
    uint8_t m_nTookDamageRest[3];                 // +0x679
    int32_t m_breakableType;                      // +0x67c
    CUtlSymbolLarge m_iszPropData;                // +0x680
    float m_impactEnergyScale;                    // +0x688
    uint32_t m_nImpactScaleRest;                  // +0x68c
    CEntityOutput m_OnBreak;                      // +0x690
    CEntityOutputTemplate<float> m_OnHealthChanged; // +0x6b8 (COutputFloat; src: work/src/tus/server_entity_ctors_wave20.cpp)
    float m_flDmgModBullet;                       // +0x6e0
    float m_flDmgModClub;                         // +0x6e4
    float m_flDmgModExplosive;                    // +0x6e8
    float m_flDmgModFire;                         // +0x6ec
    CUtlSymbolLarge m_iszPhysicsDamageTableName;  // +0x6f0
    CUtlSymbolLarge m_iszBasePropData;            // +0x6f8
    int32_t m_iInteractions;                      // +0x700
    int32_t m_PerformanceMode;                    // +0x704
    CBaseHandle m_hPhysicsAttacker;               // +0x708
    float m_flLastPhysicsInfluenceTime;           // +0x70c
};
static_assert(offsetof(CBreakable, m_Material) == 0x648, "CBreakable::m_Material");
static_assert(offsetof(CBreakable, m_iPrevHealth) == 0x650, "CBreakable::m_iPrevHealth");
static_assert(offsetof(CBreakable, m_OnBreak) == 0x690, "CBreakable::m_OnBreak");
static_assert(sizeof(CBreakable) == 0x710, "CBreakable size");

float GetBreakableDamage(const CTakeDamageInfo& inputInfo, IBreakableWithPropData* pProp = nullptr); // src: server.dll:0x708fa0; public Source SDK props.cpp
