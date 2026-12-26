// src: RTTI .?AVC_BaseModelEntity@@; client.dll:0x5ffeb0 (526 B);
//      public Source SDK C_BaseModelEntity::SetCollisionBoundsFromModel / CCollisionProperty::SetCollisionBounds.
//      Multi-unit LTCG with mathlib_vec_compare_precise.cpp (client.dll:0x090880 Vector::operator!=,
//      0x08f040 operator==) and non-/GL COFF client.dll/0x7c6220_C_BaseEntity_GetRenderBounds.cpp:
//      in shipped client.dll, non-/GL static libs (panorama/tier1) call 0x090880/0x08f040, disabling
//      volatile-register IPRA while preserving whole-program read-only mod-ref analysis across the compare leaves.
// Area: game | Canonical recipe: 14.29.30148 --profile valve /GL -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/resource_strong_handle.h"
#include "source2/studio_hdr.h"

bool operator==(const Vector& a, const Vector& b);                  // src: client.dll:0x08f040
void CollisionProp_OnUpdateOBB(CCollisionProperty* pProp);          // src: client.dll:0x832980

static inline Vector CopyVectorValue(const Vector& v) { return v; }

static inline bool IsNetworkVarEqual(const Vector& var, const Vector& val) {
    return var == CopyVectorValue(val);
}

static inline void SetNetworkVar(Vector& var, const Vector& val) {
    if (var != val)
        var = val;
}

static inline void SetCollisionBounds(CCollisionProperty* pProp, const Vector& mins, const Vector& maxs) {
    if (IsNetworkVarEqual(pProp->m_vecMins, mins) && IsNetworkVarEqual(pProp->m_vecMaxs, maxs)) {
        return;
    }
    SetNetworkVar(pProp->m_vecMins, mins);
    SetNetworkVar(pProp->m_vecMaxs, maxs);
    CollisionProp_OnUpdateOBB(pProp);
}

static inline const CModel* GetModel(const CWeakHandle<InfoForResourceTypeCModel>& hModel) {
    return hModel.m_pBinding ? static_cast<const CModel*>(hModel.m_pBinding->m_pData) : nullptr;
}

struct AABB_t {
    Vector m_vMinBounds;
    Vector m_vMaxBounds;
};

static inline AABB_t GetModelHullBounds(const CWeakHandle<InfoForResourceTypeCModel>& hModel) {
    AABB_t bounds;
    bounds.m_vMinBounds = vec3_origin;
    bounds.m_vMaxBounds = vec3_origin;
    if (GetModel(hModel)) {
        AABB_t modelBounds;
        GetModel(hModel)->GetPhysicsBounds(&modelBounds.m_vMinBounds, &modelBounds.m_vMaxBounds);
        bounds = modelBounds;
        if (bounds.m_vMinBounds.x >= bounds.m_vMaxBounds.x || bounds.m_vMinBounds.y >= bounds.m_vMaxBounds.y || bounds.m_vMinBounds.z >= bounds.m_vMaxBounds.z) {
            GetModel(hModel)->GetBounds(&modelBounds.m_vMinBounds, &modelBounds.m_vMaxBounds);
            bounds = modelBounds;
        }
    }
    return bounds;
}

// client.dll:0x5ffeb0 (526 B)
void C_BaseModelEntity::SetCollisionBoundsFromModel(CWeakHandle<InfoForResourceTypeCModel> hModel) {
    AABB_t bounds = GetModelHullBounds(hModel);
    SetCollisionBounds(&m_Collision, bounds.m_vMinBounds, bounds.m_vMaxBounds);
}
