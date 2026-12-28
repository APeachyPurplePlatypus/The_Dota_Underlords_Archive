#pragma once
// src: RTTI .?AVCHealthComponent@@ : CEntityComponent (server.dll only; mac552 typeinfo "CHealthComponent" : CEntityComponent);
//      schema CHealthComponent (sizeof 0x18: m_lifeState +0x08, m_iMax +0x0c, m_iHealth +0x10, m_flDamageAccumulator +0x14);
//      str "LifeState_t" (the enum registered for field 0 by the schema class ops server.dll:0x3dd110).
#include <stdint.h>

#include "client_entities.h"

class ISchemaSystemTypeScope;

// public Source SDK 2013 const.h life states, as the schema enum LifeState_t (4 bytes: the class ops copy a dword).
enum LifeState_t : int32_t {
    LIFE_ALIVE = 0,
    LIFE_DYING = 1,
    LIFE_DEAD = 2,
    LIFE_RESPAWNABLE = 3,
    LIFE_DISCARDBODY = 4,
};

class CHealthComponent : public CEntityComponent {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override;
    datamap_t* GetDataDescMap() override;
    ScriptClassDesc_t* GetScriptDesc() override;
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)

    LifeState_t m_lifeState = LIFE_ALIVE; // +0x08
    int32_t m_iMax = 0;                   // +0x0c
    int32_t m_iHealth = 0;                // +0x10
    float m_flDamageAccumulator;          // +0x14 (not set by the constructor: ops 2 / 4 of server.dll:0x3dd110)
};
static_assert(sizeof(CHealthComponent) == 0x18, "CHealthComponent size");

extern int g_nHealthComponentIndex; // src: guess - component index at server.dll:0x11f8ee0
