// src: RTTI .?AVC_EnvLightProbeVolume@@, .?AVC_EnvCombinedLightProbeVolume@@, .?AVC_EnvCubemap@@: slot 116 of the three entities
// Recorded from this file: the three closures handed to QueueUpdate (client.dll:0x282370, 0x282440, 0x282520).
// The three entity functions themselves have no row: linked with /GL every instruction agrees, but they store the vtable of the closure
// type, whose RTTI name holds a compiler hash of the original source text. The copies of the closures (0x2823d0, 0x2824a0, 0x2825d0)
// store the same vtables.
#include "source2/client_env_light_probe_volume.h"
#include "source2/client_lightprobe.h"
#include "source2/client_scene_world_lookup.h"
#include "source2/interfaces/iscenesystem.h"
#include "source2/mathlib_types.h"

extern void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix); // src: client.dll:0xad5770

// client.dll:0x276300 (493 B)
bool C_EnvLightProbeVolume::v116(int) {
    if (!m_pSceneLightProbeObject || m_bMoveable || m_bDirty) {
        ISceneWorld* pWorld = GetSceneWorldForGroup(m_worldGroupId);
        matrix3x4_t transform;
        AngleMatrix(m_pGameSceneNode->GetAbsAngles(), m_pGameSceneNode->GetAbsOrigin(), transform);
        auto& pLightProbeObject = m_pSceneLightProbeObject;
        g_pSceneSystem->QueueUpdate([&pLightProbeObject, this, pWorld, transform]() {
            if (!pLightProbeObject)
                pLightProbeObject = g_pSceneSystem->CreateLightProbeVolume(pWorld);
            UpdateLightProbeObject(pLightProbeObject, transform, m_bEnabled);
        });
        m_bDirty = false;
    }
    return true;
}

// client.dll:0x266020 (514 B)
bool C_EnvCombinedLightProbeVolume::v116(int) {
    if (!m_pSceneCubemapObj || !m_pSceneLightProbeObj || m_bMoveable || m_bDirty) {
        ISceneWorld* pWorld = GetSceneWorldForGroup(m_worldGroupId);
        matrix3x4_t transform;
        AngleMatrix(m_pGameSceneNode->GetAbsAngles(), m_pGameSceneNode->GetAbsOrigin(), transform);
        auto& pLightProbeObject = m_pSceneLightProbeObj;
        auto& pCubemapObject = m_pSceneCubemapObj;
        g_pSceneSystem->QueueUpdate([&pLightProbeObject, this, pWorld, transform, &pCubemapObject]() {
            if (!pLightProbeObject)
                pLightProbeObject = g_pSceneSystem->CreateLightProbeVolume(pWorld);
            UpdateLightProbeObject(pLightProbeObject, transform, m_bEnabled);
            if (!pCubemapObject)
                pCubemapObject = static_cast<CSceneObject*>(CreateCubemapInternal(pWorld));
            UpdateCubemapObject(pCubemapObject, transform, m_bEnabled);
        });
        m_bDirty = false;
    }
    return true;
}

// client.dll:0x26b680 (471 B)
bool C_EnvCubemap::v116(int) {
    if (!m_pSceneCubemapObj || m_bMoveable) {
        ISceneWorld* pWorld = GetSceneWorldForGroup(m_worldGroupId);
        matrix3x4_t transform;
        AngleMatrix(m_pGameSceneNode->GetAbsAngles(), m_pGameSceneNode->GetAbsOrigin(), transform);
        auto& pCubemapObject = m_pSceneCubemapObj;
        g_pSceneSystem->QueueUpdate([&pCubemapObject, this, pWorld, transform]() {
            if (!pCubemapObject)
                pCubemapObject = static_cast<CSceneObject*>(CreateCubemapInternal(pWorld));
            UpdateCubemapObject(pCubemapObject, transform, m_bEnabled);
        });
    }
    return true;
}
