#pragma once
// src: RTTI (.?AVCTerrainParticleEffectModifier@@ in server.dll, COL off=0x0);
//      str ("Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning).
// Standalone Source 2 server CTerrainParticleEffectModifier header.

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

namespace TerrainParticleModifierDetail {

class IParticlePrecacher {
public:
    virtual void Pp00();
    virtual void Pp01();
    virtual void PrecacheParticleSystem(const char* pszPath); // slot 2 (+0x10)
    virtual void Pp03();
    virtual void Pp04();
    virtual bool IsPrecacheSkipped();                         // slot 5 (+0x28)
};

struct CTerrainPrecacheContext {
    void* m_pOwner;                    // +0x00
    void* m_pSpawnGroup;               // +0x08
    IParticlePrecacher* m_pPrecacher;  // +0x10
};

class CTerrainEntitySystemHost {
public:
    virtual ~CTerrainEntitySystemHost();
    IParticlePrecacher* m_pDefaultPrecacher; // +0x08
};

extern CTerrainEntitySystemHost* g_pTerrainEntitySystem; // src: server.dll:0x12538a0

} // namespace TerrainParticleModifierDetail

// ---- CTerrainParticleEffectModifier ----
class CTerrainParticleEffectModifier {
public:
    virtual ~CTerrainParticleEffectModifier();
    void Precache(TerrainParticleModifierDetail::CTerrainPrecacheContext* pContext); // server.dll:0x999df0 (139 B)

    void* m_pOwner;              // +0x08
    const char* m_pszParticle;   // +0x10
};
static_assert(offsetof(CTerrainParticleEffectModifier, m_pszParticle) == 0x10, "m_pszParticle");
