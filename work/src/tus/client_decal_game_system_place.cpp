// Link-time (/GL) group: CDecalGameSystem::OnPlaceDecal with its helper client.dll:0x83f420, whose object argument the link drops.
// Real neighbour, does not match yet: client.dll:0x83f420 (527 B). Its body is the one below, but the shipped link expands CUtlHash::Insert in it
// and ours keeps the call. It has no row.
// src: RTTI .?AVCDecalGameSystem@@; the handler of PlaceDecalEvent_t that client.dll:0x83dd20 registers
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_decal_game_system.h"
#include "source2/client_decal_info.h"
#include "source2/client_entities.h"
#include "source2/decal_emitter_system.h"

extern int LOG_DECALS; // src: client.dll:0x115c558 guess: name

// The time inside the simulation, or the one between two ticks outside of it. guess: name
static inline float CurrentTime() {
    CGlobalVarsClient* pGlobals = g_pClientGlobalVars;
    if (pGlobals)
        return pGlobals->m_bInitialized ? pGlobals->m_flCurTime : pGlobals->m_flInterpolatedFrameTime;
    return 0.0f;
}

// client.dll:0x83f420 (527 B, does not match yet)
SkeletonInstanceDecals_t& CDecalGameSystem::FindOrAddSkeletonInstanceDecals(uint32_t nEntityHandleIndex, uint32_t nSkeletonInstanceHash,
                                                                           CSkeletonInstanceDecalHash& hash) {
    SkeletonInstanceDecals_t key(nEntityHandleIndex, nSkeletonInstanceHash);
    UtlHashHandle_t h = hash.Find(key);
    if (h == hash.InvalidHandle())
        h = hash.Insert(key);
    return hash[h];
}

// client.dll:0x83ec90 (391 B)
bool CDecalGameSystem::OnPlaceDecal(const PlaceDecalEvent_t& msg) {
    if (!m_bLoadedMappings) {
        m_bLoadedMappings = true;
        decalsystem->PrecacheAll();
        if (m_DecalMaterialMapping.Count() == 0 && LoggingSystem_IsChannelEnabled(LOG_DECALS, LS_ASSERT))
            LoggingSystem_Log(LOG_DECALS, LS_ASSERT, "unable to load S1 to S2 decal mappings\n");
    }

    float flTime = CurrentTime();
    if (msg.entityhandleindex() == 0xffffffff) {
        if (CDecalInfo* pDecal = CreateDecal(msg, flTime, true))
            m_WorldDecals.AddToTail(pDecal);
    } else if (msg.boneindex() < 0) {
        if (CDecalInfo* pDecal = CreateDecal(msg, flTime, false))
            FindOrAddSkeletonInstanceDecals(msg.entityhandleindex(), msg.skeletoninstancehash(), m_UnskinnedDecals).m_Decals.AddToTail(pDecal);
    } else {
        if (CDecalInfo* pDecal = CreateDecal(msg, flTime, false))
            FindOrAddSkeletonInstanceDecals(msg.entityhandleindex(), msg.skeletoninstancehash(), m_BoneDecals).m_Decals.AddToTail(pDecal);
    }
    return true;
}
