// src: RTTI .?AVCDecalGameSystem@@; the console commands and the four game event messages name what the functions do.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_decal_game_system.h"
#include "source2/client_decal_debug_visualizer.h"
#include "source2/client_decal_info.h"
#include "source2/interfaces/iengineservicemgr.h"
#include "source2/interfaces/igameeventsystem.h"
#include "source2/interfaces/iscenesystem.h"
#include "source2/tier1/convar.h"

extern INetworkMessageInternal* g_pPlaceDecalEvent;                     // src: client.dll:0x118e850
extern INetworkMessageInternal* g_pClearWorldDecalsEvent;               // src: client.dll:0x118e858
extern INetworkMessageInternal* g_pClearDecalsForSkeletonInstanceEvent; // src: client.dll:0x118e860
extern INetworkMessageInternal* g_pClearEntityDecalsEvent;              // src: client.dll:0x118e868

extern ConVar r_decals;                                                              // src: client.dll:0x11800c0 (m_pParent +0x38)
extern CStrongHandle<InfoForResourceTypeCTextureBase> g_hDecalSystemAttributeTexture1; // src: client.dll:0x115c678 (name guess)

static const uint32_t ALL_DECALS = 0xffffffff;

// client.dll:0x83dd20 (336 B)
void CDecalGameSystem::LoopActivate() {
    g_pGameEventSystem->RegisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const PlaceDecalEvent_t&)>(this, &CDecalGameSystem::OnPlaceDecal).GetAbstractDelegate(), g_pPlaceDecalEvent, 0);
    g_pGameEventSystem->RegisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const CMsgClearDecalsForSkeletonInstanceEvent&)>(this, &CDecalGameSystem::OnClearDecalsForSkeletonInstance).GetAbstractDelegate(),
        g_pClearDecalsForSkeletonInstanceEvent, 0);
    g_pGameEventSystem->RegisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const CMsgClearWorldDecalsEvent&)>(this, &CDecalGameSystem::OnClearWorldDecals).GetAbstractDelegate(), g_pClearWorldDecalsEvent, 0);
    g_pGameEventSystem->RegisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const CMsgClearEntityDecalsEvent&)>(this, &CDecalGameSystem::OnClearEntityDecals).GetAbstractDelegate(), g_pClearEntityDecalsEvent, 0);

    SetMaxDecals(r_decals.GetInt());
    BuildAtlasLayout(g_hDecalSystemAttributeTexture1.m_pBinding);
}

inline void CDecalGameSystem::DestroyRenderObjects() {
    for (int i = 0; i < DECAL_VB_COUNT; i++) {
        if (m_pVertexBuffers[i]) {
            g_pRenderDevice->DestroyVertexBuffer(m_pVertexBuffers[i]);
        }
        g_pSceneSystem->DeleteSceneObject(m_pSceneObjects[i]);
        m_pSceneObjects[i] = nullptr;
        m_nVBSlotsUsed[i] = 0;
    }
    if (m_pIndexBuffer) {
        g_pRenderDevice->DestroyIndexBuffer(m_pIndexBuffer);
    }
}

// client.dll:0x83de70 (526 B)
void CDecalGameSystem::LoopDeactivate() {
    g_pGameEventSystem->UnregisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const PlaceDecalEvent_t&)>(this, &CDecalGameSystem::OnPlaceDecal).GetAbstractDelegate(), g_pPlaceDecalEvent);
    g_pGameEventSystem->UnregisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const CMsgClearDecalsForSkeletonInstanceEvent&)>(this, &CDecalGameSystem::OnClearDecalsForSkeletonInstance).GetAbstractDelegate(),
        g_pClearDecalsForSkeletonInstanceEvent);
    g_pGameEventSystem->UnregisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const CMsgClearWorldDecalsEvent&)>(this, &CDecalGameSystem::OnClearWorldDecals).GetAbstractDelegate(), g_pClearWorldDecalsEvent);
    g_pGameEventSystem->UnregisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const CMsgClearEntityDecalsEvent&)>(this, &CDecalGameSystem::OnClearEntityDecals).GetAbstractDelegate(), g_pClearEntityDecalsEvent);

    if (m_pDebugVisualizer) {
        g_pEngineServiceMgr->GetDebugVisualizerMgr()->RemoveVisualizer(DECAL_DEBUG_VISUALIZER_ID);
        delete m_pDebugVisualizer;
    }
    m_pDebugVisualizer = nullptr;

    ClearDecals(m_WorldDecals, ALL_DECALS);
    ClearUnskinnedDecals(ALL_DECALS);
    ClearBoneDecals(ALL_DECALS);
    DestroyRenderObjects();
}

