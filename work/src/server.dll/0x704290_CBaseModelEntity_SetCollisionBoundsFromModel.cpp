// src: counterpart of client.dll:0x5ffeb0 (client_entity_model.h). guess: name, after public Source SDK CBaseAnimating::SetCollisionBoundsFromModel.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/interfaces/igamemodelinfo.h"
#include "source2/studio_hdr.h"
#include "source2/navlib_volumes.h"

inline const CModel* ModelOfHandle(const HModel& hModel) {
    return hModel.m_pBinding ? static_cast<const CModel*>(hModel.m_pBinding->m_pData) : nullptr;
}

inline AABB_t GetModelPhysicsBounds(const CModel* pModel) {
    AABB_t bounds;
    pModel->GetPhysicsBounds(&bounds.m_vMinBounds, &bounds.m_vMaxBounds);
    return bounds;
}

inline AABB_t GetModelBounds(const CModel* pModel) {
    AABB_t bounds;
    pModel->GetBounds(&bounds.m_vMinBounds, &bounds.m_vMaxBounds);
    return bounds;
}

inline bool IsEmpty(const AABB_t& bounds) {
    return bounds.m_vMinBounds.x >= bounds.m_vMaxBounds.x || bounds.m_vMinBounds.y >= bounds.m_vMaxBounds.y ||
           bounds.m_vMinBounds.z >= bounds.m_vMaxBounds.z;
}

// server.dll:0x704290 (282 B)
void CBaseModelEntity::SetCollisionBoundsFromModel(HModel hModel) {
    AABB_t bounds;
    bounds.m_vMinBounds = vec3_origin;
    bounds.m_vMaxBounds = vec3_origin;
    if (ModelOfHandle(hModel)) {
        bounds = GetModelPhysicsBounds(ModelOfHandle(hModel));
        if (IsEmpty(bounds))
            bounds = GetModelBounds(ModelOfHandle(hModel));
    }
    m_Collision.SetCollisionBounds(bounds.m_vMinBounds, bounds.m_vMaxBounds);
}
