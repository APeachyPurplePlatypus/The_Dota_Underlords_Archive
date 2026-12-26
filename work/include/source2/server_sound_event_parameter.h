#pragma once
// src: RTTI .?AVCSoundEventParameter@@ (vtable 0xf7ae10); schema (work/schemas/server.dll.json: CSoundEventParameter
//      0x458 [3 fields], base CBaseEntity 0x440); inline constructor in the schema class ops server.dll:0x95cf40.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_lerpdata.h" // SndOpEventGuid_t

struct inputdata_t;

class CSoundEventParameter : public CBaseEntity {
public:
    // guess: body order from the stores of the inline constructor (the guid after the zeroed symbol)
    CSoundEventParameter() {
        m_nGUID.m_nGuid = 0;
        m_nGUID.m_hStackHash = -1;
        m_flFloatValue = 0.0f;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    void InputSetEventGuid(inputdata_t& inputdata);  // server.dll:0x95ca60
    void InputSetFloatValue(inputdata_t& inputdata); // server.dll:0x95cb10
    void SendFloatValue(); // guess: name (inlined into both inputs)

    SndOpEventGuid_t m_nGUID;                     // +0x440 (schema span 8; the inputs store both halves of one 64-bit value)
    CUtlSymbolLarge m_iszParamName = { nullptr }; // +0x448
    float m_flFloatValue;                         // +0x450
};
static_assert(offsetof(CSoundEventParameter, m_iszParamName) == 0x448, "CSoundEventParameter::m_iszParamName");
static_assert(sizeof(CSoundEventParameter) == 0x458, "CSoundEventParameter size");
