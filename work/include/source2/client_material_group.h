#pragma once
// The material group (skin) of an entity's model: the skeleton keeps its token and passes it on to the render callback.
// src: client.dll:0x12eba0 (out of line), expanded in client.dll:0x7b73a0, 0x876be0, 0x8c24d0, 0x8c3bb0. guess: the names of the helpers.
#include "client_entities.h"
#include "client_render_callbacks.h"

static const uint32_t MATERIAL_GROUP_DEFAULT = 0x3ee2a214; // string token; guess: name, as in server_skeleton_material_group.h

inline void MarkEnabledEntry(void* hRenderCallback) { // guess: name
    RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(hRenderCallback);
    if (pEntry->m_bEnabled)
        g_RenderCallbackManager.MarkChanged(pEntry);
}

inline void OnEntryChanged(RenderCallbackEntry_t* pEntry) { // guess: name
    if (pEntry->m_bRegistered)
        MarkEnabledEntry(pEntry);
}

// The entry keeps the material group in a place that depends on its layer. guess: name
inline void SetEntryMaterialGroup(RenderCallbackEntry_t* pEntry, uint32_t nMaterialGroup) {
    switch (pEntry->m_nLayer) {
    case 0:
        if (pEntry->m_nLayer0MaterialGroup != nMaterialGroup) {
            pEntry->m_nLayer0MaterialGroup = nMaterialGroup;
            OnEntryChanged(pEntry);
        }
        break;
    case 1:
    case 2:
        if (pEntry->m_nMaterialGroup != nMaterialGroup) {
            pEntry->m_nMaterialGroup = nMaterialGroup;
            OnEntryChanged(pEntry);
        }
        break;
    }
}

inline void SetMaterialGroupOfBody(C_BaseEntity::CBodyComponentPtr* pBody, uint32_t nMaterialGroup) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkeleton)
        return;
    auto& nCurrent = pSkeleton->m_materialGroup;
    if (nCurrent == nMaterialGroup)
        return;
    nCurrent = nMaterialGroup;
    RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(pSkeleton->m_modelState.m_hRenderCallback);
    if (pEntry)
        SetEntryMaterialGroup(pEntry, nMaterialGroup);
}

inline void SetEntityMaterialGroup(C_BaseEntity* pEntity, uint32_t nMaterialGroup) {
    if (pEntity->m_CBodyComponent)
        SetMaterialGroupOfBody(pEntity->m_CBodyComponent, nMaterialGroup);
}
