#pragma once
// src: RTTI .?AVCTriggerHurt@@ / .?AVCTriggerHurtGhost@@ / .?AVCScriptTriggerHurt@@; schema
//      (work/schemas/server.dll.json); SDK triggers.h; inline constructors in the schema class ops
//      server.dll:0x449ae0 / 0x449c00 / 0x986f90.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"
#include "entity_io.h"

// ---- CTriggerHurt (schema server.dll.json: sizeof 0x880, 14 fields, base CBaseTrigger 0x7e0) ----
// src: RTTI .?AVCTriggerHurt@@ (vtable 0xe65e30); inline constructor in the schema class ops server.dll:0x449ae0;
//      SDK triggers.h CTriggerHurt
class CTriggerHurt : public CBaseTrigger {
public:
    CTriggerHurt() {
        // This field came along after levels were built so the field defaults to 20 here in the constructor.
        m_flDamageCap = 20.0f;
        // Zero the force via the public SDK Vector::Zero() (`x = y = z = 0.0f`); calling the inline method preserves
        // the exact scheduler order in CTriggerHurt (0x449ae0) and derived CTriggerHurtGhost / CScriptTriggerHurt
        // (0x449c00 / 0x986f90).
        m_vDamageForce.Zero();
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    virtual void TriggerSlot215(); virtual void TriggerSlot216(); virtual void TriggerSlot217(); virtual void TriggerSlot218(); virtual void TriggerSlot219();
    virtual void TriggerSlot220(); virtual void TriggerSlot221(); virtual void TriggerSlot222(); virtual void TriggerSlot223();
    virtual bool PassesTriggerFilters(CBaseEntity* pOther); // slot 224 (+0x700)
    void Spawn(CEntityKeyValues* pKeyValues);               // server.dll:0x971550 (348 B, slot 7)
    void RadiationThink();                                  // server.dll:0x971820; public Source SDK triggers.h
    int HurtAllTouchers(float dt);                          // server.dll:0x9723e0; public Source SDK triggers.h
    void NavThink();                                        // server.dll:0x9716b0; public Source SDK triggers.h
    void EndTouch(CBaseEntity* pOther);                     // server.dll:0x972270 (360 B, slot 119)

    float m_flOriginalDamage;                 // +0x7e0
    float m_flDamage;                         // +0x7e4
    float m_flDamageCap;                      // +0x7e8
    float m_flLastDmgTime;                    // +0x7ec
    float m_flForgivenessDelay = 3.0f;        // +0x7f0
    int32_t m_bitsDamageInflict;              // +0x7f4
    int32_t m_damageModel;                    // +0x7f8
    bool m_bNoDmgForce;                       // +0x7fc
    Vector m_vDamageForce;                    // +0x800
    bool m_thinkAlways;                       // +0x80c
    float m_hurtThinkPeriod;                  // +0x810
    CEntityIOOutput m_OnHurt;                 // +0x818
    CEntityIOOutput m_OnHurtPlayer;           // +0x840
    CUtlVector<CHandle<CBaseEntity> > m_hurtEntities; // +0x868
};
static_assert(offsetof(CTriggerHurt, m_vDamageForce) == 0x800, "CTriggerHurt::m_vDamageForce");
static_assert(offsetof(CTriggerHurt, m_OnHurt) == 0x818, "CTriggerHurt::m_OnHurt");
static_assert(offsetof(CTriggerHurt, m_hurtEntities) == 0x868, "CTriggerHurt::m_hurtEntities");
static_assert(sizeof(CTriggerHurt) == 0x880, "CTriggerHurt size");

// src: RTTI .?AVCTriggerHurtGhost@@; schema (sizeof 0x880, no fields); schema class ops 0x449c00
class CTriggerHurtGhost : public CTriggerHurt {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};

// src: RTTI .?AVCScriptTriggerHurt@@; schema (sizeof 0x890, 1 field); schema class ops 0x986f90
class CScriptTriggerHurt : public CTriggerHurt {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    Vector m_vExtent; // +0x880
};
static_assert(offsetof(CScriptTriggerHurt, m_vExtent) == 0x880, "CScriptTriggerHurt::m_vExtent");
static_assert(sizeof(CScriptTriggerHurt) == 0x890, "CScriptTriggerHurt size");
