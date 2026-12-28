// src: RTTI .?AVC_BaseModelEntity@@; twin server.dll:0x704290. guess: the name of the function
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/resource_strong_handle.h"
#include "source2/studio_hdr.h"
#include "source2/client_collision_bounds.h"

// guess: name
struct ModelBounds_t {
    Vector m_vecMins;
    Vector m_vecMaxs;
};

static inline bool IsInverted(const ModelBounds_t& bounds)
{
    return bounds.m_vecMins.x >= bounds.m_vecMaxs.x || bounds.m_vecMins.y >= bounds.m_vecMaxs.y || bounds.m_vecMins.z >= bounds.m_vecMaxs.z;
}

static inline const CModel* GetModel(const CWeakHandle<InfoForResourceTypeCModel>& hModel)
{
    return hModel.m_pBinding ? static_cast<const CModel*>(hModel.m_pBinding->m_pData) : nullptr;
}

// The box around the physics parts; a model without physics parts has an inverted one and gives its full box.
static inline ModelBounds_t GetModelCollisionBounds(const CWeakHandle<InfoForResourceTypeCModel>& hModel)
{
    ModelBounds_t bounds;
    bounds.m_vecMins = vec3_origin;
    bounds.m_vecMaxs = vec3_origin;
    if (GetModel(hModel)) {
        ModelBounds_t modelBounds;
        GetModel(hModel)->GetPhysicsBounds(&modelBounds.m_vecMins, &modelBounds.m_vecMaxs);
        bounds = modelBounds;
        if (IsInverted(bounds)) {
            GetModel(hModel)->GetBounds(&modelBounds.m_vecMins, &modelBounds.m_vecMaxs);
            bounds = modelBounds;
        }
    }
    return bounds;
}

// client.dll:0x5ffeb0 (526 B)
void C_BaseModelEntity::SetCollisionBoundsFromModel(CWeakHandle<InfoForResourceTypeCModel> hModel)
{
    ModelBounds_t bounds = GetModelCollisionBounds(hModel);
    m_Collision.SetCollisionBounds(bounds.m_vecMins, bounds.m_vecMaxs);
}
