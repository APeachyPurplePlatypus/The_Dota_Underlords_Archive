#pragma once
// src: work/src/server.dll/include/w176_entity_io.h (w176's entity I/O model, copied here unchanged except that
//      CEntityIOOutput has its two virtual functions instead of a `void* vtable` member, so that the inline
//      constructors of the owning classes store the vtable as shipped); server.dll:0xb34c20 (the entity output core
//      every output fire calls); Source 2 entityio.h names (CEntityIOOutput, FireOutputInternal,
//      CVariantBase<CVariantDefaultAllocator>); schema atomic names "CEntityIOOutput", "CEntityOutputTemplate" (0x28 B,
//      align 8), "CVariantBase" (0x10 B) with class argument "CVariantDefaultAllocator" (CLogicCase op 0, 0x88a400).
// Include a base-entity header (server_entities.h) first.
#include <stddef.h>
#include <stdint.h>

#include "gameentitysystem.h"
#include "entity_io_output.h" // CEntityIOOutput and its connection records

#include "variant.h" // CVariantDefaultAllocator, CVariantBase<>, CVariant, inputdata_t, fieldtype_t (rt1 2026-11-29: one declaration)

extern char g_szInputVariantScratch[512]; // src: server.dll:0x125e370 (same name as server_entity_input_ops.h)

// Text of an input value: string payloads directly, anything else formatted into the shared scratch buffer.
inline const char* InputValueString(const CVariantBase<>& value) {
    if (value.m_type == FIELD_CSTRING) {
        return static_cast<const char*>(value.m_pData);
    }
    if (value.m_type == FIELD_STRING) {
        const char* pszRaw = static_cast<const char*>(value.m_pData);
        return pszRaw ? pszRaw : "";
    }
    value.ToString(g_szInputVariantScratch, 512);
    return g_szInputVariantScratch;
}

// src: server.dll:0xb299e0 / client.dll:0xa57610 (the game string pool, Source SDK name; work/src/tus/alloc_pooled_string.cpp)
CUtlSymbolLarge AllocPooledString(const char* pszValue);

// Value of a float input (doubles are narrowed).
inline float InputValueFloat(const CVariantBase<>& value) {
    return (value.m_type == FIELD_FLOAT64) ? (float)value.m_dValue : value.m_flValue;
}

bool VariantToFloat(const CVariant* pValue, float* pflResult); // src: server.dll:0x3c2130, client.dll:0x280720 (work/src/tus/variant_to_float.cpp)

// An output that carries a typed value (float instantiation only, as used here).
template <class Type>
class CEntityOutputTemplate : public CEntityIOOutput {
public:
    Type Get() const {
        Type retVal = Type();
        VariantToFloat(&m_Value, &retVal);
        return retVal;
    }
    void Init(Type value) { m_Value.SetFloat(value); } // src: public Source SDK entityoutput.h
    void Set(Type value, CEntityInstance* pActivator, CEntityInstance* pCaller) {
        m_Value.SetFloat(value);
        FireOutputInternal(pActivator, pCaller, &m_Value, 0.0f);
    }
};

// An output that passes a whole variant on (Source COutputVariant).
template <>
class CEntityOutputTemplate<CVariantBase<>> : public CEntityIOOutput {
public:
    void Set(const CVariantBase<>& value, CEntityInstance* pActivator, CEntityInstance* pCaller) {
        value.AssignTo(&m_Value);
        FireOutputInternal(pActivator, pCaller, &m_Value, 0.0f);
    }
};

// The entity system's deferred delete (UTIL_Remove's body: queue the entity for destruction). Name unknown.
void FUN_00b2b7e0(CGameEntitySystem* pEntitySystem, CEntityInstance* pEntity); // src: server.dll:0xb2b7e0
