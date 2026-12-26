#pragma once
// The ONE declaration of an entity output (CEntityIOOutput). Moved out of entity_io.h so that server_entities.h can hold
// typed outputs without the input-value helpers and the templates of entity_io.h.
#include <stddef.h>
#include <stdint.h>

#include "gameentitysystem.h"
#include "variant.h"

// src: Source 2 entityio.h
struct EntityIOOutputDesc_t;
// src: Source 2 entityio.h connection records; the list link at +0x30 is what NumberOfElements() walks
//      (CLogicCase::InputPickRandom, server.dll:0x884d80).
enum EntityIOTargetType_t : int32_t {
    ENTITY_IO_TARGET_INVALID = 6,
    ENTITY_IO_TARGET_ENTITYNAME_OR_CLASSNAME = 7,
};
struct EntityIOConnectionDesc_t {
    EntityIOConnectionDesc_t() {}
    // src: server.dll:0xb34b30 (the three strings go through the entity system's string pool)
    EntityIOConnectionDesc_t(EntityIOTargetType_t nTargetType, const char* pszTarget, const char* pszInput, const char* pszValue,
                             int nTimesToFire, float flDelay);

    CUtlSymbolLarge m_targetDesc;          // +0x00
    CUtlSymbolLarge m_targetInput;         // +0x08
    CUtlSymbolLarge m_valueOverride;       // +0x10
    CBaseHandle m_hTarget;                 // +0x18
    EntityIOTargetType_t m_nTargetType;    // +0x1c
    int32_t m_nTimesToFire;                // +0x20
    float m_flDelay;                       // +0x24
};
struct EntityIOConnection_t : public EntityIOConnectionDesc_t {
    bool m_bMarkedForRemoval;              // +0x28
    EntityIOConnection_t* m_pNext;         // +0x30
};
static_assert(offsetof(EntityIOConnection_t, m_pNext) == 0x30, "EntityIOConnection_t::m_pNext");
class CEntityIOOutput {
public:
    void FireOutputInternal(CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariantBase<>* pValue, float flDelay); // src: server.dll:0xb34c20
    void ParseEventAction(const char* EventData); // src: Source 2 entityio.h; server.dll:0xb34fc0 / client.dll:0xa6b8b0 (499 B, 5 chunks)

    // An output without a value fires an empty variant.
    void FireOutput(CEntityInstance* pActivator, CEntityInstance* pCaller, float flDelay = 0.0f) {
        CVariantBase<> value;
        FireOutputInternal(pActivator, pCaller, &value, flDelay);
    }

    // Number of connections (targets) on this output.
    int NumberOfElements() const {
        int count = 0;
        for (EntityIOConnection_t* ev = m_pConnections; ev != nullptr; ev = ev->m_pNext) {
            count++;
        }
        return count;
    }

    // src: RTTI .?AVCEntityIOOutput@@, vtable server.dll:0xc6dfa0 (2 slots; the six CEntityOutputTemplate<> vtables
    //      repeat them). The inline constructor seen in the schema class ops of every owning class (CTriggerLook
    //      0x9873e0, CLogicGameEventListener 0x877950) stores the vtable and the empty value only.
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0: server.dll:0xa2890
    virtual void EntityIOOutputSlot1();                   // slot 1: server.dll:0xa2880 (leaf; no caller named) guess: placeholder name

    EntityIOConnection_t* m_pConnections;  // +0x08
    EntityIOOutputDesc_t* m_pDesc;         // +0x10
    CVariantBase<> m_Value;                    // +0x18
};
static_assert(sizeof(CEntityIOOutput) == 0x28, "CEntityIOOutput size");
