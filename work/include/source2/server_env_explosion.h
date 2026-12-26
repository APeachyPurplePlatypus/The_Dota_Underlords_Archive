#pragma once
// src: RTTI (.?AVCEnvExplosion@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvExplosion 0x688 [12 fields], base CModelPointEntity 0x638);
//      str ("    magnitude: %i");
//      imp (tier0.dll!V_snprintf);
//      reads server_model_point_entity.h read-only.
// Standalone Source 2 server CEnvExplosion header.

#include <stddef.h>
#include <stdint.h>

#include "server_model_point_entity.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

struct CEnvExplosionDebugOverlay {
    void AddEntityText(
        CBaseEntity* pEntity,
        int32_t nLineOffset,
        const char* pszText,
        double flDuration,
        int32_t r,
        int32_t g,
        int32_t b,
        int32_t a); // src: server.dll:0x711620
};

extern CEnvExplosionDebugOverlay* g_pEnvExplosionDebugOverlay; // src: server.dll:0x12b36a0

int32_t Server_EnvExplosionBaseDrawDebugText(CBaseEntity* pSelf, uint64_t nDebugBits, uint32_t nFlags); // src: server.dll:0x3a6f00

// ---- CEnvExplosion (schema server.dll.json: sizeof 0x688, 12 fields, base CModelPointEntity 0x638) ----
class CEnvExplosion : public CModelPointEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nDebugBits, uint32_t nFlags);   // server.dll:0x837710 (172 B)
    void Precache(struct CEntityPrecacheContext* pContext); // server.dll:0x8365e0 (313 B, slot 5)
    void Spawn(CEntityKeyValues* pKeyValues); // server.dll:0x836720 (384 B, slot 7)
    void Activate(int32_t nActivateType);                                 // server.dll:0x8368a0 (211 B), vtable slot 9

    int32_t m_iMagnitude;                // +0x638
    int32_t m_iRadiusOverride;           // +0x63c
    uint32_t m_spriteScale;              // +0x640
    float m_flDamageForce;               // +0x644
    CBaseHandle m_hInflictor;            // +0x648
    int32_t m_iCustomDamageType;         // +0x64c
    int32_t m_nExplosionType;            // +0x650 guess: name; index into the type names, set by Spawn
    uint32_t m_nExplosionTypeRest;       // +0x654
    CUtlSymbolLarge m_iszExplosionType;  // +0x658
    CUtlSymbolLarge m_iszCustomEffectName; // +0x660
    CUtlSymbolLarge m_iszCustomSoundName;// +0x668
    CUtlSymbolLarge m_iClassIgnore;      // +0x670
    const char* m_iszEntityIgnoreName;   // +0x678
    CBaseHandle m_hEntityIgnore;         // +0x680
    uint32_t m_nEntityIgnoreRest;        // +0x684
};
static_assert(offsetof(CEnvExplosion, m_iMagnitude) == 0x638, "CEnvExplosion::m_iMagnitude");
static_assert(offsetof(CEnvExplosion, m_iszEntityIgnoreName) == 0x678, "CEnvExplosion::m_iszEntityIgnoreName");
static_assert(offsetof(CEnvExplosion, m_hEntityIgnore) == 0x680, "CEnvExplosion::m_hEntityIgnore");
static_assert(sizeof(CEnvExplosion) == 0x688, "CEnvExplosion size");
