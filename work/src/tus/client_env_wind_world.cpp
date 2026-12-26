// Link-time (/GL) group: the wind of an entity, handed to the world renderer.
// src: RTTI .?AVC_EnvWind@@ (slots 10 and 126), .?AVC_EnvWindClientside@@; public SDK game/shared/envwind_shared.cpp for the wind itself.
#include "source2/client_env_wind.h"
#include "source2/client_scene_world_lookup.h"
#include "source2/client_think_list.h"
#include "source2/interfaces/iworldrenderermgr.h"
#include "source2/mathlib/vector_inlines.h"

// client.dll:0x8c0b80 (473 B)
void C_EnvWind::ClientThink() {
    float flTime = ReadClientCurTime();
    float flNextThink = m_EnvWindShared.WindThink(flTime);
    g_ClientThinkList.SetNextClientThink(GetEntityHandle(), CUtlStringToken(), &EnvWind_ClientThinkThunk, flNextThink);
    const Vector& vecWind = m_EnvWindShared.m_currentWindVector;
    float flSpeed = vecWind.Length();
    g_pWorldRendererMgr->SetWorldWind(GetSceneWorldForGroup(m_worldGroupId), flSpeed == 0.0f ? vec3_origin : vecWind / flSpeed, flSpeed, flTime, false);
}

// client.dll:0x8c0d60 (136 B)
void C_EnvWind::UpdateOnRemove() {
    EnvWind_BaseEntityUpdateOnRemove(this);
    g_pWorldRendererMgr->ClearWorldWind(GetSceneWorldForGroup(m_worldGroupId));
}

extern void EnvWind_EntityInstanceSpawn(CEntityInstance* pEntity, CEntityKeyValues* pKV); // src: client.dll:0xa69540
extern void EntityThinkSet(C_BaseEntity* pEntity, void (*pfnThink)(C_EnvWindClientside* pWind), float flNextThinkTime, CUtlStringToken context, void* pUnk); // src: client.dll:0x25ba60 (public SDK ThinkSet)
extern void EntitySetNextThink(C_BaseEntity* pEntity, float flNextThinkTime, CUtlStringToken context); // src: client.dll:0x25bd40 (public SDK SetNextThink)

// client.dll:0x8c0fe0 (441 B)
void C_EnvWindClientside::WindThink(C_EnvWindClientside* pWind) {
    float flTime = ReadClientCurTime();
    EntitySetNextThink(pWind, pWind->m_EnvWindShared.WindThink(flTime), CUtlStringToken());
    const Vector& vecWind = pWind->m_EnvWindShared.m_currentWindVector;
    float flSpeed = vecWind.Length();
    g_pWorldRendererMgr->SetWorldWind(GetSceneWorldForGroup(pWind->m_worldGroupId), flSpeed == 0.0f ? vec3_origin : vecWind / flSpeed, flSpeed, flTime, false);
}

enum { EF_NODRAW = 0x020 }; // public Source SDK const.h

// public Source SDK mathlib.h
static inline float anglemod(float flAngle) {
    return (360.0f / 65536) * (static_cast<int>(flAngle * (65536.0f / 360.0f)) & 65535);
}

template <class T>
static inline void SetNetworked(T& member, const T& value) {
    if (member != value)
        member = value;
}

// public Source SDK CBaseEntity::GetLocalAngles
static inline const QAngle& LocalAnglesOf(const C_BaseEntity* pEntity) { return pEntity->m_pGameSceneNode->m_angRotation; }

static inline int EntityIndexOf(C_BaseEntity* pEntity) {
    int nIndex;
    pEntity->QueryEntityIndex(&nIndex);
    return nIndex;
}

// client.dll:0x8c0e00 (467 B)
void C_EnvWindClientside::SpawnFromKeyValues(CEntityKeyValues* pKV) {
    EnvWind_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
    AddEffects(EF_NODRAW);
    SetNetworked(m_EnvWindShared.m_iInitialWindDir, static_cast<uint16_t>(anglemod(m_EnvWindShared.m_iInitialWindDir)));
    m_EnvWindShared.Init(EntityIndexOf(this), 0, ReadClientCurTime(), static_cast<int>(LocalAnglesOf(this).y), 0.0f);
    SetNetworked(m_EnvWindShared.m_location, m_pGameSceneNode->GetAbsOrigin());
    EntityThinkSet(this, &C_EnvWindClientside::WindThink, 0.0f, CUtlStringToken(), nullptr);
    EntitySetNextThink(this, ReadClientCurTime(), CUtlStringToken());
}