// client.dll:0x841ab0 (531 B)
void CDecalGameSystem::SetMaxDecals(int nMaxDecals) {
    if (m_VBSlots[DECAL_VB_WORLD].Count() >= nMaxDecals) {
        return;
    }

    ClearDecals(m_WorldDecals, ALL_DECALS);
    ClearUnskinnedDecals(ALL_DECALS);
    ClearBoneDecals(ALL_DECALS);
    DestroyRenderObjects();

    for (int i = 0; i < DECAL_VB_COUNT; i++) {
        m_VBSlots[i].SetCountNonDestructively(nMaxDecals);
        for (int j = 0; j < m_VBSlots[i].Count(); j++) {
            m_VBSlots[i][j] = nullptr;
        }
        m_nVBSearchStart[i] = 0;
    }
    CreateRenderObjects(nMaxDecals);
}

// client.dll:0x83ee20 (27 B)
bool CDecalGameSystem::OnClearDecalsForSkeletonInstance(const CMsgClearDecalsForSkeletonInstanceEvent& msg) {
    ClearDecalsForSkeletonInstance(msg.entityhandleindex(), msg.skeletoninstancehash(), msg.flagstoclear());
    return true;
}

// client.dll:0x83ee40 (27 B)
bool CDecalGameSystem::OnClearWorldDecals(const CMsgClearWorldDecalsEvent& msg) {
    ClearDecals(m_WorldDecals, msg.flagstoclear());
    return true;
}

// client.dll:0x83ee60 (48 B)
bool CDecalGameSystem::OnClearEntityDecals(const CMsgClearEntityDecalsEvent& msg) {
    ClearUnskinnedDecals(msg.flagstoclear());
    ClearBoneDecals(msg.flagstoclear());
    return true;
}

static inline DecalVertexBufferType_t GetVertexBufferType(const PlaceDecalEvent_t& decalEvent) {
    DecalVertexBufferType_t nType = DECAL_VB_WORLD;
    if (decalEvent.translucenthit()) {
        nType = DECAL_VB_TRANSLUCENT;
    } else if (decalEvent.entityhandleindex() != 0xffffffff) {
        nType = DECAL_VB_ENTITY;
    }
    return nType;
}

inline void CDecalGameSystem::FreeVBSlot(CDecalInfo* pDecal) {
    if (pDecal->m_nVBSlot != -1) {
        const DecalVertexBufferType_t nType = GetVertexBufferType(pDecal->m_decalEvent);
        m_VBSlots[nType][pDecal->m_nVBSlot] = nullptr;
        m_nVBSlotsUsed[nType]--;
    }
}

static inline SkeletonInstanceDecals_t* FindSkeletonInstanceDecals(CSkeletonInstanceDecalHash& hash, uint32_t nEntityHandleIndex, uint32_t nSkeletonInstanceHash) {
    SkeletonInstanceDecals_t key(nEntityHandleIndex, nSkeletonInstanceHash);
    UtlHashHandle_t h = hash.Find(key);
    return h != hash.InvalidHandle() ? &hash[h] : nullptr;
}

// client.dll:0x841cd0 (423 B)
void CDecalGameSystem::RemoveUnskinnedDecal(CDecalInfo* pDecal) {
    SkeletonInstanceDecals_t* pDecals = FindSkeletonInstanceDecals(m_UnskinnedDecals, pDecal->m_decalEvent.entityhandleindex(), pDecal->m_decalEvent.skeletoninstancehash());
    if (pDecals) {
        pDecals->m_Decals.RemoveNode(pDecal);
    }
    FreeVBSlot(pDecal);
    delete pDecal;
}

