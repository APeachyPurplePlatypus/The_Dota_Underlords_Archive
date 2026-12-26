#pragma once
// src: RTTI (.?AVCEnvScreenEffect@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvScreenEffect 0x448 [2 fields], base CPointEntity 0x440);
//      str ("materials/effects/stun", "materials/effects/introblur",
//           "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CEnvScreenEffect header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class IEnvEffectResourcePrecacher {
public:
    virtual void PreSlot0();
    virtual void PreSlot1();
    virtual void PrecacheMaterial(const char* pszPath); // slot 2 (+0x10)
};

struct CResourceSystemDefaultPrecacher {
    void* m_pReserved00;                                  // +0x00
    IEnvEffectResourcePrecacher* m_pDefaultPrecacher;     // +0x08
};
extern CResourceSystemDefaultPrecacher* g_pResourceSystemPrecacher; // src: server.dll:0x12538a0

struct CEnvEffectPrecacheContext {
    void* m_pKV;                                          // +0x00
    void* m_pReserved08;                                  // +0x08
    IEnvEffectResourcePrecacher* m_pPrecacher;            // +0x10
};

void Server_EntityInstancePrecache(CEntityInstance* pSelf, CEnvEffectPrecacheContext* pContext); // src: server.dll:0xb19690

// ---- CEnvScreenEffect (schema server.dll.json: sizeof 0x448, 2 fields, base CPointEntity) ----
class CEnvScreenEffect : public CPointEntity {
public:
    void Precache(CEnvEffectPrecacheContext* pContext); // server.dll:0x828a00 (177 B)

    float m_flDuration; // +0x440
    int32_t m_nType;    // +0x444
};
static_assert(offsetof(CEnvScreenEffect, m_flDuration) == 0x440, "CEnvScreenEffect::m_flDuration");
static_assert(offsetof(CEnvScreenEffect, m_nType) == 0x444, "CEnvScreenEffect::m_nType");
static_assert(sizeof(CEnvScreenEffect) == 0x448, "CEnvScreenEffect size");
