#pragma once
// src: RTTI (.?AVCParticleCreateModifier@@ in server.dll & client.dll);
//      imp:tier0.dll!V_GetFileExtension, imp:tier0.dll!Warning;
//      str "Attempted to find unknown particle system \"%s\"\n" @ server.dll:0xf64ea8;
//      disasm server.dll:0x999e80 / client.dll:0x8e6300 (161 B / 4ch x 2 = 8 open rows, exact-refs).
// Standalone Source 2 CParticleCreateModifier header (zero frozen-header edits, zero ODR).

#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h" // CUtlStringToken

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class IParticlePrecacheTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void PrecacheResource(const char* pszName); // slot 2 (+0x10)
    virtual void v03();
    virtual void v04();
    virtual bool IsPrecacheSuppressed();                // slot 5 (+0x28)
};

struct CParticlePrecacheContext {
    uint8_t m_OpaqueHead[0x10];            // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque precache context prefix before m_pTarget (+0x10)
    IParticlePrecacheTarget* m_pTarget;    // +0x10
};
static_assert(offsetof(CParticlePrecacheContext, m_pTarget) == 0x10, "CParticlePrecacheContext::m_pTarget");

struct CParticleDefaultPrecacheSystem {
    void* m_pReserved00;                   // +0x00
    IParticlePrecacheTarget* m_pDefaultTarget; // +0x08
};
static_assert(offsetof(CParticleDefaultPrecacheSystem, m_pDefaultTarget) == 0x08, "m_pDefaultTarget");

extern CParticleDefaultPrecacheSystem* g_pParticlePrecacheEntitySystem; // server:0x12538a0 / client:0x111b040

class KeyValues;

class CParticleCreateModifier {
public:
    virtual ~CParticleCreateModifier();
    virtual void Parse(); // slot 1, server:0x999f30 / client:0x8e63b0; guess: name, as in server_asset_modifier.h

    void* m_pReserved08;            // +0x08
    const char* m_pszParticle;      // +0x10
    void* m_pReserved18;            // +0x18
    KeyValues* m_pKV;               // +0x20 the definition that Parse reads
    void* m_pReserved28;            // +0x28
    // Members below: names after the keys that Parse reads.
    int32_t m_nSpawnInLoadoutOnly;  // +0x30
    CUtlStringToken m_nCustomType;  // +0x34
    bool m_bSpawnInAlternateLoadoutOnly : 1; // +0x38
    bool m_bIsLoadoutIntroEffect : 1;
    bool m_bFakeParticleSystem : 1;
    bool m_bDestroyImmediately : 1;
    bool m_bHideInShop : 1;

    void Precache(CParticlePrecacheContext* pCtx); // server:0x999e80 / client:0x8e6300 (161 B, 4ch)
};
static_assert(offsetof(CParticleCreateModifier, m_pszParticle) == 0x10, "m_pszParticle");
static_assert(offsetof(CParticleCreateModifier, m_nCustomType) == 0x34, "m_nCustomType");
static_assert(sizeof(CParticleCreateModifier) == 0x40, "CParticleCreateModifier size");