// client.dll:0x841e80 (423 B)
void CDecalGameSystem::RemoveBoneDecal(CDecalInfo* pDecal) {
    SkeletonInstanceDecals_t* pDecals = FindSkeletonInstanceDecals(m_BoneDecals, pDecal->m_decalEvent.entityhandleindex(), pDecal->m_decalEvent.skeletoninstancehash());
    if (pDecals) {
        pDecals->m_Decals.RemoveNode(pDecal);
    }
    FreeVBSlot(pDecal);
    delete pDecal;
}

// client.dll:0x842030 (454 B)
void CDecalGameSystem::AssignVBSlot(CDecalInfo* pDecal, DecalVertexBufferType_t nType) {
    m_nVBSlotsUsed[nType]++;
    const int nSlots = m_VBSlots[nType].Count();
    for (int i = 0; i < nSlots; i++) {
        const int nSlot = (m_nVBSearchStart[nType] + i) % nSlots;
        if (!m_VBSlots[nType][nSlot]) {
            m_nVBSearchStart[nType] = nSlot + 1;
            m_VBSlots[nType][nSlot] = pDecal;
            pDecal->m_nVBSlot = nSlot;
            return;
        }
    }

    const int nSlot = m_nVBSearchStart[nType] % nSlots;
    m_nVBSearchStart[nType] = nSlot + 1;
    CDecalInfo* pOldDecal = m_VBSlots[nType][nSlot];
    if (pOldDecal->m_decalEvent.entityhandleindex() == 0xffffffff) {
        m_WorldDecals.RemoveNode(pOldDecal);
        FreeVBSlot(pOldDecal);
        delete pOldDecal;
    } else if (pOldDecal->m_decalEvent.boneindex() < 0) {
        RemoveUnskinnedDecal(pOldDecal);
    } else {
        RemoveBoneDecal(pOldDecal);
    }
    m_VBSlots[nType][nSlot] = pDecal;
    pDecal->m_nVBSlot = nSlot;
}

// client.dll:0x842200 (281 B)
void CDecalGameSystem::ClearDecals(CDecalList& decals, uint32_t nFlagsToClear) {
    CDecalInfo* pDecal = decals.m_pHead;
    while (pDecal) {
        CDecalInfo* pNext = pDecal->m_pNext;
        if (pDecal->m_decalEvent.flags() & nFlagsToClear) {
            decals.RemoveNode(pDecal);
            FreeVBSlot(pDecal);
            delete pDecal;
        }
        pDecal = pNext;
    }
}

// client.dll:0x842320 (261 B)
void CDecalGameSystem::ClearUnskinnedDecals(uint32_t nFlagsToClear) {
    for (UtlHashHandle_t h = m_UnskinnedDecals.GetFirstHandle(); h != m_UnskinnedDecals.InvalidHandle(); h = m_UnskinnedDecals.GetNextHandle(h)) {
        ClearDecals(m_UnskinnedDecals[h].m_Decals, nFlagsToClear);
    }
}

// client.dll:0x842430 (261 B)
void CDecalGameSystem::ClearBoneDecals(uint32_t nFlagsToClear) {
    for (UtlHashHandle_t h = m_BoneDecals.GetFirstHandle(); h != m_BoneDecals.InvalidHandle(); h = m_BoneDecals.GetNextHandle(h)) {
        ClearDecals(m_BoneDecals[h].m_Decals, nFlagsToClear);
    }
}

// client.dll:0x842bb0 (58 B)
void CDecalGameSystem::ClearAllDecalsCommand(const CCommandContext& context, const CCommand& args) {
    ClearDecals(m_WorldDecals, ALL_DECALS);
    ClearUnskinnedDecals(ALL_DECALS);
    ClearBoneDecals(ALL_DECALS);
}

// client.dll:0x842c10 (37 B)
void CDecalGameSystem::ClearAllEntityDecalsCommand(const CCommandContext& context, const CCommand& args) {
    ClearUnskinnedDecals(ALL_DECALS);
    ClearBoneDecals(ALL_DECALS);
}
