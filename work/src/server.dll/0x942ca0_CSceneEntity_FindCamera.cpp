// src: RTTI .?AVCSceneEntity@@ / .?AVCInstancedSceneEntity@@ (vtable server.dll:0xf80638 slot 259); script binding
//      ScriptFindCamera (0x941e70) returns this slot's entity; str "point_viewcontrol"; dynamic_cast target
//      .?AVCTriggerCamera@@; schema CSceneEntity::m_hCamera.
#include "source2/server_entities.h"

// src: public SDK CEntityHandle::GetEntryIndex (ENT_ENTRY_MASK for the invalid handle)
inline int EntityHandleEntryIndex(const CBaseHandle& hEntity) {
    if (!hEntity.IsValid()) {
        return CBaseHandle::ENT_ENTRY_MASK;
    }
    return hEntity.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// The lookup returns the identity first and the instance in a second step; reading the instance in one step (the
// helper of include/w174_dac_entity_lookup.h) gives other registers here.
inline CEntityIdentity* EntityListIdentity(const CConcreteEntityListView* pList, int nEntry) {
    CEntityIdentity* pChunk = pList->m_pChunks[nEntry / 512];
    if (!pChunk) {
        return nullptr;
    }
    return &pChunk[nEntry % 512];
}

inline CEntityIdentity* HandleIdentity(const CBaseHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = EntityListIdentity(g_pEntityList, EntityHandleEntryIndex(hEntity));
    if (pIdentity && pIdentity->m_EHandle == hEntity.m_Index) {
        return pIdentity;
    }
    return nullptr;
}

inline CBaseEntity* HandleInstance(const CBaseHandle& hEntity) {
    CEntityIdentity* pIdentity = HandleIdentity(hEntity);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// server.dll:0x942ca0 (191 B)
CBaseEntity* CSceneEntity::FindCamera() {
    CBaseEntity* pCamera = dynamic_cast<CTriggerCamera*>(HandleInstance(m_hCamera));
    if (!pCamera) {
        CEntityByClassnameIterator iter(nullptr, "point_viewcontrol", 0, 0);
        pCamera = iter.Next();
        SetCamera(pCamera);
    }
    return pCamera;
}
