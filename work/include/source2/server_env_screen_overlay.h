#pragma once
// src: RTTI (.?AVCEnvScreenOverlay@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvScreenOverlay 0x4c8 [5 fields], base CPointEntity 0x440);
//      str ("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CEnvScreenOverlay header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

namespace EnvScreenOverlayDetail {

class IMaterialPrecacher {
public:
    virtual void Mp00();
    virtual void Mp01();
    virtual void PrecacheMaterial(const char* pszPath); // slot 2 (+0x10)
};

struct CEntityPrecacheContext {
    void* m_pOwner;                    // +0x00
    void* m_pSpawnGroup;               // +0x08
    IMaterialPrecacher* m_pPrecacher;  // +0x10
};

class CEntitySystemPrecacheHost {
public:
    virtual ~CEntitySystemPrecacheHost();     // +0x00
    IMaterialPrecacher* m_pDefaultPrecacher;  // +0x08
};

extern CEntitySystemPrecacheHost* g_pOverlayEntitySystem; // src: server.dll:0x12538a0

void BaseEntityPrecache(CBaseEntity* pSelf, CEntityPrecacheContext* pContext); // src: server.dll:0xb19690

} // namespace EnvScreenOverlayDetail

// ---- CEnvScreenOverlay (schema server.dll.json: sizeof 0x4c8, 5 fields, base CPointEntity 0x440) ----
class CEnvScreenOverlay : public CPointEntity {
public:
    void Precache(EnvScreenOverlayDetail::CEntityPrecacheContext* pContext); // server.dll:0x828350 (156 B)

    CUtlSymbolLarge m_iszOverlayNames[10]; // +0x440..+0x490
    float m_flOverlayTimes[10];            // +0x490..+0x4b8
    float m_flStartTime;                   // +0x4b8
    int32_t m_iDesiredOverlay;             // +0x4bc
    bool m_bIsActive;                      // +0x4c0
};
static_assert(offsetof(CEnvScreenOverlay, m_iszOverlayNames) == 0x440, "m_iszOverlayNames");
static_assert(offsetof(CEnvScreenOverlay, m_flOverlayTimes) == 0x490, "m_flOverlayTimes");
static_assert(offsetof(CEnvScreenOverlay, m_flStartTime) == 0x4b8, "m_flStartTime");
static_assert(offsetof(CEnvScreenOverlay, m_iDesiredOverlay) == 0x4bc, "m_iDesiredOverlay");
static_assert(offsetof(CEnvScreenOverlay, m_bIsActive) == 0x4c0, "m_bIsActive");
static_assert(sizeof(CEnvScreenOverlay) == 0x4c8, "CEnvScreenOverlay size");
