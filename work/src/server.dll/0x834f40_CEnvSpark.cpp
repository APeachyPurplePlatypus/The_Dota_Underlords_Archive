// src: RTTI (.?AVCEnvSpark@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_spark.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n",
//           "Attempted to find unknown particle system \"%s\"\n",
//           "particles/generic_fx/fx_electricspark.vpcf",
//           "particles/generic_fx/fx_metalspark.vpcf",
//           "particles/generic_fx/fx_sparks.vpcf");
//      imp (tier0.dll!Warning, tier0.dll!V_GetFileExtension);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvSpark methods (2 RVAs / 756 B):
//   Spawn (0x834f40, 388 B), Precache (0x8350d0, 368 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_spark.h"

static inline float EnvSpark_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

static inline void EnvSpark_PrecacheParticleSystem(CEnvSparkPrecacheContext* pContext, const char* pszPath) {
    IEnvSparkResourceManifest* pManifest = pContext->m_pManifest;
    if (!pManifest) {
        pManifest = g_pEnvSparkResourceSystem->m_pDefaultManifest;
    }
    if (!pManifest->IsPrecacheDisabled()) {
        if (!V_GetFileExtension(pszPath) && !V_GetFileExtension(pszPath)) {
            Warning("Attempted to find unknown particle system \"%s\"\n", pszPath);
        } else {
            pManifest->AddResource(pszPath);
        }
    }
}

// server.dll:0x834f40 (388 B)
void CEnvSpark::Spawn(CEntityKeyValues* pKeyValues) {
    if (pKeyValues->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_EntityKeyValuesRemoveKey(pKeyValues, 0xb20e433du);
    }
    if (pKeyValues->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_EntityKeyValuesRemoveKey(pKeyValues, 0x158de25fu);
    }
    CBaseEntity::Spawn(pKeyValues);
    Server_EnvSparkSetThink(this, nullptr, 0.0f, CEnvSparkThinkToken{0u}, nullptr);
    m_pfnUse = nullptr;
    if ((m_spawnflags & 0x40u) != 0) {
        Server_EnvSparkSetThink(this, &CEnvSpark::SparkThink, 0.0f, CEnvSparkThinkToken{0u}, nullptr);
    }
    Server_EnvSparkSetNextThink(
        this,
        static_cast<float>(EnvSpark_GetCurTime() + g_pEnvSparkRandomStream->RandomFloat(0.0f, 1.5f) + 0.1),
        CEnvSparkThinkToken{0u});
    if (m_flDelay < 0.0f) {
        m_flDelay = 0.0f;
    }
}

// server.dll:0x8350d0 (368 B)
void CEnvSpark::Precache(CEnvSparkPrecacheContext* pContext) {
    EnvSpark_PrecacheParticleSystem(pContext, "particles/generic_fx/fx_electricspark.vpcf");
    EnvSpark_PrecacheParticleSystem(pContext, "particles/generic_fx/fx_metalspark.vpcf");
    EnvSpark_PrecacheParticleSystem(pContext, "particles/generic_fx/fx_sparks.vpcf");
    Server_EntityInstanceBasePrecache(this, pContext);
}
