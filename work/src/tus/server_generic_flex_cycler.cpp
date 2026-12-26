// The think functions of the test modes of CGenericFlexCycler (entity "cycler_flex").
// src: schema and RTTI of the class; the table of test mode names server.dll:0xf1ba00
#define GAME_DLL
#include "../../include/source2/networkvar.h"
#include "../../include/source2/server_generic_flex_cycler.h"
#include "../../include/source2/networkvar_plain_member.h"
#include "../../include/source2/server_entity_component.h"
#include "../../include/source2/server_curtime.h"
#include "include/server_gpglobals.h"
#include "../../include/source2/server_entity_think.h"

// src: hashes of "TestModeThink" (inferred: all test functions share it) and "TickBoneTransformThink" (guess, found by a word search)
enum : uint32_t {
    TEST_THINK_CONTEXT = 0x266253ae,
    PROCEDURAL_BONES_THINK_CONTEXT = 0x7eaefce4,
};

inline CSkeletonInstance* GetSkeleton(CBaseEntity* pEntity) { // guess: name
    return static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
}

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_flSimulationTime)

// public Source SDK CBaseEntity::SetSimulationTime. In a single player game an entity that is simulated every tick has no time.
inline void SetSimulationTime(CBaseEntity* pEntity, float flSimulationTime) {
    if (gpGlobals && gpGlobals->m_nMaxClients == 1 && pEntity->m_bSimulatedEveryTick)
        flSimulationTime = 0.0f;
    SetNetworkVar<CBaseEntity_NetworkVar_m_flSimulationTime>(pEntity->m_flSimulationTime, flSimulationTime);
}

// server.dll:0x78d920 (202 B)
void CSkeletonInstance::SetBoneTransformOverride(IBoneTransformOverride* pOverride) {
    if (m_pBoneTransformOverride == pOverride)
        return;

    m_pBoneTransformOverride = pOverride;
    SetSimulationTime(static_cast<CBaseEntity*>(m_pOwner), CurTime());
    InvalidateRecursive(0x80);
}

// server.dll:0x83e870 (200 B)
void CGenericFlexCycler::ModelScaleThink() {
    float flPhase = fmodf(m_nTestIndex * (1.0f / 60.0f), 2.0f);
    if (flPhase >= 1.0f)
        flPhase = 2.0f - flPhase;

    SetModelScale(flPhase * 1.5f + 0.25f);
    ++m_nTestIndex;
    Entity_SetNextThink(this, CurTime() + gpGlobals->m_flTickInterval, ThinkContextToken(TEST_THINK_CONTEXT));
}

// server.dll:0x83e940 (593 B)
void CGenericFlexCycler::ProceduralBonesThink() {
    if (m_nTestIndex & 1) {
        GetSkeleton(this)->SetBoneTransformOverride(nullptr);
        Entity_SetThink(this, nullptr, 0.0f, ThinkContextToken(PROCEDURAL_BONES_THINK_CONTEXT), nullptr);
    } else {
        SetSimulationTime(this, CurTime());
        Entity_SetThink(this, static_cast<BASEPTR>(&CGenericFlexCycler::UseProceduralBonesThink), CurTime() + gpGlobals->m_flTickInterval,
                        ThinkContextToken(PROCEDURAL_BONES_THINK_CONTEXT), nullptr);
    }

    ++m_nTestIndex;
    Entity_SetNextThink(this, CurTime() + 0.5f, ThinkContextToken(TEST_THINK_CONTEXT));
}

// Matches as an object (server.dll/0x83eba0_CGenericFlexCycler_UseProceduralBonesThink.cpp on main); this link expands SetBoneTransformOverride in it. It stands here because it
// is the shipped caller that passes an object; the other one passes null.
// server.dll:0x83eba0 (217 B)
void CGenericFlexCycler::UseProceduralBonesThink() {
    m_flLastSimTime = CurTime();
    GetSkeleton(this)->SetBoneTransformOverride(this);
    m_pGameSceneNode->InvalidateRecursive(0x80);
    Entity_SetNextThink(this, CurTime() + gpGlobals->m_flTickInterval, ThinkContextToken(PROCEDURAL_BONES_THINK_CONTEXT));
}
