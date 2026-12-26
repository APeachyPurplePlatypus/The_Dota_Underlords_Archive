#pragma once
// src: RTTI (.?AVCEnvSpark@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvSpark 0x478 [5 fields], base CPointEntity 0x440);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n",
//           "Attempted to find unknown particle system \"%s\"\n",
//           "particles/generic_fx/fx_electricspark.vpcf",
//           "particles/generic_fx/fx_metalspark.vpcf",
//           "particles/generic_fx/fx_sparks.vpcf");
//      imp (tier0.dll!Warning, tier0.dll!V_GetFileExtension);
//      reads server_entities.h read-only.
// Standalone Source 2 server CEnvSpark header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);

class IEnvSparkResourceManifest {
public:
    virtual void Rm0();
    virtual void Rm1();
    virtual void AddResource(const char* pszPath); // slot 2 (+0x10)
    virtual void Rm3();
    virtual void Rm4();
    virtual bool IsPrecacheDisabled();             // slot 5 (+0x28)
};

class IEnvSparkResourceSystem {
public:
    virtual void Rs0();

    IEnvSparkResourceManifest* m_pDefaultManifest; // +0x08
};
static_assert(offsetof(IEnvSparkResourceSystem, m_pDefaultManifest) == 0x08, "m_pDefaultManifest");

struct CEnvSparkPrecacheContext {
    const char* m_pszEntityName;              // +0x00
    CEntityKeyValues* m_pKeyValues;           // +0x08
    IEnvSparkResourceManifest* m_pManifest;   // +0x10
};
static_assert(offsetof(CEnvSparkPrecacheContext, m_pManifest) == 0x10, "m_pManifest");

class IEnvSparkRandomStream {
public:
    virtual void Rnd0();
    virtual float RandomFloat(float flMin, float flMax); // slot 1 (+0x08)
};

extern IEnvSparkResourceSystem* g_pEnvSparkResourceSystem; // src: server.dll:0x12538a0
extern IEnvSparkRandomStream* g_pEnvSparkRandomStream;     // src: server.dll:0x11a6f38

struct CEnvSparkThinkToken {
    uint32_t m_nHashCode;
};
static_assert(sizeof(CEnvSparkThinkToken) == 4, "CEnvSparkThinkToken size");

void Server_EntityKeyValuesRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390
void Server_EnvSparkSetThink(CBaseEntity* pSelf, void (*pfnThink)(), float flNextThink, CEnvSparkThinkToken nContextHash, void* pCtx); // src: server.dll:0x3a5850
void Server_EnvSparkSetNextThink(CBaseEntity* pSelf, float flThinkTime, CEnvSparkThinkToken nContextHash); // src: server.dll:0x3a5ac0
void Server_EntityInstanceBasePrecache(CEntityInstance* pSelf, CEnvSparkPrecacheContext* pContext); // src: server.dll:0xb19690

// ---- CEnvSpark (schema server.dll.json: sizeof 0x478, 5 fields, base CPointEntity 0x440) ----
class CEnvSpark : public CPointEntity {
public:
    void Spawn(CEntityKeyValues* pKeyValues);              // server.dll:0x834f40 (388 B)
    void Precache(CEnvSparkPrecacheContext* pContext);     // server.dll:0x8350d0 (368 B)
    static void SparkThink();                              // src: server.dll:0x835240

    float m_flDelay;          // +0x440
    int32_t m_nMagnitude;     // +0x444
    int32_t m_nTrailLength;   // +0x448
    int32_t m_nType;          // +0x44c
    CEntityOutput m_OnSpark;  // +0x450
};
static_assert(offsetof(CEnvSpark, m_flDelay) == 0x440, "CEnvSpark::m_flDelay");
static_assert(offsetof(CEnvSpark, m_nType) == 0x44c, "CEnvSpark::m_nType");
static_assert(offsetof(CEnvSpark, m_OnSpark) == 0x450, "CEnvSpark::m_OnSpark");
static_assert(sizeof(CEnvSpark) == 0x478, "CEnvSpark size");
