#pragma once
// src: RTTI (.?AVCWeatherEffectModifier@@, .?AVCAdditionalWearableModifier@@, .?AVCPetModifier@@);
//      str `"dynamic_weather"`, `"spawn_in_loadout_only"`;
//      disasm server.dll:0x9d96c0 (42 B) / 0x9d9590 (42 B) / 0x99a2b0 (83 B),
//      client.dll:0x8da670 / 0x8db460 / 0x8e67c0.
// Source 2 Econ item visual modifier shared header.

#include <stddef.h>
#include <stdint.h>

struct CEconModifierKeyValues {
    int GetInt(const char* pszKey, int nDefault);
};

class CWeatherEffectModifier {
public:
    virtual ~CWeatherEffectModifier();
    uint8_t m_OpaquePrefix[0x18];   // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque CEconItemModifier base fields before m_pKV (+0x20)
    CEconModifierKeyValues* m_pKV;  // +0x20
    uint64_t m_nReserved28;         // +0x28
    bool m_bDynamicWeather;         // +0x30

    virtual void Parse();
};
static_assert(offsetof(CWeatherEffectModifier, m_pKV) == 0x20, "CWeatherEffectModifier::m_pKV");
static_assert(offsetof(CWeatherEffectModifier, m_bDynamicWeather) == 0x30, "CWeatherEffectModifier::m_bDynamicWeather");

class CAdditionalWearableModifier {
public:
    virtual ~CAdditionalWearableModifier();
    uint8_t m_OpaquePrefix[0x18];   // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque CEconItemModifier base fields before m_pKV (+0x20)
    CEconModifierKeyValues* m_pKV;  // +0x20
    uint64_t m_nReserved28;         // +0x28
    bool m_bSpawnInLoadoutOnly;     // +0x30

    virtual void Parse();
};
static_assert(offsetof(CAdditionalWearableModifier, m_pKV) == 0x20, "CAdditionalWearableModifier::m_pKV");
static_assert(offsetof(CAdditionalWearableModifier, m_bSpawnInLoadoutOnly) == 0x30, "CAdditionalWearableModifier::m_bSpawnInLoadoutOnly");

extern void PrecacheModifierResource(const char* pszName, void* pTarget);

struct CPetPrecacheContext {
    uint8_t m_OpaqueHeader[0x10];   // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque precache context header before m_pTarget (+0x10)
    void* m_pTarget;                // +0x10
    bool m_bSkip;                   // +0x18
};
static_assert(offsetof(CPetPrecacheContext, m_pTarget) == 0x10, "CPetPrecacheContext::m_pTarget");
static_assert(offsetof(CPetPrecacheContext, m_bSkip) == 0x18, "CPetPrecacheContext::m_bSkip");

class CPetModifier {
public:
    virtual ~CPetModifier();
    const char* m_pszModel;         // +0x08
    uint8_t m_OpaqueMid[0x20];      // +0x10..+0x30 // RULE-EXCEPTION: filler-member, opaque CPetModifier fields before m_pszExtra (+0x30)
    const char* m_pszExtra;         // +0x30

    virtual void Precache(CPetPrecacheContext* pCtx);
};
static_assert(offsetof(CPetModifier, m_pszModel) == 0x08, "CPetModifier::m_pszModel");
static_assert(offsetof(CPetModifier, m_pszExtra) == 0x30, "CPetModifier::m_pszExtra");
