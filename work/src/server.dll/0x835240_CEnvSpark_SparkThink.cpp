// src: RTTI (.?AVCEnvSpark@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_spark.h);
//      public Source SDK game/server/env_spark.cpp CEnvSpark::SparkThink;
//      calls Entity_SetNextThink (server.dll:0x3a5ac0), AngleVectors (server.dll:0xb88db0),
//            DoSpark (server.dll:0x834580), CEntityIOOutput::FireOutputInternal (server.dll:0xb34c20),
//            CPVSFilter::CPVSFilter (server.dll:0x7a8d90), CTempEntsSystem::GlowSprite (slot 15).
// Reconstructed Source 2 server CEnvSpark::SparkThink (server.dll:0x835240, 660 B).
// Note: free function taking CEnvSpark* because blocked work/include/source2/server_env_spark.h
// declares `static void SparkThink()` for the function-pointer reference in CEnvSpark::Spawn.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/server_effects.h"
#include "source2/server_env_spark.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"
#include "source2/vstdlib_random.h"
#include "source2/entity_io_output.h"

void AngleVectors(const QAngle& angles, Vector* forward, Vector* right = nullptr, Vector* up = nullptr); // src: server.dll:0xb88db0
void DoSpark(CBaseEntity* pEnt, const Vector& location, int nType, int nMagnitude, int nTrailLength, bool bPlaySound, const Vector& vecDir); // src: server.dll:0x834580

enum {
    SF_SPARK_GLOW = 0x080,
    SF_SPARK_SILENT = 0x100,
    SF_SPARK_DIRECTIONAL = 0x200,
};

// server.dll:0x835240 (660 B)
void CEnvSpark_SparkThink(CEnvSpark* pSpark) {
    Entity_SetNextThink(
        pSpark,
        static_cast<float>(CurTime() + random->RandomFloat(0.0f, pSpark->m_flDelay) + 0.1),
        ThinkContextToken(0));

    Vector vecDir = vec3_origin;
    if ((pSpark->m_spawnflags & SF_SPARK_DIRECTIONAL) != 0) {
        AngleVectors(pSpark->m_pGameSceneNode->GetAbsAngles(), &vecDir);
    }

    DoSpark(pSpark,
            pSpark->WorldSpaceCenter(),
            pSpark->m_nType,
            pSpark->m_nMagnitude,
            pSpark->m_nTrailLength,
            (pSpark->m_spawnflags & SF_SPARK_SILENT) == 0,
            vecDir);

    pSpark->m_OnSpark.FireOutput(pSpark, pSpark);

    if ((pSpark->m_spawnflags & SF_SPARK_GLOW) != 0) {
        CPVSFilter filter(pSpark->m_pGameSceneNode->GetAbsOrigin());
        te->GlowSprite(filter, 0.0f, &pSpark->m_pGameSceneNode->GetAbsOrigin(), 0.2f, 1.5f, 25);
    }
}
