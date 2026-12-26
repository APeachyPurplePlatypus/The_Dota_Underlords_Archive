#pragma once
// src: RTTI .?AVCBreakable@@ (base of CPushable / CPhysBox), schema CBreakable (server.dll.json: sizeof 0x710,
//      base CBaseModelEntity; fields as in work/include/source2/server_breakable.h, which declares no methods).
// CBreakable with the method server.dll:0x844570; the entity-handle lookup is the w174 one (g_pEntityList).

#include "w174_dac_entity_lookup.h"

// ---- CBreakable (schema server.dll.json: sizeof 0x710) ----
class CBreakable : public CBaseModelEntity, public IBreakableWithPropDataServer {
public:
    // server.dll:0x844570, CBaseEntity vtable slot 198 (+0x630) in CBreakable, CPhysBox and CPushable: the physics
    // attacker while it is recent (cf. Source SDK CBreakable::HasPhysicsAttacker(float dt)).
    CBaseEntity* FUN_844570(float flDeltaTime);

    uint64_t m_nBreakableState00;                 // +0x640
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
    CEntityOutput m_OnHealthChanged;              // +0x6b8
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
static_assert(offsetof(CBreakable, m_hPhysicsAttacker) == 0x708, "CBreakable::m_hPhysicsAttacker");
static_assert(sizeof(CBreakable) == 0x710, "CBreakable size");
