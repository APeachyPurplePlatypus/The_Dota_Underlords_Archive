#pragma once
// src: RTTI (.?AVCParticleModifier@@ in client.dll:0x8e6270)
//      imp:tier0.dll!V_GetFileExtension, Warning
//      str "Attempted to find unknown particle system \"%s\"\n" @ 0xe8d3b8
// Canonical Source 2 CParticleModifier header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
__declspec(dllimport) void Warning(const char* pszFmt, ...);
}

class IParticlePrecacheSink {
public:
    virtual void v00();
    virtual void v01();
    virtual void AddParticleResource(const char* pszName); // slot 2 (+0x10)
    virtual void v03();
    virtual void v04();
    virtual bool BIsDisabled(); // slot 5 (+0x28)
};

struct CParticleModPrecacheCtx {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque precache context prefix before m_pSink (+0x10)
    IParticlePrecacheSink* m_pSink; // +0x10
};
static_assert(offsetof(CParticleModPrecacheCtx, m_pSink) == 0x10, "CParticleModPrecacheCtx::m_pSink");

struct CParticleModEntitySystem {
    uint64_t m_nReserved00;         // +0x00
    IParticlePrecacheSink* m_pDefaultSink; // +0x08
};
static_assert(offsetof(CParticleModEntitySystem, m_pDefaultSink) == 0x08, "CParticleModEntitySystem::m_pDefaultSink");

extern CParticleModEntitySystem* g_pParticleModEntitySystem; // src: client.dll:0x111b040

class CParticleModifier {
public:
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque modifier prefix before m_pszParticleName (+0x10)
    const char* m_pszParticleName; // +0x10

    void Precache(CParticleModPrecacheCtx* pCtx); // src: client.dll:0x8e6270
};
static_assert(offsetof(CParticleModifier, m_pszParticleName) == 0x10, "CParticleModifier::m_pszParticleName");
